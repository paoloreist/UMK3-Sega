# UMK3 · Port nativo para PC

[![Port de Ultimate Mortal Kombat 3 para Sega Genesis](media/Portada.png)](media/Trailer.mp4)

**Sega Genesis USA · Windows x64 · Beta 1 · 1.0.0.14 · sin requisito de AVX**

[Ver el código fuente](CODIGO.html) · [Manual interactivo](docs/Manual.pdf) · [Tráiler](media/Trailer.mp4) · [Compilar](docs/COMPILAR.md) · [Pruebas](docs/PRUEBAS.md)

**Historial** reúne las partidas online de esta PC. En el menú principal también encontrás las redes guardadas y un ajuste de conexión común para todos los modos. [Cómo se probó](docs/PRUEBAS.md)

## Cómo jugar

1. Descargá [la última beta para Windows x64](https://github.com/paoloreist/UMK3-Sega/releases/latest) y abrí el instalador sin ROM. Pulsá **Examinar** y elegí tu archivo original de Ultimate Mortal Kombat 3 para Genesis USA en formato .bin, de 4 MiB.
2. Elegí la carpeta de instalación. La música opcional se genera desde tu archivo. El asistente prepara las copias locales para el port y Fightcade.
3. Abrí **UMK3 Port Nativo PC Beta 1** desde Inicio o el escritorio. Abrí **Controles** antes de jugar, o pulsá F10 en la pelea. [Configuración guiada](docs/Controles.md) · [Filtros y borrado local](docs/Historial.md)

**Para actualizar**, cerrá el juego, el lanzador y el cliente del port. Instalá en la misma carpeta. Para jugar online, actualicen ambas PC.

**Para desinstalar**, buscá **Desinstalar UMK3** en Inicio o abrí **Desinstalar UMK3.exe** en la carpeta del juego. Se conservan tus ajustes y partidas guardadas.

La ROM original no se distribuye con esta edición. El port conserva los once escenarios de Genesis, la torre, el torneo y el relevo local de cuatro personas.

## Jugar con un amigo

| Modo | Dónde entrar | Manual |
|---|---|---|
| Dos equipos en la misma PC | F10 y relevo local | 3–5 |
| Kaillera por servidor o P2P | Vestíbulo Kaillera | 7–8 |
| Radmin integrado | Redes y Radmin | 9 y 12 |
| Crear o aceptar una sala | P2P | 10–11 |
| Series FT y ajustes de red | P2P, Kaillera y Ajustes de red | 13 |
| Fightcade 2 casual y ranked | Fightcade 2 | 14 |
| Ver las partidas juntas o por modo | Historial | 15 |
| Chat durante la partida | T | 16 |

<img align="right" width="300" src="media/Chat.png" alt="Chat de la beta durante una pelea">

**T** abre el chat. Escribí hasta 48 caracteres. **Enter** envía y **Esc** cancela. Con el chat abierto, **F2** silencia al rival o vuelve a habilitar los mensajes nuevos. Mientras escribís, el mando sigue activo.

Ambos jugadores necesitan la versión con chat. Los puntos indican un envío pendiente. **Vos** confirma la recepción y **Falló** indica que necesitás reenviar el mensaje.

<br clear="right">

## Invitar y consultar resultados

En **P2P**, elegí **Crear sala…**, P2P directo o Radmin VPN, las reglas y Fluidez. Compartí el código. El invitado lo pega y pulsa **Aceptar y jugar**. En el **Vestíbulo Kaillera**, elegí al rival y tocá **Desafiar…**. Ahí también podés jugar por servidor.

En **Historial**, el filtro **Todos** cuenta cada serie una vez. Una partida iniciada en Kaillera y jugada por P2P o Radmin también aparece con esos filtros. El ping promedio se mide antes de las peleas. El historial local indica los datos que se pudieron confirmar. Para consultar el ranking oficial abrí el perfil en Fightcade.

## Dónde está el código

- [Motor del juego](src/umk3_game.c) y [combate](src/native_combat52.c)
- [Bucle local](src/local/main.c), [bucle online](src/online/main.c) y [chat](src/online/chat.c)
- [Lanzador de Windows](launcher/lanzador.py) y [conexiones](launcher/conexion.py)
- [Radmin](launcher/radmin/radmin_backend/worker.py) y [Fightcade](launcher/FC2/motor_ranked.py)
- [Instalador con selector de ROM](installer/Unico.nsi)
- [Mapa técnico](docs/ARQUITECTURA.md) y [componentes y licencias](docs/CREDITOS.md)

Las fuentes contienen el código del port y de sus integraciones. Los clientes y binarios de terceros, el entorno de distribución y las credenciales se conservan fuera de este árbol. La beta original incluye la configuración privada de Radmin. El instalador conserva esa configuración.

Proyecto independiente de aficionados. La beta de Sega está en mantenimiento. Una ruta aún sin traducir puede interrumpir la partida. [Cómo informar un problema](CONTRIBUTING.md).
