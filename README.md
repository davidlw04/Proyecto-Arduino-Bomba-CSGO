# Proyecto Arduino: sistema de cuenta atrás con teclado y audio

> Proyecto electrónico de sobremesa basado en Arduino Uno, creado como maqueta interactiva de cuenta atrás para demostración y aprendizaje.

![Estado del proyecto](https://img.shields.io/badge/estado-prototipo-orange)
![Plataforma](https://img.shields.io/badge/plataforma-Arduino%20Uno-blue)
![Licencia](https://img.shields.io/badge/licencia-MIT-green)

## Descripción

El proyecto utiliza un teclado matricial para introducir un código, una pantalla LCD 16x2 para mostrar la entrada y la cuenta atrás, un DFPlayer Mini para reproducir efectos de audio y un LED para representar visualmente el estado del sistema.

**Es una maqueta electrónica de simulación. No contiene explosivos, mecanismos pirotécnicos ni sistemas de activación reales.** Debe utilizarse únicamente como proyecto educativo/de exhibición.

## Funcionalidades

- Introducción de un código mediante teclado 3x4.
- Borrado de caracteres con `*`.
- Inicio automático de la secuencia al introducir el código correcto.
- Reproducción de audio mediante DFPlayer Mini.
- Cuenta atrás de 40 segundos.
- Animación de un asterisco en la segunda línea del LCD.
- LED con parpadeo progresivo y encendido fijo al final de la cuenta atrás.
- Opción de desactivación con `#`, con una ventana de 15 segundos.
- Reproducción de sonidos distintos para plantado, cuenta atrás, desactivación y desactivado.

## Hardware

| Componente | Uso |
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

Proyecto realizado por **[Tu nombre o alias]**.

- Autor: [Tu nombre]
- Fecha: [Mes y año]
- Repositorio: [URL del repositorio]

## Licencia

Este proyecto se distribuye bajo la licencia MIT. Consulta el archivo [LICENSE](LICENSE).
