// #include <Arduino.h>
// #include <WiFi.h>
// #include <WebServer.h>
// #include <SPI.h>
// #include <MFRC522.h>
// #include "DHT.h"
// #include <HTTPClient.h>

// #define LED_VERMELHO 17
// #define LED_BRANCO   16
// #define LED_AZUL     4
// #define LED_VERDE    5
// #define BUZZER       15

// #define DHT_PIN  18
// #define DHT_TYPE DHT11
// #define RST_PIN  13
// #define SS_PIN   23

// DHT dht(DHT_PIN, DHT_TYPE);
// MFRC522 rfid(SS_PIN, RST_PIN);
// WebServer server(80);

// const char* ssid     = "LoRa32-AP";
// const char* password = "12345678";

// const char* BACKEND_URL = "http://192.168.4.2/api/people-detection/";

// float temperatura = 0.0;
// float umidade     = 0.0;
// String ultimoRFID = "";
// unsigned long ultimoTempoLeitura = 0;

// bool ledBrancoOn = false;
// bool ledAzulOn   = false;
// bool temPresenca = false;

// byte uidAutorizado[] = {0xE6, 0xB2, 0x8B, 0xF9};

// void logLine(String msg) {
//   Serial.println("------------------------------------------------");
//   Serial.println(msg);
//   Serial.println("------------------------------------------------");
// }

// void logEvent(String tipo, String msg) {
//   Serial.printf("[%s] %s\n", tipo.c_str(), msg.c_str());
// }

// void acenderLED(int pin, bool estado) {
//   digitalWrite(pin, estado ? HIGH : LOW);
// }

// bool isUidAutorizado() {
//   if (rfid.uid.size != 4) return false;
//   for (byte i = 0; i < 4; i++) {
//     if (rfid.uid.uidByte[i] != uidAutorizado[i]) return false;
//   }
//   return true;
// }

// void testeInicial() {
//   logLine("INICIANDO TESTE DE LEDS E BUZZER");

//   int leds[] = {LED_AZUL, LED_VERDE, LED_BRANCO, LED_VERMELHO};
//   const char* nomes[] = {"AZUL", "VERDE", "BRANCO", "VERMELHO"};

//   for (int i = 0; i < 4; i++) {
//     logEvent("LED", String("Ligando LED_") + nomes[i]);
//     acenderLED(leds[i], true);
//     delay(300);
//     acenderLED(leds[i], false);
//     delay(100);
//   }

//   logEvent("TESTE", "Acendendo todos os LEDs");
//   for (int i = 0; i < 4; i++) acenderLED(leds[i], true);
//   delay(500);

//   logEvent("BUZZER", "Beep curto");
//   digitalWrite(BUZZER, HIGH); delay(150); digitalWrite(BUZZER, LOW); delay(200);

//   logEvent("BUZZER", "Beep longo");
//   digitalWrite(BUZZER, HIGH); delay(800); digitalWrite(BUZZER, LOW); delay(300);

//   logEvent("TESTE", "Piscar rápido final");
//   for (int j = 0; j < 3; j++) {
//     for (int i = 0; i < 4; i++) acenderLED(leds[i], LOW);
//     delay(100);
//     for (int i = 0; i < 4; i++) acenderLED(leds[i], HIGH);
//     delay(100);
//   }

//   for (int i = 0; i < 4; i++) acenderLED(leds[i], LOW);
//   digitalWrite(BUZZER, LOW);
//   logLine("TESTE DE LEDS E BUZZER CONCLUIDO ✅");
// }

// void sendCORS() {
//   server.sendHeader("Access-Control-Allow-Origin", "*");
//   server.sendHeader("Access-Control-Allow-Methods", "GET,POST,OPTIONS");
//   server.sendHeader("Access-Control-Allow-Headers", "Content-Type");
// }

// void handleOptions() {
//   sendCORS();
//   server.send(204);
// }

// void sendStatusToBackend() {
//   HTTPClient http;

//   logEvent("HTTP", String("Enviando status para backend: ") +
//                     "T=" + String(temperatura, 1) +
//                     " U=" + String(umidade, 1) +
//                     " RFID=" + ultimoRFID);

//   http.begin(BACKEND_URL);  // http://192.168.4.2/api/people-detection/
//   http.addHeader("Content-Type", "application/x-www-form-urlencoded");

//   String body = "temperatura=" + String(temperatura, 1) +
//                 "&umidade=" + String(umidade, 1) +
//                 "&ultimo_rfid=" + ultimoRFID;

//   int httpCode = http.POST(body);

//   if (httpCode > 0) {
//     String payload = http.getString();
//     logEvent("HTTP", "Resposta backend (" + String(httpCode) + "): " + payload);
//   } else {
//     logEvent("HTTP", "Falha ao enviar para backend: " + String(httpCode));
//   }

//   http.end();
// }

// void handleStatus() {
//   sendCORS();
//   String json = "{";
//   json += "\"temperatura\":" + String(temperatura, 1);
//   json += ",\"umidade\":" + String(umidade, 1);
//   json += ",\"ultimo_rfid\":\"" + ultimoRFID + "\"";
//   json += ",\"led_branco\":" + String(ledBrancoOn ? 1 : 0);
//   json += ",\"led_azul\":"   + String(ledAzulOn   ? 1 : 0);
//   json += ",\"tem_presenca\":"+ String(temPresenca ? 1 : 0);
//   json += "}";
//   server.send(200, "application/json", json);
// }

// void handleLedOnOff() {
//   sendCORS();
//   String valor = server.arg("on_off");
//   if (valor == "") {
//     server.send(400, "text/plain", "Parametro 'on_off' obrigatorio (on/off)");
//     return;
//   }

//   bool liga = (valor == "on" || valor == "ON" || valor == "1" || valor == "true");
//   ledBrancoOn = liga;
//   acenderLED(LED_BRANCO, liga);

//   logEvent("LED", String("LED BRANCO ") + (liga ? "LIGADO via on_off" : "DESLIGADO via on_off"));
//   server.send(200, "text/plain", String("LED branco ") + (liga ? "ligado" : "desligado"));
// }

// void handlePresenca() {
//   sendCORS();
//   String valor = server.arg("tem_presenca");
//   if (valor == "") {
//     server.send(400, "text/plain", "Parametro 'tem_presenca' obrigatorio (yes/no)");
//     return;
//   }

//   temPresenca = (valor == "yes" || valor == "YES" || valor == "1" || valor == "true");
//   ledBrancoOn = temPresenca;
//   acenderLED(LED_BRANCO, temPresenca);

//   logEvent("PRESENCA", String("tem_presenca=") + (temPresenca ? "YES" : "NO"));
//   server.send(200, "text/plain", temPresenca ? "Presenca detectada, luz acesa" : "Sem presenca, luz apagada");
// }

// // ANY /led_azul?status=on|off
// void handleLedAzul() {
//   sendCORS();
//   String status = server.arg("status");
//   if (status == "on") {
//     ledAzulOn = true;
//     acenderLED(LED_AZUL, true);
//     logEvent("LED", "LED AZUL LIGADO via API");
//     server.send(200, "text/plain", "LED azul ligado");
//   } else {
//     ledAzulOn = false;
//     acenderLED(LED_AZUL, false);
//     logEvent("LED", "LED AZUL DESLIGADO via API");
//     server.send(200, "text/plain", "LED azul desligado");
//   }
// }

// void setup() {
//   Serial.begin(115200);
//   delay(500);

//   pinMode(LED_VERMELHO, OUTPUT);
//   pinMode(LED_BRANCO,   OUTPUT);
//   pinMode(LED_AZUL,     OUTPUT);
//   pinMode(LED_VERDE,    OUTPUT);
//   pinMode(BUZZER,       OUTPUT);

//   testeInicial();

//   dht.begin();
//   SPI.begin(19, 12, 22, 23);
//   rfid.PCD_Init();

//   WiFi.softAP(ssid, password);
//   IPAddress IP = WiFi.softAPIP();
//   logEvent("WIFI", "Access Point ativo: SSID=" + String(ssid) + " | IP=" + IP.toString());

//   // Endpoints
//   server.on("/status",    HTTP_GET,  handleStatus);
//   server.on("/luz",       HTTP_ANY,  handleLedOnOff);
//   server.on("/presenca",  HTTP_ANY,  handlePresenca);
//   server.on("/led_azul",  HTTP_ANY,  handleLedAzul);

//   server.onNotFound([]() {
//     if (server.method() == HTTP_OPTIONS) handleOptions();
//     else {
//       sendCORS();
//       server.send(404, "text/plain", "Endpoint nao encontrado");
//     }
//   });

//   server.begin();
//   logEvent("HTTP", "Servidor Web ativo na porta 80");
// }

// void loop() {
//   server.handleClient();

//   unsigned long agora = millis();

//   if (agora - ultimoTempoLeitura > 5000) {
//     temperatura = dht.readTemperature();
//     umidade     = dht.readHumidity();
//     if (!isnan(temperatura) && !isnan(umidade)) {
//       logEvent("DHT", "Temp=" + String(temperatura) + "C  Umid=" + String(umidade) + "%");
//       sendStatusToBackend();
//     } else {
//       logEvent("DHT", "Falha na leitura do DHT");
//     }
//     ultimoTempoLeitura = agora;
//   }

//   if (rfid.PICC_IsNewCardPresent() && rfid.PICC_ReadCardSerial()) {
//     ultimoRFID = "";
//     for (byte i = 0; i < rfid.uid.size; i++) {
//       if (rfid.uid.uidByte[i] < 0x10) ultimoRFID += "0";
//       ultimoRFID += String(rfid.uid.uidByte[i], HEX);
//     }
//     ultimoRFID.toUpperCase();
//     logEvent("RFID", "Cartao detectado: " + ultimoRFID);

//     bool autorizado = isUidAutorizado();

//     if (autorizado) {
//       logEvent("RFID", "Acesso PERMITIDO");
//       acenderLED(LED_VERDE, true);
//       acenderLED(LED_VERMELHO, false);

//       for (int i = 0; i < 2; i++) {
//         digitalWrite(BUZZER, HIGH);
//         delay(150);
//         digitalWrite(BUZZER, LOW);
//         delay(150);
//       }
//       delay(1000);
//     } else {
//       logEvent("RFID", "Acesso NEGADO");
//       acenderLED(LED_VERDE, false);
//       acenderLED(LED_VERMELHO, true);

//       digitalWrite(BUZZER, HIGH);
//       delay(800);
//       digitalWrite(BUZZER, LOW);
//     }

//     acenderLED(LED_VERDE, false);
//     acenderLED(LED_VERMELHO, false);
//     sendStatusToBackend();

//     rfid.PICC_HaltA();
//     rfid.PCD_StopCrypto1();
//   }
// }

// === Bibliotecas ===
#include <Arduino.h>
#include <WiFi.h>
#include <WebServer.h>
#include <SPI.h>
#include <MFRC522.h>
#include "DHT.h"
#include <HTTPClient.h>
#include <WiFiClientSecure.h>

// === Hardware ===
#define LED_VERMELHO 17
#define LED_BRANCO 16
#define LED_AZUL 4
#define LED_VERDE 5
#define BUZZER 15

#define DHT_PIN 18
#define DHT_TYPE DHT11
#define RST_PIN 13
#define SS_PIN 23

DHT dht(DHT_PIN, DHT_TYPE);
MFRC522 rfid(SS_PIN, RST_PIN);
WebServer server(80);

// === WiFi AP ===
const char *ssid = "WIFI_EDUC_CFP501";
const char *password = "SENAICAMPINAS501";

// === Backend Local ===
const char *BACKEND_URL = "http://192.168.4.2/api/people-detection/";

// === Google Sheets ===
WiFiClientSecure client;
const char *host = "script.google.com";
const int httpsPort = 443;
const char *GScriptId = "AKfycbzpiTyg9h4_RLUg9HauQ_RTGS6ZGTmk4f3viKq7BLcVhQHURLzjCm1yPRmquBevyJMqmQ";
String url = String("/macros/s/") + GScriptId + "/exec";

// === Variáveis ===
float temperatura = 0.0;
float umidade = 0.0;
String ultimoRFID = "";
unsigned long ultimoTempoLeitura = 0;

bool ledBrancoOn = false;
bool ledAzulOn = false;
bool temPresenca = false;

byte uidAutorizado[] = {0xE6, 0xB2, 0x8B, 0xF9};

// === Funções utilitárias ===
void logLine(String msg)
{
  Serial.println("------------------------------------------------");
  Serial.println(msg);
  Serial.println("------------------------------------------------");
}

void logEvent(String tipo, String msg)
{
  Serial.printf("[%s] %s\n", tipo.c_str(), msg.c_str());
}

void acenderLED(int pin, bool estado)
{
  digitalWrite(pin, estado ? HIGH : LOW);
}

bool isUidAutorizado()
{
  if (rfid.uid.size != 4)
    return false;
  for (byte i = 0; i < 4; i++)
    if (rfid.uid.uidByte[i] != uidAutorizado[i])
      return false;
  return true;
}

// === Teste inicial ===
void testeInicial()
{
  logLine("INICIANDO TESTE DE LEDS E BUZZER");

  int leds[] = {LED_AZUL, LED_VERDE, LED_BRANCO, LED_VERMELHO};
  const char *nomes[] = {"AZUL", "VERDE", "BRANCO", "VERMELHO"};

  for (int i = 0; i < 4; i++)
  {
    logEvent("LED", String("Ligando LED_") + nomes[i]);
    acenderLED(leds[i], true);
    delay(300);
    acenderLED(leds[i], false);
    delay(100);
  }

  logEvent("TESTE", "Acendendo todos os LEDs");
  for (int i = 0; i < 4; i++)
    acenderLED(leds[i], true);
  delay(500);

  logEvent("BUZZER", "Beep curto");
  digitalWrite(BUZZER, HIGH);
  delay(150);
  digitalWrite(BUZZER, LOW);
  delay(200);

  logEvent("BUZZER", "Beep longo");
  digitalWrite(BUZZER, HIGH);
  delay(800);
  digitalWrite(BUZZER, LOW);
  delay(300);

  logEvent("TESTE", "Piscar rápido final");
  for (int j = 0; j < 3; j++)
  {
    for (int i = 0; i < 4; i++)
      acenderLED(leds[i], LOW);
    delay(100);
    for (int i = 0; i < 4; i++)
      acenderLED(leds[i], HIGH);
    delay(100);
  }

  for (int i = 0; i < 4; i++)
    acenderLED(leds[i], LOW);
  digitalWrite(BUZZER, LOW);
  logLine("TESTE DE LEDS E BUZZER CONCLUIDO");
}

// === CORS ===
void sendCORS()
{
  server.sendHeader("Access-Control-Allow-Origin", "*");
  server.sendHeader("Access-Control-Allow-Methods", "GET,POST,OPTIONS");
  server.sendHeader("Access-Control-Allow-Headers", "Content-Type");
}

void handleOptions()
{
  sendCORS();
  server.send(204);
}

// === Envio ao Backend ===
void sendStatusToBackend()
{
  HTTPClient http;

  http.begin(BACKEND_URL);
  http.addHeader("Content-Type", "application/x-www-form-urlencoded");

  String body =
      "temperatura=" + String(temperatura, 1) +
      "&umidade=" + String(umidade, 1) +
      "&ultimo_rfid=" + ultimoRFID;

  int httpCode = http.POST(body);

  if (httpCode > 0)
  {
    logEvent("HTTP", "Resposta backend: " + http.getString());
  }
  else
  {
    logEvent("HTTP", "Falha envio backend");
  }

  http.end();
}

// === Envio ao Google Sheets (TEMPERATURA) ===
void sendToGoogleSheets(float temperatura)
{

  String payload =
      "{\"sheet_name\": \"Sheet1\", "
      "\"temperatura\": " +
      String(temperatura, 1) +
      "}";

  Serial.println("Enviando Sheets: " + payload);

  if (!client.connect(host, httpsPort))
  {
    Serial.println("Falha na conexão HTTPS");
    return;
  }

  String request =
      String("POST ") + url + " HTTP/1.1\r\n" +
      "Host: " + host + "\r\n" +
      "Content-Type: application/json\r\n" +
      "Content-Length: " + payload.length() + "\r\n\r\n" +
      payload;

  client.print(request);

  while (client.connected())
  {
    String line = client.readStringUntil('\n');
    if (line == "\r")
      break;
  }

  String response = client.readString();
  Serial.println("Resposta Sheets: " + response);

  client.stop();
}

// === Endpoints JSON ===
void handleStatus()
{
  sendCORS();
  String json = "{";
  json += "\"temperatura\":" + String(temperatura, 1);
  json += ",\"umidade\":" + String(umidade, 1);
  json += ",\"ultimo_rfid\":\"" + ultimoRFID + "\"";
  json += ",\"led_branco\":" + (ledBrancoOn ? 1 : 0);
  json += ",\"led_azul\":" + (ledAzulOn ? 1 : 0);
  json += ",\"tem_presenca\":" + (temPresenca ? 1 : 0);
  json += "}";
  server.send(200, "application/json", json);
}

void handleLedOnOff()
{
  sendCORS();
  String valor = server.arg("on_off");
  bool liga = (valor == "on" || valor == "1" || valor == "true");
  ledBrancoOn = liga;
  acenderLED(LED_BRANCO, liga);
  server.send(200, "text/plain", liga ? "LED ligado" : "LED desligado");
}

void handlePresenca()
{
  sendCORS();
  String valor = server.arg("tem_presenca");
  temPresenca = (valor == "yes" || valor == "1" || valor == "true");
  ledBrancoOn = temPresenca;
  acenderLED(LED_BRANCO, temPresenca);
  server.send(200, "text/plain", temPresenca ? "Presença detectada" : "Sem presença");
}

void handleLedAzul()
{
  sendCORS();
  if (server.arg("status") == "on")
  {
    ledAzulOn = true;
    acenderLED(LED_AZUL, true);
    server.send(200, "text/plain", "LED azul ligado");
  }
  else
  {
    ledAzulOn = false;
    acenderLED(LED_AZUL, false);
    server.send(200, "text/plain", "LED azul desligado");
  }
}

// === SETUP ===
void setup()
{
  Serial.begin(115200);
  delay(500);

  pinMode(LED_VERMELHO, OUTPUT);
  pinMode(LED_BRANCO, OUTPUT);
  pinMode(LED_AZUL, OUTPUT);
  pinMode(LED_VERDE, OUTPUT);
  pinMode(BUZZER, OUTPUT);

  testeInicial();

  // Sensores
  dht.begin();
  SPI.begin(19, 12, 22, 23);
  rfid.PCD_Init();

  // WiFi AP
  WiFi.begin(ssid, password);

  while (WiFi.status() != WL_CONNECTED)
  {
    delay(500);
    Serial.print(".");
  }
  Serial.println("Conectado ao WiFi!");
  // HTTPS sem certificado
  client.setInsecure();

  // Rotas
  server.on("/status", HTTP_GET, handleStatus);
  server.on("/luz", HTTP_ANY, handleLedOnOff);
  server.on("/presenca", HTTP_ANY, handlePresenca);
  server.on("/led_azul", HTTP_ANY, handleLedAzul);

  server.onNotFound([]()
                    {
    if (server.method() == HTTP_OPTIONS) handleOptions();
    else {
      sendCORS();
      server.send(404, "text/plain", "Endpoint nao encontrado");
    } });

  server.begin();
  logEvent("HTTP", "Servidor Web iniciado");
}

// === LOOP PRINCIPAL ===
void loop()
{

  server.handleClient();
  unsigned long agora = millis();

  // Leitura do DHT11
  if (agora - ultimoTempoLeitura > 5000)
  {

    temperatura = dht.readTemperature();
    umidade = dht.readHumidity();

    if (!isnan(temperatura) && !isnan(umidade))
    {

      logEvent("DHT", "Temp=" + String(temperatura) + "C | Umid=" + String(umidade) + "%");

      // Envio para backend
      sendStatusToBackend();

      // Envio para Google Sheets
      sendToGoogleSheets(temperatura);
    }
    else
    {
      logEvent("DHT", "Falha na leitura do DHT");
    }

    ultimoTempoLeitura = agora;
  }

  // Leitura RFID
  if (rfid.PICC_IsNewCardPresent() && rfid.PICC_ReadCardSerial())
  {
    ultimoRFID = "";
    for (byte i = 0; i < rfid.uid.size; i++)
    {
      if (rfid.uid.uidByte[i] < 0x10)
        ultimoRFID += "0";
      ultimoRFID += String(rfid.uid.uidByte[i], HEX);
    }
    ultimoRFID.toUpperCase();
    logEvent("RFID", "Cartão detectado: " + ultimoRFID);

    bool autorizado = isUidAutorizado();

    if (autorizado)
    {
      acenderLED(LED_VERDE, true);
      for (int i = 0; i < 2; i++)
      {
        digitalWrite(BUZZER, HIGH);
        delay(150);
        digitalWrite(BUZZER, LOW);
        delay(150);
      }
    }
    else
    {
      acenderLED(LED_VERMELHO, true);
      digitalWrite(BUZZER, HIGH);
      delay(800);
      digitalWrite(BUZZER, LOW);
    }

    delay(1000);
    acenderLED(LED_VERDE, false);
    acenderLED(LED_VERMELHO, false);

    sendStatusToBackend();

    rfid.PICC_HaltA();
    rfid.PCD_StopCrypto1();
  }
}