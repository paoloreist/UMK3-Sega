"""Loss-tolerant envelopes for redundant recomp-net 1v1 input bundles.

Control, confirmations and unrecognized packets keep the reliable byte stream.
A compact input bundle reconstructs exactly the native datagram and checksum.
"""
import struct
import zlib

HEADER = struct.Struct("<IHIBBHI")
ROW = struct.Struct("<IH")
PREFIX = struct.pack("<IH", 0x524E4554, 4)
INPUT_RAW, INPUT_ZLIB, INPUT_ROWS = 3, 4, 5
INPUT_VERSIONS = (INPUT_RAW, INPUT_ZLIB, INPUT_ROWS)
INPUT_MAX = 4096
MAX_ROWS = 21


def checksum(data):
    value = 0x811c9dc5
    for byte in data:
        value = ((value ^ byte) * 0x01000193) & 0xffffffff
    return value


def input_bundle(data):
    return 28 <= len(data) <= INPUT_MAX and data.startswith(PREFIX)


def pack_rows(data):
    count = data[11]
    slot = data[10]
    if not 1 <= count <= MAX_ROWS or slot not in (0, 1):
        return None
    first, size = ROW.unpack_from(data, HEADER.size)
    if not 1 <= size <= 255 or first + count - 1 >= 2**32:
        return None
    step = ROW.size + size
    if len(data) != HEADER.size + count * step + 4:
        return None
    samples = []
    for i in range(count):
        at = HEADER.size + i * step
        if ROW.unpack_from(data, at) != (first + i, size):
            return None
        samples.append(data[at+ROW.size:at+step])
    if checksum(data[:-4]) != struct.unpack_from("<I", data, len(data)-4)[0]:
        return None
    return data[6:HEADER.size] + struct.pack("<IB",first,size) + b"".join(samples)


def pack_input(data, capacity):
    if not input_bundle(data):
        return None
    if len(data) <= capacity:
        return INPUT_RAW, data
    packed = pack_rows(data)
    if packed is not None and len(packed) <= capacity:
        return INPUT_ROWS, packed
    compressed = zlib.compress(data,1)
    return (INPUT_ZLIB, compressed) if len(compressed) <= capacity else None


def unpack_input(data, version):
    if version == INPUT_ZLIB:
        stream = zlib.decompressobj()
        data = stream.decompress(data, INPUT_MAX+1)
        if not stream.eof or stream.unused_data:
            raise ValueError("Compresión de entrada Kaillera inválida.")
    elif version == INPUT_ROWS:
        if len(data)<17:
            raise ValueError("Entrada Kaillera truncada.")
        count = data[5]
        slot = data[4]
        first, size = struct.unpack_from("<IB",data,12)
        if not (1 <= count <= MAX_ROWS and slot in (0,1) and size and first+count-1 < 2**32
                and len(data) == 17+count*size):
            raise ValueError("Filas de entrada Kaillera inválidas.")
        expanded = bytearray(PREFIX+data[:12])
        for i in range(count):
            expanded += ROW.pack(first+i,size)
            expanded += data[17+i*size:17+(i+1)*size]
        data = bytes(expanded)+struct.pack("<I",checksum(expanded))
    elif version != INPUT_RAW:
        raise ValueError("Versión de entrada Kaillera inválida.")
    if not input_bundle(data):
        raise ValueError("Datagrama de entrada Kaillera inválido.")
    return data

