// #include <WiFi.h>
// #include <WebServer.h>

// // Configuração Wi-Fi
// const char* ssid = "WIFI_EDUC_CFP501";
// const char* password = "SENAICAMPINAS501";

// // const char* ssid = "Israel";
// // const char* password = "12345678";

// // Configuração do pino do LED
// const int pinoLed = 15;  // Pino D15

// // Criando um servidor HTTP na porta 80
// WebServer server(80);

// void setup() {
//   Serial.begin(115200);
  
//   // Conectar-se ao Wi-Fi
//   WiFi.begin(ssid, password);
//   while (WiFi.status() != WL_CONNECTED) {
//     delay(1000);
//     Serial.print(".");
//   }
//   Serial.println("Conectado ao Wi-Fi!");
//   Serial.print("Endereço IP: ");
//   Serial.println(WiFi.localIP());

//   // Configura o pino do LED
//   pinMode(pinoLed, OUTPUT);
//   digitalWrite(pinoLed, LOW);  // Garante que o LED comece apagado

//   // Configura o endpoint do servidor para controlar o LED
// server.on("/led_control", HTTP_POST, []() {
//   String status = server.arg("status");
//   if (status == "on") {
//     digitalWrite(pinoLed, HIGH);
//     server.send(200, "text/plain", "LED aceso");
//   } else if (status == "off") {
//     digitalWrite(pinoLed, LOW);
//     server.send(200, "text/plain", "LED apagado");
//   } else {
//     server.send(400, "text/plain", "Comando inválido");
//   }
// });



//   // Inicia o servidor
//   server.begin();
// }

// void loop() {
//   server.handleClient();  // Espera por requisições HTTP
// }

#include <WiFi.h>
#include <WebServer.h>

const char* ssid = "ESP32_AP";
const char* password = "12345678";

WebServer server(80);
const int pinoLed = 15;

void setup() {
  Serial.begin(115200);
  delay(1000); // Aguarda inicialização do serial
  Serial.println("Inicializando...");

  // Modo AP
  Serial.println("Criando Access Point...");
  if (WiFi.softAP(ssid, password)) {
    Serial.println("AP criado com sucesso!");
    Serial.print("IP do ESP32: ");
    Serial.println(WiFi.softAPIP()); // Deve mostrar 192.168.4.1
  } else {
    Serial.println("Falha ao criar o Access Point!");
  }

  pinMode(pinoLed, OUTPUT);
  digitalWrite(pinoLed, LOW); // LED começa apagado

  server.on("/led_control", HTTP_ANY, []() {
    String status = server.arg("status");
    if (status == "on") {
      digitalWrite(pinoLed, HIGH);
      Serial.println("LED aceso");
      server.send(200, "text/plain", "LED aceso");
    } else if (status == "off") {
      digitalWrite(pinoLed, LOW);
      Serial.println("LED apagado");
      server.send(200, "text/plain", "LED apagado");
    } else {
      Serial.println("Comando inválido recebido");
      server.send(400, "text/plain", "Comando inválido");
    }
  });

  server.begin();
  Serial.println("Servidor HTTP iniciado");
}

void loop() {
  server.handleClient();
}


// #include <WiFi.h>
// #include <WebServer.h>

// // ===== Configuração Wi-Fi (Cliente) =====
// const char* ssid     = "Israel";      // Coloque sua rede Wi-Fi
// const char* password = "12345678";    // Senha da rede Wi-Fi

// // ===== Configuração Access Point (fallback) =====
// const char* ap_ssid     = "ESP32_AP";
// const char* ap_password = "12345678";

// // ===== LED =====
// const int pinoLed = 15;

// // ===== Servidor =====
// WebServer server(80);

// void handleLedControl() {
//   String status = server.arg("status");
//   if (status == "on") {
//     digitalWrite(pinoLed, HIGH);
//     server.send(200, "text/plain", "LED aceso");
//   } else if (status == "off") {
//     digitalWrite(pinoLed, LOW);
//     server.send(200, "text/plain", "LED apagado");
//   } else {
//     server.send(400, "text/plain", "Comando inválido");
//   }
// }

// void setup() {
//   Serial.begin(115200);
//   pinMode(pinoLed, OUTPUT);
//   digitalWrite(pinoLed, LOW);

//   // ===== Tenta conectar no Wi-Fi Cliente =====
//   WiFi.begin(ssid, password);
//   Serial.print("Conectando ao Wi-Fi ");
//   Serial.println(ssid);

//   unsigned long startAttempt = millis();
//   while (WiFi.status() != WL_CONNECTED && millis() - startAttempt < 10000) {
//     delay(500);
//     Serial.print(".");
//   }

//   if (WiFi.status() == WL_CONNECTED) {
//     Serial.println("\n✅ Conectado ao Wi-Fi!");
//     Serial.print("Endereço IP: ");
//     Serial.println(WiFi.localIP());
//   } else {
//     Serial.println("\n⚠️ Não conectou ao Wi-Fi. Criando Access Point...");
//     WiFi.softAP(ap_ssid, ap_password);
//     Serial.print("Rede criada: ");
//     Serial.println(ap_ssid);
//     Serial.print("IP do ESP32 (AP): ");
//     Serial.println(WiFi.softAPIP());
//   }

//   // ===== Endpoints =====
//   server.on("/", HTTP_GET, []() {
//     server.send(200, "text/plain", "ESP32 Online! Use /led_control?status=on ou off");
//   });

//   server.on("/led_control", HTTP_ANY, handleLedControl);

//   server.begin();
//   Serial.println("Servidor HTTP iniciado.");
// }

// void loop() {
//   server.handleClient();
// }


// const int pinoLed = 15; // Define o pino do LED

// void setup() {
//   pinMode(pinoLed, OUTPUT); // Configura o pino como saída
// }

// void loop() {
//   digitalWrite(pinoLed, HIGH); // Liga o LED
//   delay(1000); // Espera 1 segundo
//   digitalWrite(pinoLed, LOW); // Desliga o LED
//   delay(1000); // Espera 1 segundo
// }

