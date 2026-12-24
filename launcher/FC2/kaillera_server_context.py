import re,ipaddress
def endpoint(title):
 match=re.fullmatch(r'Connected to ([0-9.]+):([0-9]+)',title)
 if not match:return None
 try:ip=str(ipaddress.IPv4Address(match[1]));port=int(match[2])
 except ValueError:return None
 return (ip,port)if 1<=port<=65535 else None
