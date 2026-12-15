# Proyecto Arduino: Representación del plantado y desactivación de la bomba del videojuego CSGO

## Descripción

Proyecto de Arduino UNO que utiliza un interruptor que activa todo el flujo del sistema, con un teclado matricial para introducir un código (para activar la bomba), una pantalla LCD 16x2 que muestra el código introducido y una vez el código introducido es correcto, hay una cuenta atrás hasta la explosión. Por otro lado, la bomba puede desactivarse mediante el teclado matricial. Además, se implementa un DFPlayer Mini para reproducir efectos de audio con un altavoz 3W 4Ω y un LED rojo que coordina los pitidos de la bomba.

**⚠️ ATENCIÓN ⚠️**

**Es una maqueta electrónica de simulación. No contiene explosivos, mecanismos pirotécnicos ni sistemas de activación reales.** Se trata únicamente de un proyecto educativo/de exhibición.

**Los sonidos pertenecen a Valve Corporation y se incluyen únicamente con fines educativos y sin ánimo de lucro.** Este proyecto no está afiliado ni respaldado por Valve. Si eres titular de los derechos y quieres que se retiren, abre un _issue_ y se eliminarán sin problema.

## Funcionalidades

- Interruptor para activar toda la secuencia del sistema.
- Reproducción de audio mediante DFPlayer Mini.
- Introducción de un código mediante teclado 3x4.
- Borrado de caracteres con `*`.
- Inicio automático de la secuencia al introducir el código correcto.
- Cuenta atrás de la bomba con pitidos progresivos sincronizados con un LED.
- Animación de un asterisco en movimiento en la segunda línea del LCD.
- Opción de desactivación usando la tecla `#`.
- Reproducción de sonidos distintos para plantado, cuenta atrás, desactivación y desactivado.

## Hardware utilizado

| Componentes | Utilidad | Imagen |
| :---: | :---: | :---: |
| [Arduino UNO](https://www.amazon.es/Arduino-UNO-A000066-microcontrolador-ATmega328/dp/B008GRTSV6/ref=asc_df_B008GRTSV6?mcid=b2187d9a0a6839ab95a95c3403f3728a&tag=googshopes-21&linkCode=df0&hvadid=699763564555&hvpos=&hvnetw=g&hvrand=8799714749565131249&hvpone=&hvptwo=&hvqmt=&hvdev=c&hvdvcmdl=&hvlocint=&hvlocphy=9049001&hvtargid=pla-457497319401&hvcampaign=21292457262&psc=1&hvocijid=8799714749565131249-B008GRTSV6-&hvexpln=0) | Control principal de todo el sistema | ![Arduino UNO](media/images/ArduinoUNO.jpg) |
| [Teclado matricial 3x4](https://es.aliexpress.com/item/1005008042374060.html?src=google&src=google&albch=shopping&acnt=439-079-4345&isdl=y&slnk=&plac=&mtctp=&albbt=Google_7_shopping&aff_platform=google&aff_short_key=UneMJZVf&gclsrc=aw.ds&albagn=888888&ds_e_adid=&ds_e_matchtype=&ds_e_device=c&ds_e_network=x&ds_e_product_group_id=&ds_e_product_id=es1005008042374060&ds_e_product_merchant_id=5851568604&ds_e_product_country=ES&ds_e_product_language=es&ds_e_product_channel=online&ds_e_product_store_id=&ds_url_v=2&albcp=21116729971&albag=&isSmbAutoCall=false&needSmbHouyi=false&gad_source=1&gad_campaignid=21106574823&gbraid=0AAAAACbpfvYc1rnEXzuGyXD01z8ex2gHM&gclid=Cj0KCQiAxP7YBhDGARIsAGY43cMsZ0pJCOPL3l3TtT2iIk5OnJggBhhD0T3VMQ9zRws7ZdrSHYblo7QaAj38EALw_wcB) | Teclado matricial para poder escribir el código en la pantalla LCD1602 I2C y así activar la bomba. Además sirve para poder desactivarla y poder borrar caracteres en la pantalla | ![Keypad4x3](media/images/keypad4x3.jpg) |
| [Pantalla LCD1602 I2C](https://www.electrohobby.es/display/424-kit-lcd-i2c-soldado.html) | Muestra los caracteres introducidos por el teclado matricial 4x3. También muestra una animación cuando la bomba está activa, cuando se está desactivando y ha sido desactivada | ![LCD1602IIC](media/images/LCD1602IIC.avif) |
| [DFPlayer Mini](https://www.electrohobby.es/reproduccion/218-mp3-dfplayer.html) | Módulo reproductor de audio encargado de almacenar sonidos en una tarjeta microSD | ![DFPlayerMini](media/images/DFPlayerMini.avif) |
| [Tarjeta MicroSD 2GB](https://www.amazon.es/Cloudisk-Paquete-tarjetas-memoria-unidades/dp/B08L8T86TS/ref=asc_df_B08L8T86TS?mcid=c55e80ba58f1393283e2bce591c6933c&tag=googshopes-21&linkCode=df0&hvadid=699690028227&hvpos=&hvnetw=g&hvrand=13897701645720064580&hvpone=&hvptwo=&hvqmt=&hvdev=c&hvdvcmdl=&hvlocint=&hvlocphy=9049001&hvtargid=pla-1188432693359&hvcampaign=21292457274&psc=1&hvocijid=13897701645720064580-B08L8T86TS-&hvexpln=0) | Memoria flash portátil y compacta que permite almacenar archivos digitales, como archivos de audio MP3 | ![microSDcard2GB](media/images/microSDcard2GB.jpg) |
| [Altavoz 3W 4Ω](https://www.electrohobby.es/sonido/306-altavoz-3w-28mm.html) | Altavoz encargado de reproducir sonidos almacenados en la tarjeta microSD incorporada al DFPlayer Mini | ![3W4OhmSpeaker](media/images/3W4OhmSpeaker.jpg) |
| [Protoboard](https://www.electrohobby.es/protoboard/148-protoboard-400-pin-mb-small.html) | Placa con orificios interconectados para poder montar todo el circuito | ![Protoboard](media/images/Protoboard.avif) |
| [LED Rojo](https://www.electrohobby.es/diodo-led/227-led-rojo.html) | Se va a emplear un LED de color rojo para mostrar de manera visual con pulsos de luz los pitidos de la bomba | ![LED Rojo](media/images/redLED.webp) |
| [Resistencia 1kΩ](https://www.electrohobby.es/resistencia-fija/612-resistencia-1k.html) | Se van a emplear dos resistencias de 1kΩ, una para evitar que el LED rojo se queme, y otra para RX del DFPlayer Mini | ![Resistencia 1kΩ](media/images/1kohmResistance.jfif) |
| [Cables Dupont Macho-Hembra](https://www.electrohobby.es/cables-dupont/627-cable-dupont-20cm-m-h.html) | Cables de conexión Macho-Hembra para conectar la pantalla LCD1602 I2C al circuito | ![DupontWireMH](media/images/DupontWireMH.jfif) |
| [Cables Dupont Macho-Macho](https://www.electrohobby.es/cables-dupont/628-cable-dupont-20cm-m-m.html) | Cables de conexión Macho-Macho para conectar todos los componentes al Arduino UNO y Protoboard | ![DupontWireMM](media/images/DupontWireMM.jpg) |

## Esquema de pines del teclado matricial y el DFPlayer Mini

Las siguientes imágenes muestran la **distribución de pines** (pinout) del teclado matricial 4x3 y del DFPlayer Mini para facilitar su conexión en el circuito. Más adelante se detalla a qué pines del Arduino UNO corresponde cada conexión.

Esta imagen muestra el pinout del DFPlayer Mini

![Distribucion de Pines Teclado Matricial 4x3](media/images/DFPlayerMini-datasheet.jfif)

Esta imagen muestra el pinout del teclado matricial 4x3

![Distribución de Pines DFPlayer Mini](media/images/keypad4x3-datasheet.jfif)

## Conexiones

| Componente | Pin del componente | Pin Arduino Uno |
| :---: | :---: | :---: |
| DFPlayer Mini | RX | D2 |
| DFPlayer Mini | TX | D3 |
| DFPlayer Mini | VCC | 5V |
| DFPlayer Mini | GND | GND |
| LED rojo | Ánodo (+) | D4 |
| LED rojo | Cátodo (-) | GND |
| Keypad 4×3 | Pin 2 (Fila 1) | D5 |
| Keypad 4×3 | Pin 7 (Fila 2) | D6 |
| Keypad 4×3 | Pin 6 (Fila 3) | D7 |
| Keypad 4×3 | Pin 4 (Fila 4) | D8 |
| Keypad 4×3 | Pin 3 (Columna 1) | D9 |
| Keypad 4×3 | Pin 1 (Columna 2) | D10 |
| Keypad 4×3 | Pin 5 (Columna 3) | D11 |
| Interruptor | Terminal 1 | D12 |
| Interruptor | Terminal 2 | GND |
| Pantalla LCD1602 | SDA | A4 |
| Pantalla LCD1602 | SCL | A5 |
| Pantalla LCD1602 | VCC | 5V |
| Pantalla LCD1602 | GND | GND |
| Altavoz 3W 4Ω | Positivo (+) | SPK_1 (DFPlayer Mini) |
| Altavoz 3W 4Ω | Negativo (-) | SPK_2 (DFPlayer Mini) |

**IMPORTANTE**. Conecta las resistencias al RX del DFPlayer Mini y el LED rojo en serie para proteger ambas entradas.

## Esquema del circuito

El esquema del circuito se ha realizado en [Design Electronics](https://rorretbolt.github.io/designElectronics/) y se han empleado componentes personalizados que no están incluidos en esta herramienta. En la carpeta [parts](hardware/parts) se encuentran los 3 componentes con extensión `.fzpz`.

En la siguiente imagen se muestra el esquema completo del circuito con todas sus conexiones mencionadas previamente en [conexiones](#conexiones).

![Esquema del Circuito](hardware/csgo-bomb-schematic.png)

De manera complementaria, se ha incluido el archivo `csgo-bomb-schematic.dev` en la carpeta [hardware](hardware) para poder cargar el circuito en la herramienta utilizada y editarla como se desee.

## Audio

Como se menciona previamente en el apartado de [hardware utilizado](#hardware-utilizado), es necesario una tarjeta microSD para poder introducirla en el DFPlayer mini y que este pueda reproducir los sonidos mediante el altavoz 3W 4Ω. Por lo tanto, es necesario crear una estructura de carpetas dentro de la microSD con los audios correspondientes, para que así funcionen correctamente los sonidos según la configuración establecida.

Consulta [audio](media/audio) para incorporar las 2 carpetas dentro de la microSD:

- `mp3`, donde van a estar todos los sonidos y efectos del sistema.
- `ADVERT`, donde va a estar el sonido de desactivación de la bomba, esta carpeta se utiliza como configuración para no interrumpir otros sonidos y así reproducirlos en segundo plano.

Es importante que tanto las carpetas como los audios tengan exactamente los mismos nombres que en el repositorio, para ello, se recomienda copiar y pegar directamente las carpetas a la microSD.

## Librerías

El proyecto utiliza estas librerías de Arduino:

- `Keypad`
- `LiquidCrystal_I2C`
- `SoftwareSerial`
- `DFRobotDFPlayerMini`

## Montaje y puesta en marcha

1. Monta el circuito usando el hardware descrito, siguiendo la [tabla de pines](#conexiones) y el [esquema del circuito](#esquema-del-circuito).
2. Introduce en la microSD los audios correspondientes de la carpeta [audio](media/audio).
3. Abre el sketch desde [`firmware/ProyectoBombaCSGO`](firmware) en Arduino IDE.
4. Instala las [librerías](#librerías) necesarias.
5. Carga el programa y espera a que se suba.
6. Pulsa el interruptor para que se encienda la LCD y todo el sistema.
7. Introduce el código `7355608` con el teclado matricial para activar la bomba.
8. Observa los efectos visuales y escucha los sonidos del circuito.
9. Para desactivar la bomba, mantén la tecla `#`.
10. Usa el interruptor para desactivar toda la secuencia del sistema.

## Seguridad

- Utiliza **únicamente** los componentes indicados en la documentación y audio como efectos de simulación.
- No conectes el proyecto a detonadores, cargas pirotécnicas, explosivos ni mecanismos peligrosos.
- No lo presentes ni lo utilices en espacios públicos de una forma que pueda confundirse con un artefacto real.
- Desconecta la alimentación antes de modificar el cableado.

## Videos y muestra del funcionamiento

- Secuencia de efectos de activación y explosión de la bomba: [Ver video en Youtube](https://www.youtube.com/watch?v=pqdBYsRfbCk)
- Secuencia de efectos de activación y desactivación de la bomba: [Ver video en Youtube](https://www.youtube.com/watch?v=r9AWvnhfwsU)

## Créditos

Proyecto realizado por **davidlw04**.

- Autor: David Lorente Wagner
- Fecha: 14/12/2026
- Repositorio: [Proyecto Arduino CSGO](https://github.com/davidlw04/Proyecto-Arduino-Bomba-CSGO)

## Licencia

Este proyecto se distribuye bajo la licencia MIT, **excepto los archivos de audio**, que pertenecen a sus respectivos propietarios. Consulta el archivo [LICENSE](LICENSE).
