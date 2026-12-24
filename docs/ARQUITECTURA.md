# Cómo está organizado el port

[Inicio](../README.md) · [Compilar](COMPILAR.md) · [Pruebas](PRUEBAS.md)

El lanzador valida la ROM de Genesis USA y elige entre dos ejecutables. El motor local atiende la partida en la PC. El de red agrega predicción, corrección del estado simulado y chat. Ambos comparten el código del juego y los dispositivos de Genesis.

| Carpeta o archivo | Responsabilidad |
|---|---|
| [launcher](../launcher) | Interfaz de Windows, selección de ROM, salas, desafíos y ajustes. |
| [src/local](../src/local) | Entrada y bucle del motor local. |
| [src/online](../src/online) | Motor de red, teclado, dibujo del chat y transporte de mensajes. |
| [src/match](../src/match) | Identidad, entradas, ventanas de entrega y marcador de la serie. |
| [src/net](../src/net) | Implementación de recomp-net. Sesiones, transporte y rollback. |
| [src/vendor/framework](../src/vendor/framework) | Componentes de Genesis Recomp, video, sonido, mandos y bibliotecas auxiliares. |
| [src/generated](../src/generated) | Traducciones de renderizado, Z80 y torre. |
| [src](../src) | Rutinas nativas de combate, acciones y control. Los bloques de inicio y trampas están en boot_generated y trap_generated47. |
| [tools/sources.json](../tools/sources.json) | Lista explícita de unidades comunes, locales, online y de red, con sus rutas de inclusión. |

## Recorrido de un mensaje

1. [chat.c](../src/online/chat.c) procesa los eventos de SDL y dibuja el texto. [input_map.c](../src/online/input_map.c) separa las teclas del chat de las entradas de pelea.
2. [wire.inc](../src/online/wire.inc) administra dos colas acotadas, identificadores, confirmaciones y reintentos. El chat viaja fuera de la secuencia de entradas de juego.
3. [rnet_session.c](../src/online/rnet_session.c) procesa los paquetes en la sesión. El dibujo refleja si el envío sigue pendiente, fue confirmado o falló.

## Instalar y conectar

- [launcher/lanzador.py](../launcher/lanzador.py) abre el menú de la beta original. [conexion.py](../launcher/conexion.py) gestiona la red local y las salas.
- [Radmin](../launcher/radmin/) y [Fightcade](../launcher/FC2/) contienen el código de integración. Los módulos privados default_network.py quedan sólo en el entorno de distribución y en la instalación.
- [installer/Unico.nsi](../installer/Unico.nsi) valida el archivo elegido. [launcher/recursos.py](../launcher/recursos.py) prepara los recursos de ambas rutas de juego.
- [tools/empaquetar.py](../tools/empaquetar.py) arma la distribución con las dependencias de la beta verificadas por SHA-256.

Los bloques generados son traducciones de instrucciones de la ROM. Se conservan por separado los laboratorios de generación y las trazas históricas.
