# UMK3 · Port nativo para PC

[![Port de Ultimate Mortal Kombat 3 para Sega Genesis](media/Portada.png)](media/Trailer.mp4)

**Sega Genesis USA · Windows x64 · Beta 1 · 1.0.0.11 · sin requisito de AVX**

[Ver el código fuente](CODIGO.html) · [Manual interactivo](docs/Manual.pdf) · [Tráiler](media/Trailer.mp4) · [Compilar](docs/COMPILAR.md) · [Pruebas](docs/PRUEBAS.md)

La versión 1.0.0.11 reduce la carga del procesador durante la pelea, tanto en juego local como en red. La mejora también se aplica con **Fluidez (F9)**. [Cómo se probó](docs/PRUEBAS.md)

## Cómo jugar

1. Descargá [la última beta para Windows x64](https://github.com/paoloreist/UMK3-Sega/releases/latest) y abrí el instalador sin ROM. Pulsá **Examinar** y elegí tu archivo original de Ultimate Mortal Kombat 3 para Genesis USA en formato .bin, de 4 MiB.
2. Elegí la carpeta de instalación. La música opcional se genera desde tu archivo. El asistente prepara las copias locales para el port y Fightcade.
3. Abrí **UMK3 Port Nativo PC Beta 1** desde Inicio o el escritorio. En **Jugar local**, pulsá F10 para configurar el teclado o el mando.

**Para actualizar**, cerrá el juego, el lanzador y el cliente del port. Instalá en la misma carpeta. Para jugar online, actualicen ambas PC.

**Para desinstalar**, buscá **Desinstalar UMK3** en Inicio o abrí **Desinstalar UMK3.exe** en la carpeta del juego. Se conservan tus ajustes y partidas guardadas.

La ROM original no se distribuye con esta edición. El port conserva los once escenarios de Genesis, la torre, el torneo y el relevo local de cuatro personas.

## Jugar con un amigo

| Modo | Dónde entrar | Manual |
|---|---|---|
| Dos equipos en la misma PC | F10 y relevo local | 3–5 |
| Kaillera por servidor o P2P | Vestíbulo Kaillera | 7–8 |
| Radmin integrado | Vestíbulo o Conexión por código | 9 y 12 |
| Red local o invitación | Conexión por código | 10–11 |
| Series FT y ajustes de red | Vestíbulo Kaillera | 13 |
| Fightcade 2 casual y ranked | Fightcade 2 | 14–15 |
| Chat durante la partida | T | 16 |

<img align="right" width="300" src="media/Chat.png" alt="Chat de la beta durante una pelea">

**T** abre el chat. Escribí hasta 48 caracteres. **Enter** envía y **Esc** cancela. Con el chat abierto, **F2** silencia al rival o vuelve a habilitar los mensajes nuevos. Mientras escribís, el mando sigue activo.

Ambos jugadores necesitan la versión con chat. Los puntos indican un envío pendiente. **Vos** confirma la recepción y **Falló** indica que necesitás reenviar el mensaje.

<br clear="right">

## Dónde está el código

- [Motor del juego](src/umk3_game.c) y [combate](src/native_combat52.c)
- [Bucle local](src/local/main.c), [bucle online](src/online/main.c) y [chat](src/online/chat.c)
- [Lanzador de Windows](launcher/lanzador.py) y [conexiones](launcher/conexion.py)
- [Radmin](launcher/radmin/radmin_backend/worker.py) y [Fightcade](launcher/FC2/motor_ranked.py)
- [Instalador con selector de ROM](installer/Unico.nsi)
- [Mapa técnico](docs/ARQUITECTURA.md) y [componentes y licencias](docs/CREDITOS.md)

Las fuentes contienen el código del port y de sus integraciones. Los clientes y binarios de terceros, el entorno de distribución y las credenciales se conservan fuera de este árbol. La beta original incluye la configuración privada de Radmin. El instalador conserva esa configuración.

Proyecto independiente de aficionados. La beta de Sega está en mantenimiento. Una ruta aún sin traducir puede interrumpir la partida. [Cómo informar un problema](CONTRIBUTING.md).
