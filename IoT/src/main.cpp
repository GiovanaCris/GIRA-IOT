#include <Arduino.h>
#include <WiFi.h>
#include <WebServer.h>
#include <SPI.h>
#include <MFRC522.h>
#include "DHT.h"
#include <HTTPClient.h>
#include <WiFiClientSecure.h>

// ================== DEFINIÇÃO DE PINOS ==================
#define LED_VERMELHO 17
#define LED_BRANCO   16
#define LED_AZUL     4
#define LED_VERDE    5
#define BUZZER       15

#define DHT_PIN  18
#define DHT_TYPE DHT11
#define RST_PIN  13
#define SS_PIN   23

// ================== OBJETOS DE SENSOR E RFID ==================
DHT dht(DHT_PIN, DHT_TYPE);
MFRC522 rfid(SS_PIN, RST_PIN);
WebServer server(80);

// ================== WIFI (SÓ STA) ==================
const char* staSsid     = "AAPM";
const char* staPassword = "";

// ================== BACKEND LOCAL (SE ESTIVER ACESSÍVEL PELA MESMA REDE) ==================
const char* BACKEND_URL = "http://192.168.234.48:8000/api/people-detection/";

// ================== GOOGLE APPS SCRIPT / SHEETS ==================
const char* gs_host = "script.google.com";
const int   gs_httpsPort = 443;

// ID do seu Apps Script (parte entre /s/ e /exec)
const char* GScriptId = "AKfycbyJBOErMANAYRJkqrXJXffHVOMhEc44mgx1g4tRzgZDCj1TvlauI-UdC_dz-VrfBpGf";
String gs_url = String("/macros/s/") + GScriptId + "/exec";
WiFiClientSecure gs_client;

// ================== VARIÁVEIS GLOBAIS ==================
float temperatura = 0.0;
float umidade     = 0.0;
String ultimoRFID = "";
unsigned long ultimoTempoLeitura = 0;

bool ledBrancoOn = false;
bool ledAzulOn   = false;
bool temPresenca = false;

// UID autorizado para teste (ajuste se quiser)
byte uidAutorizado[] = {0xE6, 0xB2, 0x8B, 0xF9};

// ================== FUNÇÕES UTILITÁRIAS ==================
void logLine(String msg) {
  Serial.println("------------------------------------------------");
  Serial.println(msg);
  Serial.println("------------------------------------------------");
}

void logEvent(String tipo, String msg) {
  Serial.printf("[%s] %s\n", tipo.c_str(), msg.c_str());
}

void acenderLED(int pin, bool estado) {
  digitalWrite(pin, estado ? HIGH : LOW);
}

bool isUidAutorizado() {
  if (rfid.uid.size != 4) return false;
  for (byte i = 0; i < 4; i++) {
    if (rfid.uid.uidByte[i] != uidAutorizado[i]) return false;
  }
  return true;
}

// ================== WIFI: CONECTAR / RECONECTAR ==================
void conectarWiFi() {
  WiFi.mode(WIFI_STA);
  WiFi.disconnect(true, true);
  delay(500);

  logEvent("WIFI", String("Conectando na rede: ") + staSsid);
  WiFi.begin(staSsid, staPassword);

  int tentativas = 0;
  while (WiFi.status() != WL_CONNECTED && tentativas < 30) {
    delay(500);
    Serial.print(".");
    tentativas++;
  }
  Serial.println();

  if (WiFi.status() == WL_CONNECTED) {
    IPAddress ip      = WiFi.localIP();
    IPAddress gateway = WiFi.gatewayIP();
    IPAddress mask    = WiFi.subnetMask();
    IPAddress dns1    = WiFi.dnsIP(0);
    IPAddress dns2    = WiFi.dnsIP(1);

    logEvent("WIFI", "Conectado com sucesso.");

    Serial.println("========================================");
    Serial.println(" ESP32 CONECTADO AO WIFI ");
    Serial.println("========================================");

    Serial.print("[WIFI] SSID conectado: ");
    Serial.println(WiFi.SSID());

    Serial.print("[WIFI] IP: ");
    Serial.println(ip);

    Serial.print("[WIFI] Gateway: ");
    Serial.println(gateway);

    Serial.print("[WIFI] Mascara: ");
    Serial.println(mask);

    Serial.print("[WIFI] DNS 1: ");
    Serial.println(dns1);

    Serial.print("[WIFI] DNS 2: ");
    Serial.println(dns2);

    Serial.print("[WIFI] MAC: ");
    Serial.println(WiFi.macAddress());

    Serial.print("[WIFI] RSSI (sinal): ");
    Serial.print(WiFi.RSSI());
    Serial.println(" dBm");

    Serial.println("----------------------------------------");
    Serial.print("[WIFI] ESP32 acessivel em: http://");
    Serial.print(ip);
    Serial.println("/status");
    Serial.println("Use esse endereco no navegador (mesma rede) para ver o JSON de status.");
    Serial.println("========================================");
  } else {
    logEvent("WIFI", "Falha ao conectar na rede (Google Sheets e backend podem nao funcionar)");
  }
}

void garantirWiFi() {
  if (WiFi.status() == WL_CONNECTED) return;
  logEvent("WIFI", "WiFi desconectado, tentando reconectar...");
  conectarWiFi();
}

// ================== TESTE INICIAL (LEDS E BUZZER) ==================
void testeInicial() {
  logLine("INICIANDO TESTE DE LEDS E BUZZER");

  int leds[] = {LED_AZUL, LED_VERDE, LED_BRANCO, LED_VERMELHO};
  const char* nomes[] = {"AZUL", "VERDE", "BRANCO", "VERMELHO"};

  for (int i = 0; i < 4; i++) {
    logEvent("LED", String("Ligando LED_") + nomes[i]);
    acenderLED(leds[i], true);
    delay(300);
    acenderLED(leds[i], false);
    delay(100);
  }

  logEvent("TESTE", "Acendendo todos os LEDs");
  for (int i = 0; i < 4; i++) acenderLED(leds[i], true);
  delay(500);

  logEvent("BUZZER", "Beep curto");
  digitalWrite(BUZZER, HIGH); delay(150); digitalWrite(BUZZER, LOW); delay(200);

  logEvent("BUZZER", "Beep longo");
  digitalWrite(BUZZER, HIGH); delay(800); digitalWrite(BUZZER, LOW); delay(300);

  logEvent("TESTE", "Piscar rápido final");
  for (int j = 0; j < 3; j++) {
    for (int i = 0; i < 4; i++) acenderLED(leds[i], LOW);
    delay(100);
    for (int i = 0; i < 4; i++) acenderLED(leds[i], HIGH);
    delay(100);
  }

  for (int i = 0; i < 4; i++) acenderLED(leds[i], LOW);
  digitalWrite(BUZZER, LOW);
  logLine("TESTE DE LEDS E BUZZER CONCLUIDO ✅");
}

// ================== CORS ==================
void sendCORS() {
  server.sendHeader("Access-Control-Allow-Origin", "*");
  server.sendHeader("Access-Control-Allow-Methods", "GET,POST,OPTIONS");
  server.sendHeader("Access-Control-Allow-Headers", "Content-Type");
}

void handleOptions() {
  sendCORS();
  server.send(204);
}

// ================== ENVIO PARA BACKEND LOCAL ==================
void sendStatusToBackend() {
  garantirWiFi();

  if (WiFi.status() != WL_CONNECTED) {
    logEvent("HTTP", "Sem WiFi, nao enviando para backend");
    return;
  }

  HTTPClient http;

  logEvent("HTTP", String("Enviando status para backend: ") +
                    "T=" + String(temperatura, 3) +   // 3 casas decimais
                    " U=" + String(umidade, 3) +
                    " RFID=" + ultimoRFID);

  http.begin(BACKEND_URL);
  http.addHeader("Content-Type", "application/x-www-form-urlencoded");

  String body = "temperatura=" + String(temperatura, 3) +
                "&umidade=" + String(umidade, 3) +
                "&ultimo_rfid=" + ultimoRFID;

  int httpCode = http.POST(body);

  if (httpCode > 0) {
    String payload = http.getString();
    logEvent("HTTP", "Resposta backend (" + String(httpCode) + "): " + payload);
  } else {
    logEvent("HTTP", "Falha ao enviar para backend: " + String(httpCode));
  }

  http.end();
}

// ================== ENVIO PARA GOOGLE SHEETS ==================
void sendToGoogleSheets(float temp, float hum) {
  garantirWiFi();

  if (WiFi.status() != WL_CONNECTED) {
    logEvent("GSHEETS", "WiFi nao conectado, nao enviando para Google Sheets");
    return;
  }

  gs_client.stop();
  gs_client.setInsecure();

  // aqui também com 3 casas: ex: 25.000, 60.123
  String values = String(temp, 3) + "," + String(hum, 3);

  String payload = "{\"command\": \"append_row\", \"sheet_name\": \"Sheet1\", \"values\": \"" + values + "\"}";

  logEvent("GSHEETS", "Enviando para Google Sheets: " + payload);

  if (!gs_client.connect(gs_host, gs_httpsPort)) {
    logEvent("GSHEETS", "Falha na conexao HTTPS com script.google.com");
    return;
  }

  String request =
    String("POST ") + gs_url + " HTTP/1.1\r\n" +
    "Host: " + gs_host + "\r\n" +
    "Content-Type: application/json\r\n" +
    "Content-Length: " + String(payload.length()) + "\r\n\r\n" +
    payload;

  gs_client.print(request);
  unsigned long t_start = millis();
  while (gs_client.connected() && millis() - t_start < 2000) {
    String line = gs_client.readStringUntil('\n');
    if (line.length() == 0) break;
    Serial.println(line);
  }

  gs_client.stop();
  logEvent("GSHEETS", "Envio para Google Sheets finalizado");
}

// ================== HANDLERS HTTP ==================
void handleStatus() {
  sendCORS();
  String json = "{";
  json += "\"temperatura\":" + String(temperatura, 3);
  json += ",\"umidade\":" + String(umidade, 3);
  json += ",\"ultimo_rfid\":\"" + ultimoRFID + "\"";
  json += ",\"led_branco\":" + String(ledBrancoOn ? 1 : 0);
  json += ",\"led_azul\":"   + String(ledAzulOn   ? 1 : 0);
  json += ",\"tem_presenca\":"+ String(temPresenca ? 1 : 0);
  json += "}";
  server.send(200, "application/json", json);
}

void handleLedOnOff() {
  sendCORS();
  String valor = server.arg("on_off");
  if (valor == "") {
    server.send(400, "text/plain", "Parametro 'on_off' obrigatorio (on/off)");
    return;
  }

  bool liga = (valor == "on" || valor == "ON" || valor == "1" || valor == "true");
  ledBrancoOn = liga;
  acenderLED(LED_BRANCO, liga);

  logEvent("LED", String("LED BRANCO ") + (liga ? "LIGADO via on_off" : "DESLIGADO via on_off"));
  server.send(200, "text/plain", String("LED branco ") + (liga ? "ligado" : "desligado"));
}

void handlePresenca() {
  sendCORS();
  String valor = server.arg("tem_presenca");
  if (valor == "") {
    server.send(400, "text/plain", "Parametro 'tem_presenca' obrigatorio (yes/no)");
    return;
  }

  temPresenca = (valor == "yes" || valor == "YES" || valor == "1" || valor == "true");
  ledBrancoOn = temPresenca;
  acenderLED(LED_BRANCO, temPresenca);

  logEvent("PRESENCA", String("tem_presenca=") + (temPresenca ? "YES" : "NO"));
  server.send(200, "text/plain", temPresenca ? "Presenca detectada, luz acesa" : "Sem presenca, luz apagada");
}

// /led_azul?status=on|off
void handleLedAzul() {
  sendCORS();
  String status = server.arg("status");
  if (status == "on") {
    ledAzulOn = true;
    acenderLED(LED_AZUL, true);
    logEvent("LED", "LED AZUL LIGADO via API");
    server.send(200, "text/plain", "LED azul ligado");
  } else {
    ledAzulOn = false;
    acenderLED(LED_AZUL, false);
    logEvent("LED", "LED AZUL DESLIGADO via API");
    server.send(200, "text/plain", "LED azul desligado");
  }
}

// ================== SETUP ==================
void setup() {
  Serial.begin(115200);
  delay(500);

  pinMode(LED_VERMELHO, OUTPUT);
  pinMode(LED_BRANCO,   OUTPUT);
  pinMode(LED_AZUL,     OUTPUT);
  pinMode(LED_VERDE,    OUTPUT);
  pinMode(BUZZER,       OUTPUT);

  testeInicial();

  dht.begin();
  SPI.begin(19, 12, 22, 23);
  rfid.PCD_Init();

  // Conecta na rede AAPM
  conectarWiFi();

  // Endpoints HTTP
  server.on("/status",    HTTP_GET,  handleStatus);
  server.on("/luz",       HTTP_ANY,  handleLedOnOff);
  server.on("/presenca",  HTTP_ANY,  handlePresenca);
  server.on("/led_azul",  HTTP_ANY,  handleLedAzul);

  server.onNotFound([]() {
    if (server.method() == HTTP_OPTIONS) handleOptions();
    else {
      sendCORS();
      server.send(404, "text/plain", "Endpoint nao encontrado");
    }
  });

  server.begin();
  logEvent("HTTP", "Servidor Web ativo na porta 80");
}

// ================== LOOP ==================
void loop() {
  server.handleClient();

  unsigned long agora = millis();

  // Leitura periódica do DHT + envio para backend + Google Sheets
  if (agora - ultimoTempoLeitura > 5000) {
    temperatura = dht.readTemperature();
    umidade     = dht.readHumidity();

    if (!isnan(temperatura) && !isnan(umidade)) {
      logEvent("DHT", "Temp=" + String(temperatura, 3) + "C  Umid=" + String(umidade, 3) + "%");

      // Envia para seu backend (se acessível pela rede)
      sendStatusToBackend();

      // Envia para Google Sheets
      sendToGoogleSheets(temperatura, umidade);

    } else {
      logEvent("DHT", "Falha na leitura do DHT");
    }
    ultimoTempoLeitura = agora;
  }

  // Leitura do RFID
  if (rfid.PICC_IsNewCardPresent() && rfid.PICC_ReadCardSerial()) {
    ultimoRFID = "";
    for (byte i = 0; i < rfid.uid.size; i++) {
      if (rfid.uid.uidByte[i] < 0x10) ultimoRFID += "0";
      ultimoRFID += String(rfid.uid.uidByte[i], HEX);
    }
    ultimoRFID.toUpperCase();
    logEvent("RFID", "Cartao detectado: " + ultimoRFID);

    bool autorizado = isUidAutorizado();

    if (autorizado) {
      logEvent("RFID", "Acesso PERMITIDO");
      acenderLED(LED_VERDE, true);
      acenderLED(LED_VERMELHO, false);

      for (int i = 0; i < 2; i++) {
        digitalWrite(BUZZER, HIGH);
        delay(150);
        digitalWrite(BUZZER, LOW);
        delay(150);
      }
      delay(1000);
    } else {
      logEvent("RFID", "Acesso NEGADO");
      acenderLED(LED_VERDE, false);
      acenderLED(LED_VERMELHO, true);

      digitalWrite(BUZZER, HIGH);
      delay(800);
      digitalWrite(BUZZER, LOW);
    }

    acenderLED(LED_VERDE, false);
    acenderLED(LED_VERMELHO, false);
    sendStatusToBackend();

    rfid.PICC_HaltA();
    rfid.PCD_StopCrypto1();
  }
}
