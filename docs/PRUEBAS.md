# Verificación de la beta sin ROM

[Inicio](../README.md) · [Compilación](COMPILAR.md)

## Instalación y juego en la versión 1.0.0.12

En Windows x64 se probaron una instalación limpia y una actualización sobre una copia de la 1.0.0.11 con controles, una partida y un perfil de prueba. Se compararon 2.529 archivos con el manifiesto. El instalador de GitHub rechazó tanto la ROM ausente como un archivo incorrecto de 4 MiB. Con la copia original arrancó el combate. La imagen de referencia coincidió y ambos procesadores registraron cero instrucciones interpretadas.

En una misma PC, dos instancias jugaron un FT2 directo de 1 vs 1 y otro FT2 de 2 vs 2 con proveedor de red virtual simulado. En ambos casos se comprobó el resultado de cada pelea y la selección del ganador en la siguiente. Se verificaron el nuevo menú, las invitaciones y los filtros del historial. En Kaillera por servidor local coincidieron más de 4.000 cuadros. El servidor privado de prueba de Fightcade y ambos clientes coincidieron en el 0–2 de un FT2.

Las pruebas usaron audio simulado. No se comprobaron los altavoces, el rendimiento en el Celeron, la conexión física entre dos PC ni la clasificación pública de Fightcade en esta corrida.

## Arranque local en la versión 1.0.0.11

En Windows, con la beta instalada y cerrada, ejecutá desde la raíz del repositorio

~~~powershell
$port = Join-Path $env:LOCALAPPDATA 'Programs\UMK3 Port Nativo PC Beta 1'
python -B tests\inicio_local.py $port
~~~

La prueba usa un perfil temporal, pulsa **Jugar local** en el lanzador instalado y comprueba que el propio lanzador active la sincronización. Reproduce las pulsaciones de Start que provocaban el cierre, comprueba el selector y la vida de ambos jugadores y verifica la salida del motor sin intérprete ni audio audible. El segundo argumento opcional indica dónde guardar el registro y la captura del combate.

En Windows 11 x64 se verificaron las dos variantes del instalador, tanto desde cero como sobre la 1.0.0.10. En los cuatro casos se validaron 2.524 archivos, el primer Start, el selector y la pelea. Se revisaron también Opciones, el juego local y el entrenamiento de Fightcade. La edición sin ROM rechazó el archivo ausente y uno incorrecto. Al actualizar se conservaron preferencias, partidas y el perfil de prueba. Después de desinstalar se conservaron los datos del jugador.

## Velocidad y fidelidad

Con la misma secuencia de entradas se compararon 3.840 cuadros por corrida frente a la 1.0.0.10. Se midió con Fluidez desactivada y activada. En cada comparación coincidieron el recorrido del combate, la captura y los estados finales del juego y del audio. El 68000 y el Z80 registraron cero instrucciones interpretadas.

Una tercera corrida con el reloj normal y Fluidez activada dio 59,95 FPS en el equipo de prueba, con pantalla y audio simulados. Es una medida de la cadencia del motor. Falta medir el instalador final en el Celeron N4020 con Windows 10.

## Pruebas de red de la 1.0.0.11

Se comparó el estado de dos clientes en una PC. Coincidieron en conexión directa, Kaillera por servidor local y Kaillera P2P. Para Radmin se simuló el proveedor de red. Para Fightcade se usó un servidor privado con rutas de red local e Internet simuladas. También se comprobó el chat. Falta jugar entre dos equipos físicos con esta versión.

## Pruebas de red de la 1.0.0.10

Se usaron dos clientes en una PC, con salida de audio simulada. Pasaron la conexión directa, Kaillera por servidor y P2P, la ruta Radmin con proveedor simulado y el puente de Fightcade con servidor privado en los recorridos de red local e Internet simulado. En dos ensayos simultáneos se perdió la conexión. Las repeticiones por separado terminaron con estados coincidentes.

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

## Regresión del torneo en 1.0.0.13

Se reprodujo la demostración suprema del décimo premio durante 54.354 cuadros con el motor local. El recorrido terminó sin cierre, con 68000 y Z80 nativos, sin instrucciones interpretadas ni fallos de guarda.
