#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <Keypad.h>
#include <SoftwareSerial.h>
#include <DFRobotDFPlayerMini.h>

// --------------------------------
// COMPONENTES
// --------------------------------

#define LED_ROJO 4
#define INTERRUPTOR 12  // interruptor entre el pin 12 y GND (encendido = conectado a GND)

SoftwareSerial mp3Serial(3, 2);  // RX, TX
DFRobotDFPlayerMini player;

LiquidCrystal_I2C lcd(0x27, 16, 2);

// --------------------------------
// TECLADO 3x4
// --------------------------------

const byte FILAS = 4;
const byte COLUMNAS = 3;

char teclas[FILAS][COLUMNAS] = {
  { '1', '2', '3' },
  { '4', '5', '6' },
  { '7', '8', '9' },
  { '*', '0', '#' }
};

byte pinesFilas[FILAS] = { 5, 6, 7, 8 };
byte pinesColumnas[COLUMNAS] = { 9, 10, 11 };

Keypad teclado = Keypad(
  makeKeymap(teclas),
  pinesFilas,
  pinesColumnas,
  FILAS,
  COLUMNAS);

// --------------------------------
// CONFIGURACION
// --------------------------------

const byte LONGITUD_CODIGO = 7;
const char CODIGO[] = "7355608";

const char TECLA_DESACTIVAR = '#';  // hay que mantenerla pulsada

// Pistas normales en la SD: /mp3/0001.mp3, 0004, 0007, 0008
const int SND_INTERRUPTOR = 1;          // suena al encender el interruptor
const int SND_SECUENCIA = 8;            // bomb has been planted -> beeps -> explosion
const int SND_DESACTIVADA = 4;          // suena al completar la desactivacion
const int SND_VICTORIADESACTIVADA = 7;  // ct wins

// Pista de la carpeta /ADVERT en la SD: /ADVERT/0003.mp3
const int SND_DESACTIVANDO = 3;  // suena mientras se mantiene la tecla

// ---- VOLUMENES ----
// El volumen se ajusta POR ADELANTADO (cuando no importa el retraso) para que
// en los momentos criticos solo se mande el comando de reproducir.
const byte VOL_INTERRUPTOR = 20;
const byte VOL_SECUENCIA = 25;  // tambien el de la pista de desactivando
const byte VOL_FINAL = 15;

// ---- SINCRONIZACION (ms) ----
const long LATENCIA_AUDIO = 200;     // desde que se manda play hasta que se oye (sube si LED/pantalla van ANTES que el sonido)
const long LATENCIA_REANUDAR = 0;    // al soltar # : lo que tarda el audio 8 en volver a oirse (sube si tras soltar el LED va ANTES que el sonido)
const long AJUSTE_LED = 0;           // >0 el LED va mas tarde, <0 va mas pronto

// Deriva entre el reloj del Arduino y el del DFPlayer (partes por millon).
// Se mira AL FINAL de la cuenta atras (los beeps rapidos / explosion):
//   LED va TARDE respecto al sonido  -> sube el valor
//   LED va ANTES que el sonido       -> bajalo (puede ser negativo)
// Cada 25 ppm = 1 ms a los 40 s. Ej: LED 100 ms tarde al final -> prueba 2500.
const long AJUSTE_RELOJ_PPM = 0;

// Tiempos (ms desde que empieza a sonar 0008.mp3) medidos sobre el propio audio
const unsigned long TIEMPO_BOMBA = 40050;   // inicio de la explosion
const unsigned long T_GOLPE_FINAL = 39018;  // golpe final: LED fijo hasta la explosion
const unsigned long DURACION_BEEP = 105;    // lo que dura cada beep (LED encendido)

// Instante exacto de cada beep dentro de 0008.mp3 (90 beeps), medidos con el analisis
// del audio (tono de 4240 Hz). Guardados en flash.
const uint16_t BEEPS[] PROGMEM = {
  1011, 1975, 2938, 3879, 4796, 5690, 6572, 7420, 8256, 9080,
  9870, 10648, 11414, 12157, 12888, 13597, 14293, 14966, 15640, 16290,
  16929, 17544, 18159, 18763, 19343, 19901, 20446, 21004, 21526, 22049,
  22548, 23035, 23523, 23999, 24463, 24905, 25358, 25787, 26205, 26623,
  27029, 27413, 27807, 28179, 28550, 28910, 29270, 29607, 29943, 30280,
  30594, 30907, 31221, 31522, 31813, 32103, 32382, 32660, 32916, 33183,
  33438, 33693, 33937, 34170, 34413, 34634, 34854, 35075, 35296, 35505,
  35714, 35911, 36097, 36283, 36480, 36656, 36840, 37015, 37176, 37352,
  37512, 37663, 37814, 37965, 38128, 38278, 38429, 38580, 38743, 38882
};
const byte NUM_BEEPS = sizeof(BEEPS) / sizeof(BEEPS[0]);

// ---- DURACIONES DE LOS SONIDOS (ms) ----
const unsigned long DUR_DESACTIVADA = 3000;  // lo que dura 0004.mp3 (pon la duracion real)
const unsigned long DUR_VICTORIA = 3000;     // lo que dura 0007.mp3 (pon la duracion real)

const unsigned long TIEMPO_DESACTIVACION = 12000;  // 12 s manteniendo la tecla
const unsigned long TIEMPO_RESULTADO = 8000;       // tras explotar, tiempo hasta poder reiniciar

const unsigned long LED_FINAL = 1000;

const unsigned long ANTIRREBOTE = 30;  // tras un cambio del interruptor se ignoran rebotes este tiempo

// ---- ANIMACION DE DECODIFICACION ----
const unsigned long REFRESCO_DECODIFICACION = 70;  // cada cuanto cambian los digitos aun sin descifrar
const unsigned long PERIODO_PARPADEO = 200;        // ms de cada fase al parpadear tras desactivar
const byte COL_CODIGO = 4;                         // columna donde empieza el codigo (7 digitos centrados en 16 columnas)

// --------------------------------
// ESTADOS
// --------------------------------

enum Estado {
  ESPERA,
  INTRODUCCION,
  CUENTA_ATRAS,
  DESACTIVANDO,
  DESACTIVADA,
  EXPLOSION
};

Estado estado = ESPERA;

// --------------------------------
// VARIABLES
// --------------------------------

char entrada[LONGITUD_CODIGO + 1];
byte posicion = 0;

unsigned long inicioAudio = 0;  // momento en que el audio 8 suena de verdad
unsigned long pausaAcum = 0;    // ms que el audio 8 ha estado en pausa (por el sonido de desactivando)
unsigned long inicioDesactivacion = 0;
unsigned long tiempoFin = 0;

byte indiceBeep = 0;  // siguiente beep de la tabla
unsigned long apagarLED = 0;
bool ledEncendido = false;

unsigned long ultimoMovimiento = 0;
int posicionAsterisco = 0;
int direccionAsterisco = 1;
bool pantallaIniciada = false;

// animacion de decodificacion
byte digitosFijados = 0;
byte fasePar = 0;  // 0 = codigo, 1 = asteriscos, 2 = en blanco
unsigned long ultimoPar = 0;
unsigned long ultimaDecodificacion = 0;

bool victoriaLanzada = false;

byte volumenActual = 255;           // ultimo volumen enviado al DFPlayer
unsigned long ultimoComandoDF = 0;  // cuando se mando el ultimo comando al DFPlayer

// secuencia de sonido al desactivar (sin delay): 1 = falta stopAdvertise, 2 = falta play
byte pasoFin = 0;
unsigned long momentoPaso = 0;

bool interruptorEncendido = false;  // estado ya filtrado (true = encendido)
unsigned long ultimoCambioLectura = 0;

bool teclaDesactivarPulsada = false;  // la actualiza el listener del teclado

// --------------------------------
// TECLADO: DETECTAR PULSAR / SOLTAR
// --------------------------------

void eventoTeclado(KeypadEvent tecla) {

  if (tecla != TECLA_DESACTIVAR) return;

  switch (teclado.getState()) {
    case PRESSED:
      teclaDesactivarPulsada = true;
      break;
    case RELEASED:
      teclaDesactivarPulsada = false;
      break;
    default:
      break;
  }
}

// --------------------------------
// UTILIDADES
// --------------------------------

// true si ya se ha llegado a ese momento (seguro aunque millis() de la vuelta)
bool llegado(unsigned long ahora, unsigned long momento) {
  return (long)(ahora - momento) >= 0;
}

// Envio DIRECTO de comandos al DFPlayer (trama de 10 bytes, sin pedir confirmacion).
// La libreria espera la respuesta del modulo despues de cada comando; esto no espera nada.
const unsigned long HUECO_DF = 40;  // minimo entre dos comandos seguidos

void enviarDF(byte comando, int parametro, bool conAck = false) {

  // Solo espera si el comando anterior fue hace menos de HUECO_DF ms.
  // Un comando suelto (pulsar interruptor o tecla) sale SIN ninguna espera.
  unsigned long pasado = millis() - ultimoComandoDF;
  if (pasado < HUECO_DF) delay(HUECO_DF - pasado);

  byte alto = (parametro >> 8) & 0xFF;
  byte bajo = parametro & 0xFF;
  byte feedback = conAck ? 0x01 : 0x00;  // 1 = el modulo responde cuando ha recibido el comando
  uint16_t suma = 0xFF + 0x06 + comando + feedback + alto + bajo;
  uint16_t checksum = 0 - suma;

  byte trama[10] = {
    0x7E, 0xFF, 0x06, comando, feedback, alto, bajo,
    (byte)(checksum >> 8), (byte)(checksum & 0xFF), 0xEF
  };

  if (conAck) {
    while (mp3Serial.available()) mp3Serial.read();  // limpia restos antiguos
  }

  mp3Serial.write(trama, 10);

  // Espera la respuesta del modulo (10 bytes, maximo 500 ms). Solo se usa al lanzar la
  // secuencia: el sonido ya esta en marcha, esto solo fija la referencia de tiempo
  // para el LED, igual que hacia la libreria al esperar su confirmacion.
  if (conAck) {
    unsigned long inicio = millis();
    byte recibidos = 0;
    while (recibidos < 10 && (millis() - inicio) < 500) {
      if (mp3Serial.available()) {
        mp3Serial.read();
        recibidos++;
      }
    }
  }

  ultimoComandoDF = millis();
}

void dfVolumen(byte v) {
  enviarDF(0x06, v);
}
void dfReproducir(int pista, bool conAck = false) {
  enviarDF(0x12, pista, conAck);
}  // /MP3/000X.mp3
void dfAdvertise(int pista) {
  enviarDF(0x13, pista);
}  // /ADVERT/000X.mp3
void dfStopAdvertise() {
  enviarDF(0x15, 0);
}
void dfStop() {
  enviarDF(0x16, 0);
}

// Solo manda el comando si el volumen cambia. El DFPlayer necesita un respiro
// entre comandos, asi que esto se llama POR ADELANTADO, nunca en el momento critico.
void fijarVolumen(byte volumen) {
  if (volumen == volumenActual) return;

  dfVolumen(volumen);

  volumenActual = volumen;
}

// Si el volumen ya esta puesto, esto es un unico comando y el sonido sale al instante
void reproducir(int pista, byte volumen, bool conAck = false) {
  fijarVolumen(volumen);
  dfReproducir(pista, conAck);
}

// El primer cambio se acepta AL INSTANTE (sin esperar); despues se ignoran los
// rebotes durante ANTIRREBOTE ms y se vuelve a comprobar el estado real.
void actualizarInterruptor(unsigned long ahora) {
  bool lectura = (digitalRead(INTERRUPTOR) == LOW);

  if (lectura != interruptorEncendido && (ahora - ultimoCambioLectura) >= ANTIRREBOTE) {
    interruptorEncendido = lectura;
    ultimoCambioLectura = ahora;
  }
}

// --------------------------------
// PANTALLA Y ESPERA
// --------------------------------

void limpiarEntrada() {
  lcd.clear();

  posicion = 0;
  entrada[0] = '\0';
}

void volverAEspera() {
  estado = ESPERA;

  posicion = 0;
  entrada[0] = '\0';

  digitalWrite(LED_ROJO, LOW);
  ledEncendido = false;

  lcd.clear();
  lcd.noDisplay();
  lcd.noBacklight();

  // Deja listo el volumen para que el sonido del interruptor salga al instante
  fijarVolumen(VOL_INTERRUPTOR);
}

void comenzarIntroduccion() {
  estado = INTRODUCCION;

  // Lo PRIMERO es el sonido; la pantalla se prepara despues
  reproducir(SND_INTERRUPTOR, VOL_INTERRUPTOR);

  lcd.backlight();
  lcd.display();
  limpiarEntrada();
}

// --------------------------------
// CUENTA ATRAS
// --------------------------------

void comenzarCuentaAtras() {

  estado = CUENTA_ATRAS;

  teclaDesactivarPulsada = false;  // hay que volver a pulsar para desactivar

  // Con confirmacion: vuelve cuando el modulo ya ha recibido el comando, y de ahi se cuenta
  reproducir(SND_SECUENCIA, VOL_SECUENCIA, true);

  // La referencia de tiempo es el momento en que el audio se OYE, no cuando se manda
  inicioAudio = millis() + LATENCIA_AUDIO;
  pausaAcum = 0;

  indiceBeep = 0;
  apagarLED = 0;
  digitalWrite(LED_ROJO, LOW);
  ledEncendido = false;

  pantallaIniciada = false;  // la pantalla cambia cuando empieza a sonar
}

void actualizarAsterisco(unsigned long ahora) {

  if (ahora - ultimoMovimiento >= 120) {

    ultimoMovimiento = ahora;

    lcd.setCursor(posicionAsterisco, 1);
    lcd.print(' ');

    posicionAsterisco += direccionAsterisco;

    if (posicionAsterisco >= 15) {
      posicionAsterisco = 15;
      direccionAsterisco = -1;
    }

    if (posicionAsterisco <= 0) {
      posicionAsterisco = 0;
      direccionAsterisco = 1;
    }

    lcd.setCursor(posicionAsterisco, 1);
    lcd.print('*');
  }
}

void actualizarPantalla(unsigned long ahora, long t) {

  if (t < 0) return;  // el audio todavia no suena

  if (!pantallaIniciada) {

    pantallaIniciada = true;

    lcd.clear();

    posicionAsterisco = 0;
    direccionAsterisco = 1;

    lcd.setCursor(0, 1);
    lcd.print('*');

    ultimoMovimiento = ahora;
    return;
  }

  actualizarAsterisco(ahora);
}

// LED sincronizado con la tabla de beeps medida sobre 0008.mp3
void actualizarLed(unsigned long ahora, long t) {

  if (t < 0) return;  // el audio todavia no suena

  // Golpe final del audio: LED fijo hasta la explosion
  if (t >= (long)T_GOLPE_FINAL + AJUSTE_LED) {
    digitalWrite(LED_ROJO, HIGH);
    ledEncendido = true;
    return;
  }

  // Apagar el beep actual
  if (ledEncendido && llegado(ahora, apagarLED)) {
    digitalWrite(LED_ROJO, LOW);
    ledEncendido = false;
  }

  // Encender el siguiente beep
  if (indiceBeep < NUM_BEEPS) {

    long tBeep = (long)pgm_read_word(&BEEPS[indiceBeep]) + AJUSTE_LED;

    if (t >= tBeep) {
      digitalWrite(LED_ROJO, HIGH);
      ledEncendido = true;

      apagarLED = ahora + DURACION_BEEP;
      indiceBeep++;
    }
  }
}

// Coloca el puntero de beeps en el primer beep que aun no ha sonado en el instante t
// (se usa al reanudar el audio tras soltar #, para que el LED vuelva a ir con el sonido)
void resincronizarBeeps(long t) {
  indiceBeep = 0;
  while (indiceBeep < NUM_BEEPS && (long)pgm_read_word(&BEEPS[indiceBeep]) + AJUSTE_LED <= t) {
    indiceBeep++;
  }
}

// Corrige la deriva del reloj: convierte ms medidos con millis() a ms de audio
long escalar(long ms) {
  return ms + (ms * AJUSTE_RELOJ_PPM) / 1000000L;
}

// true si en los proximos ~20 ms toca encender o apagar el LED.
// En ese caso NO se escribe en la pantalla (una escritura puede tardar >14 ms y retrasaria el beep).
bool bordeCerca(unsigned long ahora, long t) {
  const long VENTANA = 20;

  if (t < 0 || t >= (long)T_GOLPE_FINAL + AJUSTE_LED) return false;

  if (ledEncendido && (long)(apagarLED - ahora) <= VENTANA) return true;

  if (indiceBeep < NUM_BEEPS) {
    long tBeep = (long)pgm_read_word(&BEEPS[indiceBeep]) + AJUSTE_LED;
    if (tBeep - t <= VENTANA) return true;
  }

  return false;
}

// Segunda pasada del LED justo despues de escribir en pantalla, por si algun borde
// ha caido mientras el I2C estaba ocupado
void ledTrasPantalla(unsigned long ahora, long t) {
  unsigned long ahora2 = millis();
  actualizarLed(ahora2, t + (long)(ahora2 - ahora));
}

// --------------------------------
// ANIMACION DE DECODIFICACION
// --------------------------------
//
//      7355608          <- los digitos cambian al azar y se van fijando uno a uno
//                          (en el mismo sitio, centrados, que al introducir el codigo)
//

void dibujarDecodificacion(unsigned long ahora) {

  // Si la pantalla aun no se habia iniciado (audio sin sonar), se prepara el asterisco
  if (!pantallaIniciada) {
    pantallaIniciada = true;
    lcd.clear();
    posicionAsterisco = 0;
    direccionAsterisco = 1;
    lcd.setCursor(0, 1);
    lcd.print('*');
    ultimoMovimiento = ahora;
  }

  // Solo se escribe la fila de arriba: el asterisco de abajo sigue donde estaba
  lcd.setCursor(COL_CODIGO, 0);
  for (byte i = 0; i < LONGITUD_CODIGO; i++) {
    lcd.print((char)random('0', '9' + 1));
  }

  digitosFijados = 0;
  ultimaDecodificacion = ahora;
}

void actualizarDecodificacion(unsigned long ahora) {

  actualizarAsterisco(ahora);  // el asterisco sigue moviendose mientras se descifra

  unsigned long transcurrido = ahora - inicioDesactivacion;
  if (transcurrido > TIEMPO_DESACTIVACION) transcurrido = TIEMPO_DESACTIVACION;

  // Un digito se fija cada TIEMPO/(N+1): el ultimo queda fijo poco antes de terminar
  byte fijados = (transcurrido * (LONGITUD_CODIGO + 1UL)) / TIEMPO_DESACTIVACION;
  if (fijados > LONGITUD_CODIGO) fijados = LONGITUD_CODIGO;

  // Digitos que acaban de descifrarse
  while (digitosFijados < fijados) {
    lcd.setCursor(COL_CODIGO + digitosFijados, 0);
    lcd.print(CODIGO[digitosFijados]);
    digitosFijados++;
  }

  // Digitos aun sin descifrar: cambian al azar
  if (ahora - ultimaDecodificacion >= REFRESCO_DECODIFICACION) {

    ultimaDecodificacion = ahora;

    lcd.setCursor(COL_CODIGO + digitosFijados, 0);
    for (byte i = digitosFijados; i < LONGITUD_CODIGO; i++) {
      lcd.print((char)random('0', '9' + 1));
    }
  }
}

// Tras desactivar: parpadea entre el codigo, asteriscos y pantalla en blanco
void mostrarFaseParpadeo() {
  lcd.setCursor(COL_CODIGO, 0);

  if (fasePar == 0) lcd.print(CODIGO);
  else if (fasePar == 1) lcd.print("*******");
  else lcd.print("       ");
}

void actualizarParpadeo(unsigned long ahora) {
  if (ahora - ultimoPar >= PERIODO_PARPADEO) {
    ultimoPar = ahora;
    fasePar = (fasePar + 1) % 3;
    mostrarFaseParpadeo();
  }
}

// --------------------------------
// INTRODUCCION DEL CODIGO
// --------------------------------

void leerCodigo() {

  char tecla = teclado.getKey();

  if (tecla == NO_KEY) return;

  if (tecla == '*') {

    if (posicion > 0) {
      posicion--;
      entrada[posicion] = '\0';

      lcd.setCursor(COL_CODIGO + posicion, 0);
      lcd.print(' ');
    }
  }

  else if (tecla >= '0' && tecla <= '9' && posicion < LONGITUD_CODIGO) {

    entrada[posicion] = tecla;
    posicion++;
    entrada[posicion] = '\0';

    lcd.setCursor(COL_CODIGO + posicion - 1, 0);
    lcd.print(tecla);

    // Con el primer digito ya se deja puesto el volumen de la secuencia,
    // asi al acertar el codigo solo hay que mandar "play"
    if (posicion == 1) {
      fijarVolumen(VOL_SECUENCIA);
    }

    if (posicion == LONGITUD_CODIGO) {

      if (strcmp(entrada, CODIGO) == 0) {

        comenzarCuentaAtras();

      } else {

        delay(300);  // se ve el codigo fallido un instante y se borra
        limpiarEntrada();
      }
    }
  }
}

// --------------------------------
// DESACTIVACION Y FINALES
// --------------------------------

void comenzarDesactivacion(unsigned long ahora) {

  estado = DESACTIVANDO;

  inicioDesactivacion = ahora;

  // LO PRIMERO: pausa la secuencia y suena el sonido de desactivacion
  dfAdvertise(SND_DESACTIVANDO);

  // El LED NO se toca: sigue parpadeando aunque se mantenga #.
  // (El audio 8 queda en pausa dentro del DFPlayer; el reloj del audio se congela en el loop.)

  dibujarDecodificacion(ahora);

  Serial.println("Desactivacion iniciada");
}

void cancelarDesactivacion(unsigned long ahora) {

  estado = CUENTA_ATRAS;

  // Corta el sonido de desactivacion y la secuencia continua donde estaba
  dfStopAdvertise();

  // El audio 8 estuvo en pausa todo el tiempo que se mantuvo #:
  // se suma esa pausa para que el reloj del audio siga en su sitio...
  pausaAcum += (ahora - inicioDesactivacion) + LATENCIA_REANUDAR;

  // ...y el LED vuelve a ir con lo que se oye (el LED libre pudo adelantarse durante la pausa)
  long tAudio = escalar((long)(ahora - inicioAudio - pausaAcum));
  resincronizarBeeps(tAudio);
  digitalWrite(LED_ROJO, LOW);
  ledEncendido = false;

  // Se borran solo los digitos; el asterisco sigue donde estaba
  lcd.setCursor(COL_CODIGO, 0);
  lcd.print("       ");

  Serial.println("Desactivacion cancelada");
}

void bombaDesactivada(unsigned long ahora) {

  estado = DESACTIVADA;

  tiempoFin = ahora;
  victoriaLanzada = false;

  digitalWrite(LED_ROJO, LOW);
  ledEncendido = false;

  // Sonido de desactivada en 3 pasos escalonados (sin delay, ver loop):
  // volumen ahora -> stopAdvertise -> play. El modulo necesita unos ms tras cada uno.
  fijarVolumen(VOL_FINAL);
  pasoFin = 1;
  momentoPaso = ahora + 60;

  lcd.clear();
  fasePar = 0;
  ultimoPar = ahora;
  mostrarFaseParpadeo();

  Serial.println("DEFUSED");
  // El sonido "ct wins" se lanza en el loop cuando termina el sonido 4
}

void bombaExplota(unsigned long ahora) {

  if (estado == DESACTIVANDO) {
    dfStopAdvertise();
  }

  estado = EXPLOSION;

  tiempoFin = ahora;

  digitalWrite(LED_ROJO, HIGH);
  ledEncendido = true;

  lcd.clear();  // pantalla en blanco al explotar

  Serial.println("BOOM!");
}

// --------------------------------
// SETUP
// --------------------------------

void setup() {

  pinMode(LED_ROJO, OUTPUT);
  digitalWrite(LED_ROJO, LOW);

  pinMode(INTERRUPTOR, INPUT_PULLUP);

  randomSeed(analogRead(A0));  // para los digitos de la animacion

  teclado.addEventListener(eventoTeclado);
  teclado.setDebounceTime(5);  // reaccion mas rapida al pulsar (por defecto 10 ms)

  Serial.begin(9600);
  mp3Serial.begin(9600);

  lcd.init();
  Wire.setClock(400000);  // I2C rapido: cada escritura de pantalla bloquea menos y los beeps no se retrasan
  lcd.clear();
  lcd.noDisplay();  // pantalla apagada hasta encender el interruptor
  lcd.noBacklight();

  delay(1000);  // el DFPlayer tarda casi 1 s en arrancar

  if (!player.begin(mp3Serial)) {

    lcd.display();
    lcd.backlight();
    lcd.clear();
    lcd.print("ERROR DFPLAYER");
    lcd.setCursor(0, 1);
    lcd.print("Revisa SD/cables");

    Serial.println("Error al iniciar DFPlayer");

    while (true) {
      delay(100);
    }
  }

  player.volume(VOL_INTERRUPTOR);
  volumenActual = VOL_INTERRUPTOR;
}

// --------------------------------
// LOOP
// --------------------------------

void loop() {

  unsigned long ahora = millis();

  while (mp3Serial.available()) mp3Serial.read();  // descarta avisos del DFPlayer

  actualizarInterruptor(ahora);

  switch (estado) {

    case ESPERA:

      if (interruptorEncendido) {
        comenzarIntroduccion();
      }
      break;

    case INTRODUCCION:

      if (!interruptorEncendido) {
        dfStop();
        volverAEspera();
      } else {
        leerCodigo();
      }
      break;

    case CUENTA_ATRAS:
    case DESACTIVANDO:
      {

        teclado.getKey();  // actualiza el estado de la tecla (el listener hace el resto)

        // tLed: reloj que NUNCA se para (el LED sigue parpadeando aunque se mantenga #)
        long tBase = (long)(ahora - inicioAudio - pausaAcum);
        long tLed = escalar(tBase);

        // t: posicion REAL del audio 8. Mientras se mantiene #, el DFPlayer lo tiene en pausa
        // (suena el aviso de desactivando), asi que este reloj se congela.
        long t = tLed;
        if (estado == DESACTIVANDO) t = escalar(tBase - (long)(ahora - inicioDesactivacion));

        if (t >= (long)TIEMPO_BOMBA) {
          bombaExplota(ahora);
          break;
        }

        // Primero la tecla (respuesta inmediata), luego lo demas
        if (estado == CUENTA_ATRAS && teclaDesactivarPulsada) {
          comenzarDesactivacion(ahora);
        }

        // El LED va antes que las escrituras de pantalla para que no se retrase ningun beep
        actualizarLed(ahora, tLed);

        // Si va a tocar un borde del LED enseguida, no se toca la pantalla en esta pasada
        bool pantallaLibre = !bordeCerca(ahora, tLed);

        if (estado == CUENTA_ATRAS) {

          if (pantallaLibre) {
            actualizarPantalla(ahora, t);
            ledTrasPantalla(ahora, tLed);
          }

        } else {  // DESACTIVANDO

          if (!teclaDesactivarPulsada) {
            cancelarDesactivacion(ahora);
          } else if (ahora - inicioDesactivacion >= TIEMPO_DESACTIVACION) {
            bombaDesactivada(ahora);
          } else if (pantallaLibre) {
            actualizarDecodificacion(ahora);
            ledTrasPantalla(ahora, tLed);
          }
        }

        break;
      }

    case DESACTIVADA:
    case EXPLOSION:
      {

        if (estado == DESACTIVADA) {
          actualizarParpadeo(ahora);

          if (pasoFin == 1 && llegado(ahora, momentoPaso)) {
            dfStopAdvertise();
            pasoFin = 2;
            momentoPaso = ahora + 120;
          } else if (pasoFin == 2 && llegado(ahora, momentoPaso)) {
            dfReproducir(SND_DESACTIVADA);
            tiempoFin = ahora;  // los tiempos cuentan desde que empieza a sonar
            pasoFin = 0;
          }
        }

        // "ct wins" entra cuando termina el sonido de desactivacion, sin cortarlo
        if (estado == DESACTIVADA && pasoFin == 0 && !victoriaLanzada && llegado(ahora, tiempoFin + DUR_DESACTIVADA)) {
          reproducir(SND_VICTORIADESACTIVADA, VOL_FINAL);
          victoriaLanzada = true;
        }

        if (estado == EXPLOSION && ledEncendido && llegado(ahora, tiempoFin + LED_FINAL)) {
          digitalWrite(LED_ROJO, LOW);
          ledEncendido = false;
        }

        unsigned long espera = (estado == DESACTIVADA)
                                 ? (DUR_DESACTIVADA + DUR_VICTORIA)
                                 : TIEMPO_RESULTADO;

        // Cuando se apaga el interruptor, vuelve a quedar listo para otra partida
        if (ahora - tiempoFin >= espera && !interruptorEncendido) {
          volverAEspera();
        }
        break;
      }
  }
}