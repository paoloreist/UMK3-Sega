# Verificación de la beta sin ROM

[Inicio](../README.md) · [Compilación](COMPILAR.md)

## Arranque local en la versión 1.0.0.10

En Windows, con la beta instalada y cerrada, ejecutá desde la raíz del repositorio

~~~powershell
$port = Join-Path $env:LOCALAPPDATA 'Programs\UMK3 Port Nativo PC Beta 1'
python -B tests\inicio_local.py $port
~~~

La prueba usa un perfil temporal, pulsa **Jugar local** en el lanzador instalado y comprueba que el propio lanzador active la sincronización. Reproduce las pulsaciones de Start que provocaban el cierre, comprueba el selector y la vida de ambos jugadores y verifica la salida del motor sin intérprete ni audio audible. El segundo argumento opcional indica dónde guardar el registro y la captura del combate.

La prueba pasó en Windows 11 x64. Se probó la instalación desde cero y sobre la versión 1.0.0.9. La edición de GitHub rechazó una ROM ausente y otra incorrecta. Se verificó que el desinstalador conserva partidas y preferencias.

## Pruebas de red de la 1.0.0.10

Se usaron dos clientes en una PC, con salida de audio simulada. Pasaron la conexión directa, Kaillera por servidor y P2P, la ruta Radmin con proveedor simulado y el puente de Fightcade con servidor privado en los recorridos de red local e Internet simulado. En dos ensayos simultáneos se perdió la conexión. Las repeticiones por separado terminaron con estados coincidentes.

Queda pendiente comprobar el arranque en Windows 10 con un Celeron N4020 y jugar entre dos equipos físicos.

## Pruebas anteriores de la versión 1.0.0.6

| Prueba | Resultado |
|---|---|
| Asistente sin ROM y con archivo incorrecto | Ambos rechazados antes de copiar el juego |
| Instalación silenciosa con ROM USA | Completa, en una carpeta de prueba aislada |
| Comparación con la beta original | 2.715 de 2.717 archivos del manifiesto idénticos. Cambiaron Manual.pdf y LEEME.txt. |
| Motores y lanzador | SHA-256 idéntico en los tres ejecutables |
| Radmin y Fightcade | Cargó la configuración original, pasó la validación del cliente y se verificaron el .bin y el ZIP local de Fightcade |
| Chat entre dos instancias | Dos mensajes enviados, recibidos y confirmados por cada jugador. Cero desincronizaciones. |
| Motor local de desarrollo frente al original | En la prueba de 5.000 cuadros coincidieron 19 muestras de RAM y una captura de imagen. |

## Repetir la prueba de chat

En Windows, con Python 3.13, indicá tu ROM y la carpeta donde se instaló el juego.

~~~powershell
$port = Join-Path $env:LOCALAPPDATA 'Programs\UMK3 Port Nativo PC Beta 1'
python -B tests\chat_local.py 'D:\Juegos\mi-copia-usa.bin' --app $port
~~~

Se usan dos procesos ocultos que sólo se comunican por 127.0.0.1 con audio simulado. Para las pruebas unitarias de teclado y transporte usá el destino test de [build.py](../tools/build.py).

El ensayo local no verifica una partida por Internet, una sesión pública de Radmin ni una pelea ranked real. No se usaron cuentas de jugadores ni se publicaron resultados.
