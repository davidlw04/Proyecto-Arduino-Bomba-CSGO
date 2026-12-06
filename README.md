# Proyecto Arduino: Representación del plantado y desactivación de la bomba del videojuego CSGO

## Descripción

Proyecto de Arduino UNO que utiliza un interruptor que activa todo el flujo del sistema, con un teclado matricial para introducir un código (para activar la bomba), una pantalla LCD 16x2 que muestra el código introducido y una vez el código introducido es correcto, hay una cuenta atrás hasta la explosión. Por otro lado, se puede desactivar usando el teclado matricial. Además, se implementa un DFPlayer Mini para reproducir efectos de audio con un altavoz 3W 4Ω y un LED rojo que coordina los beeps de la bomba.

**⚠️ ATENCIÓN ⚠️**

**Es una maqueta electrónica de simulación. No contiene explosivos, mecanismos pirotécnicos ni sistemas de activación reales.** Se trata únicamente de un proyecto educativo/de exhibición.

## Funcionalidades

- Interruptor para activar toda la secuencia del sistema.
- Reproducción de audio mediante DFPlayer Mini.
- Introducción de un código mediante teclado 3x4.
- Borrado de caracteres con `*`.
- Inicio automático de la secuencia al introducir el código correcto.
- Cuenta atrás de la bomba con beeps sincronizados progresivos con un LED.
- Animación de un asterisco en movimiento en la segunda línea del LCD.
- Opción de desactivación usando la tecla `#`.
- Reproducción de sonidos distintos para plantado, cuenta atrás, desactivación y desactivado.

## Hardware

| Componentes | Utilidad | Imagen | Enlace |
| --- | --- | --- | --- |
| Arduino UNO | Control principal de todo el sistema | [(media/ArduinoUNO.jpg)](url/del/repositorio/imagen.png) | asdasda |
| Teclado matricial 3x4 | Dato 2B | Dato 3B | asdasda |

| Componentes | Imagen |
|---|---|
| Arduino Uno | Control principal |
| Teclado matricial 3x4 | Entrada del código |
| LCD 1602 I2C | Visualización |
| DFPlayer Mini | Reproducción de audio desde microSD |
| Altavoz | Salida de audio |
| LED rojo | Indicador visual |
| Interruptor | Encendido/entrada de estado |
| Resistencias y cableado | Conexiones y protección |

## Conexiones

| Elemento | Pin Arduino Uno |
|---|---|
| DFPlayer TX | D3 (RX de SoftwareSerial) |
| DFPlayer RX | D2 (TX de SoftwareSerial) |
| LED rojo | D4 |
| Teclado filas R1–R4 | D5, D6, D7, D8 |
| Teclado columnas C1–C3 | D9, D10, D11 |
| Interruptor | D12 y GND (`INPUT_PULLUP`) |
| LCD SDA | A4 |
| LCD SCL | A5 |
| LCD alimentación | 5V y GND |

La dirección I2C configurada inicialmente para la pantalla es `0x27`. Confirma la dirección de tu módulo antes de montar el circuito definitivo.

## Audio

Coloca los archivos en la microSD del DFPlayer Mini y comprueba que los números coinciden con los que utiliza el sketch.

| Pista | Momento | Volumen configurado |
|---:|---|---:|
| 1 | Sonido de inicio/plantado | 20 |
| 8 | Pitidos, explosión y voz final | 25 |
| 3 | Sonido al iniciar la desactivación | 15 |
| 4 | Sonido al completar la desactivación | 15 |

> Comprueba el formato, la nomenclatura y la estructura de la microSD con la versión concreta de tu sketch y del módulo DFPlayer.

## Código

El sketch que funciona debe guardarse en:

```text
firmware/arduino-cuenta-atras/arduino-cuenta-atras.ino
```

No se incluye aquí una versión inventada del firmware: copia en esa ruta tu código probado, sin cambiar sus pines, tiempos ni volúmenes.

### Librerías

El proyecto utiliza estas librerías de Arduino (confirma los nombres exactos de las instaladas en tu IDE):

- `Keypad`
- `LiquidCrystal_I2C`
- `SoftwareSerial` (incluida con el entorno Arduino)
- `DFRobotDFPlayerMini`

## Vídeos y fotografías

Guarda tus vídeos en `media/videos/` y las fotografías en `media/fotos/`. Después, añade sus enlaces en [docs/MULTIMEDIA.md](docs/MULTIMEDIA.md).

Para vídeos pesados, es preferible subirlos a YouTube, Vimeo o GitHub Releases y enlazarlos desde el repositorio, en lugar de guardar archivos enormes directamente en Git.

## Esquema del circuito

El esquema definitivo se añadirá en `docs/circuito/`. Consulta [docs/CIRCUITO.md](docs/CIRCUITO.md) para ver cómo documentarlo y enlazar la simulación.

## Estructura del repositorio

```text
.
├── README.md
├── LICENSE
├── .gitignore
├── firmware/
│   └── arduino-cuenta-atras/
│       └── arduino-cuenta-atras.ino
├── docs/
│   ├── ARQUITECTURA.md
│   ├── COMPONENTES.md
│   ├── CONEXIONES.md
│   ├── FUNCIONAMIENTO.md
│   ├── CIRCUITO.md
│   ├── MULTIMEDIA.md
│   └── imagenes/
└── media/
    ├── fotos/
    └── videos/
```

## Montaje y puesta en marcha

1. Monta el circuito siguiendo la tabla de conexiones y el esquema definitivo.
2. Prepara la microSD con los audios correspondientes.
3. Abre el sketch desde `firmware/arduino-cuenta-atras/` en Arduino IDE.
4. Instala las librerías necesarias.
5. Comprueba la dirección I2C del LCD y revisa las conexiones serie del DFPlayer.
6. Carga el programa y prueba cada estado del sistema.

## Seguridad

- Utiliza únicamente LED, pantalla y audio como efectos de simulación.
- No conectes el proyecto a detonadores, cargas pirotécnicas, explosivos ni mecanismos peligrosos.
- No lo presentes ni lo utilices en espacios públicos de una forma que pueda confundirse con un artefacto real.
- Desconecta la alimentación antes de modificar el cableado.

## Créditos

Proyecto realizado por **davidlw04**.

- Autor: David Lorente Wagner
- Fecha: 01/08/2004
- Repositorio: [Proyecto Arduino CSGO](https://github.com/davidlw04/Proyecto-Arduino-Bomba-CSGO)

## Licencia

Este proyecto se distribuye bajo la licencia MIT. Consulta el archivo [LICENSE](LICENSE).
