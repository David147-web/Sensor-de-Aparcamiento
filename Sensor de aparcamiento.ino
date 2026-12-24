#include <LiquidCrystal.h>

const byte Trigger = 3;
const byte Echo = 2;
const byte rojo = 4;
const byte amarillo = 5;
const byte verde = 6;
const byte buzzer = 13;

const unsigned long timeoutEcoUs = 30000UL;
const unsigned int duracionPitidoMs = 80;

LiquidCrystal lcd(7, 8, 9, 10, 11, 12);

unsigned long ultimoPitido = 0;
unsigned long inicioPitido = 0;
unsigned int intervaloPitidoMs = 0;
bool buzzerEncendido = false;

void mostrarLinea(byte fila, const char *texto)
{
  lcd.setCursor(0, fila);
  lcd.print("                ");
  lcd.setCursor(0, fila);
  lcd.print(texto);
}

bool leerDistancia(unsigned long &distanciaCm)
{
  digitalWrite(Trigger, LOW);
  delayMicroseconds(2);
  digitalWrite(Trigger, HIGH);
  delayMicroseconds(10);
  digitalWrite(Trigger, LOW);

  unsigned long duracion = pulseIn(Echo, HIGH, timeoutEcoUs);
  if (duracion == 0)
  {
    return false;
  }

  distanciaCm = duracion / 58UL;
  return true;
}

void actualizarLuces(unsigned long distanciaCm)
{
  digitalWrite(verde, distanciaCm >= 40);
  digitalWrite(amarillo, distanciaCm < 40 && distanciaCm >= 20);
  digitalWrite(rojo, distanciaCm < 20);
}

void actualizarBuzzer(unsigned long distanciaCm, unsigned long ahora)
{
  unsigned int nuevoIntervalo = 0;
  if (distanciaCm < 40 && distanciaCm >= 20)
  {
    nuevoIntervalo = 700;
  }
  else if (distanciaCm < 20 && distanciaCm > 5)
  {
    nuevoIntervalo = 250;
  }

  if (distanciaCm <= 5)
  {
    tone(buzzer, 1500);
    buzzerEncendido = true;
    intervaloPitidoMs = 0;
    return;
  }

  if (nuevoIntervalo == 0)
  {
    noTone(buzzer);
    buzzerEncendido = false;
    intervaloPitidoMs = 0;
    return;
  }

  if (nuevoIntervalo != intervaloPitidoMs)
  {
    intervaloPitidoMs = nuevoIntervalo;
    ultimoPitido = ahora - nuevoIntervalo;
  }

  if (buzzerEncendido && ahora - inicioPitido >= duracionPitidoMs)
  {
    noTone(buzzer);
    buzzerEncendido = false;
  }

  if (!buzzerEncendido && ahora - ultimoPitido >= intervaloPitidoMs)
  {
    tone(buzzer, 1500);
    buzzerEncendido = true;
    inicioPitido = ahora;
    ultimoPitido = ahora;
  }
}

void setup()
{
  Serial.begin(9600);
  pinMode(Trigger, OUTPUT);
  pinMode(Echo, INPUT);
  pinMode(rojo, OUTPUT);
  pinMode(amarillo, OUTPUT);
  pinMode(verde, OUTPUT);
  pinMode(buzzer, OUTPUT);

  digitalWrite(Trigger, LOW);
  lcd.begin(16, 2);
  mostrarLinea(0, "Iniciando sensor");
  delay(1500);
  lcd.clear();
}

void loop()
{
  unsigned long distanciaCm = 0;
  unsigned long ahora = millis();

  if (!leerDistancia(distanciaCm))
  {
    digitalWrite(rojo, LOW);
    digitalWrite(amarillo, LOW);
    digitalWrite(verde, LOW);
    noTone(buzzer);
    buzzerEncendido = false;
    intervaloPitidoMs = 0;

    Serial.println("Sin lectura del sensor");
    mostrarLinea(0, "Sensor sin eco");
    mostrarLinea(1, "Revisar sensor");
    delay(50);
    return;
  }

  Serial.print("Distancia: ");
  Serial.print(distanciaCm);
  Serial.println(" cm");

  char lineaDistancia[17];
  snprintf(lineaDistancia, sizeof(lineaDistancia), "Dist: %3lu cm", distanciaCm);
  mostrarLinea(0, lineaDistancia);

  if (distanciaCm >= 40)
  {
    mostrarLinea(1, "Estado: Seguro");
  }
  else if (distanciaCm > 5)
  {
    mostrarLinea(1, distanciaCm >= 20 ? "Estado: Aviso" : "Estado: Peligro");
  }
  else
  {
    mostrarLinea(1, "Estado: Muy cerca");
  }

  actualizarLuces(distanciaCm);
  actualizarBuzzer(distanciaCm, ahora);
  delay(20);
}
