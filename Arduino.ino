#include <SoftwareSerial.h>
#include <DHT.h>

// Configuración de SoftwareSerial para la Pico (RX=2, TX=3)
SoftwareSerial picoSerial(2, 3); 

// Pines de los sensores
const int LDR_PIN = A2;     // Fotoresistencia
const int LM35_PIN = A1;    // LM35
const int MIC_PIN = A0;     // Micrófono (KY-038)

// Configuración del DHT11
#define DHTPIN 7      // Pin digital D7
#define DHTTYPE DHT11 // Tipo de sensor
DHT dht(DHTPIN, DHTTYPE);

void setup() {
  // Iniciamos ambos puertos seriales
  Serial.begin(9600);      // Para el monitor del Arduino
  picoSerial.begin(9600);  // Para enviar a la Rasp/Pico (Thonny)

  Serial.println("--- Iniciando lecturas ---");
  picoSerial.println("--- Iniciando lecturas (desde Arduino) ---");
  
  dht.begin(); 
}

void loop() {
  // 1. LECTURA DE TODOS LOS VALORES
  int ldrValue = analogRead(LDR_PIN);
  int lm35Value = analogRead(LM35_PIN);
  int micValue = analogRead(MIC_PIN);
  float humidity = dht.readHumidity();
  float temperature = dht.readTemperature();

  // Verificación de errores del DHT
  if (isnan(humidity) || isnan(temperature)) {
    Serial.println("¡Error al leer del sensor DHT!");
    picoSerial.println("¡Error al leer del sensor DHT!");
    return; 
  }

  // 2. ENVIAR DATOS FORMATEADOS
  // Lo enviamos tanto al Monitor Serial (PC) como al picoSerial (Raspberry)
  // para que en Thonny se vea igual de ordenado.

  // --- Fotoresistencia ---
  String msgLDR = "Valor de Fotoresistencia: " + String(ldrValue);
  Serial.println(msgLDR);
  picoSerial.println(msgLDR);

  // --- LM35 ---
  String msgLM35 = "Valor de LM35: " + String(lm35Value);
  Serial.println(msgLM35);
  picoSerial.println(msgLM35);

  // --- Micrófono ---
  String msgMic = "Valor de KY-038: " + String(micValue);
  Serial.println(msgMic);
  picoSerial.println(msgMic);

  // --- Humedad ---
  String msgHum = "Valor de DHT11-Humedad: " + String(humidity) + " %";
  Serial.println(msgHum);
  picoSerial.println(msgHum);

  // --- Temperatura ---
  String msgTemp = "Valor de DHT11-Temperatura: " + String(temperature) + " C";
  Serial.println(msgTemp);
  picoSerial.println(msgTemp);

  // --- Separador ---
  String separador = "-----------------------------";
  Serial.println(separador);
  picoSerial.println(separador);

  delay(2000); // Espera 2 segundos
}