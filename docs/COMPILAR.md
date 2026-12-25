# Compilar los motores y preparar el instalador

[Inicio](../README.md) · [Código fuente](../CODIGO.html) · [Pruebas](PRUEBAS.md)

## Motores de desarrollo

El entorno probado consta de Windows x64, Python 3.13, Zig 0.13.0 y SDL2-devel 2.28.5 para Visual C++. En PowerShell, desde esta carpeta raíz, adaptá las rutas de ejemplo.

~~~powershell
$zig = 'C:\tools\zig-0.13.0\zig.exe'
$sdl = 'C:\tools\SDL2-2.28.5'
python -B tools\build.py all --zig $zig --sdl $sdl -j 3
~~~

El destino **all** ejecuta las pruebas unitarias y genera build/local/UMK3Prototype.exe y build/online/UMK3Prototype.exe. También se pueden elegir **test**, **local** u **online**. Para compilar y ejecutar las pruebas unitarias no se necesita una ROM.

Los motores de desarrollo pueden tener otra huella. Las integraciones de la beta verifican la identidad de los ejecutables y sus archivos. La entrega 1.0.0.12 se compiló con Zig para x86_64-windows-gnu y -mcpu=baseline. El destino **local** también genera build/UMK3Controls.exe.

## Instalador sin ROM

[Unico.nsi](../installer/Unico.nsi) pide la ROM durante la instalación. [recursos.py](../launcher/recursos.py) prepara la copia local que necesita Fightcade. La lista de archivos y hashes de referencia está en [PAQUETE.json](../installer/PAQUETE.json).

Para reconstruir la misma variante se requiere el entorno privado de la beta con NSIS 3.11, la pista original del tráiler, los motores y el configurador de esta versión, el cliente Fightcade, su entorno Python y la configuración de Radmin. El ZIP de fuentes no incorpora esas dependencias privadas. Desde la raíz de las fuentes en el equipo de desarrollo, usá los siguientes comandos.

~~~powershell
$trabajo = Join-Path $env:USERPROFILE 'Downloads\UMK3-Port-Trabajo'
python -B tools\empaquetar.py --trabajo $trabajo --salida .\build\Beta1.exe --verificar
python -B tools\empaquetar.py --trabajo $trabajo --salida .\build\Beta1.exe
~~~

Los motores actualizados se toman de `Instalador_privado_1012/motores`. Los demás insumos verificados se reutilizan desde `FC2_Kaillera_20261224/limpia/Port`. Para comparar el comportamiento de la pantalla, la variable de entorno `UMK3_MANUAL_PRESENT=0` permite solicitar también la sincronización vertical del controlador.

El empaquetador comprueba 2.529 archivos y exige una salida nueva. Para crear el instalador se usan los insumos del port, sin empaquetar la ROM. Los archivos default_network.py de FC2 y radmin se resuelven desde el entorno privado. No publiques credenciales en Git ni en adjuntos de una versión.

La validación previa del archivo usa [validar_rom.py](../installer/validar_rom.py) y el entorno Python del propio programa. Antes de copiar el contenido se comprueban tamaño y SHA-256. [recursos.py](../launcher/recursos.py) vuelve a verificarlo al instalar. Si no hay salida de sonido, el asistente puede completar igualmente la instalación.
