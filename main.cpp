#include <Arduino.h>
#include <DHT.h>
#include <WiFi.h>
#include <WebServer.h>

#define DHTPIN 5        // Pino onde o DHT22 está conectado
#define DHTTYPE DHT11   // Tipo do sensor (DHT22)
#define LED_PIN_1 18    // LED controlado via /led_control
#define LED_PIN_2 19    // LED controlado pela temperatura

DHT dht(DHTPIN, DHTTYPE); // Criação do objeto DHT

// Configurações do Access Point
const char* ssid = "ESP32_AP";
const char* password = "12345678";

WebServer server(80);

// Função para obter a temperatura e umidade
float getTemperature() {
  float h = dht.readHumidity();
  float t = dht.readTemperature(); // Temperatura em Celsius
  if (isnan(h) || isnan(t)) {
    Serial.println("Falha na leitura do sensor DHT!");
    return NAN;
  }
  return t;
}

void setup() {
  Serial.begin(115200);
  delay(1000); // Aguarda inicialização do serial

  // Configuração do Access Point
  Serial.println("Criando Access Point...");
  if (WiFi.softAP(ssid, password)) {
    Serial.println("AP criado com sucesso!");
    Serial.print("IP do ESP32: ");
    Serial.println(WiFi.softAPIP()); // Mostra o IP do ESP32 na rede
  } else {
    Serial.println("Falha ao criar o Access Point!");
  }

  // Configuração dos LEDs
  pinMode(LED_PIN_1, OUTPUT);
  pinMode(LED_PIN_2, OUTPUT);
  digitalWrite(LED_PIN_1, LOW); // LED controlado por /led_control começa apagado
  digitalWrite(LED_PIN_2, LOW); // LED controlado pela temperatura começa apagado

  // Inicializa o sensor DHT
  dht.begin();

  // Configuração do servidor web
  server.on("/led_control", HTTP_ANY, []() {
    String status = server.arg("status");
    if (status == "on") {
      digitalWrite(LED_PIN_1, HIGH);
      Serial.println("LED controlado via /led_control aceso");
      server.send(200, "text/plain", "LED aceso");
    } else if (status == "off") {
      digitalWrite(LED_PIN_1, LOW);
      Serial.println("LED controlado via /led_control apagado");
      server.send(200, "text/plain", "LED apagado");
    } else {
      Serial.println("Comando inválido recebido");
      server.send(400, "text/plain", "Comando inválido");
    }
  });

  // Endpoint para retornar a temperatura e umidade
  server.on("/get_temperature", HTTP_GET, []() {
    float temperature = getTemperature();
    
    if (isnan(temperature)) {
      server.send(500, "text/plain", "Falha na leitura do sensor DHT!");
      return;
    }

    String jsonResponse = "{";
    jsonResponse += "\"temperatura\": " + String(temperature) + ",";
    jsonResponse += "\"umidade\": " + String(dht.readHumidity());
    jsonResponse += "}";

    server.send(200, "application/json", jsonResponse);
  });

  // Inicia o servidor
  server.begin();
  Serial.println("Servidor HTTP iniciado");
}

void loop() {
  server.handleClient();  // Lida com as requisições HTTP

  // Leitura da temperatura e controle do LED no pino 19
  float temperature = getTemperature();
  if (temperature > 20.0) {
    digitalWrite(LED_PIN_2, HIGH); // Liga o LED no pino 19
    Serial.println("Temperatura acima de 20°C. LED do pino 19 aceso.");
  } else {
    digitalWrite(LED_PIN_2, LOW);  // Desliga o LED no pino 19
    Serial.println("Temperatura abaixo de 20°C. LED do pino 19 apagado.");
  }
}
