#include <Arduino.h>
#include <LittleFS.h>
#include <WiFi.h>
#include <AsyncTCP.h>
#include <ESPAsyncWebServer.h>
#include <AsyncFsWebServer.h> 
#include "html_page.h"

// --- CONFIGURACIÓN DE PINES ---
#define PIN_PWR   10  
#define PIN_PLED  3   
#define RESET_BT  9   

AsyncFsWebServer server(LittleFS, 80);
AsyncEventSource events("/events");

unsigned long tiempoEncendido = 0;
#define MAX_LOG 15
String logEventos[MAX_LOG];
int logIndex = 0;

void agregarLog(String mensaje) {
  Serial.println("[LOG WEB]: " + mensaje); // Duplicamos el log web al Serial
  unsigned long t = millis() / 1000;
  String entrada = "[" + String(t/3600) + "h " + String((t%3600)/60) + "m] " + mensaje;
  logEventos[logIndex % MAX_LOG] = entrada;
  logIndex++;
  events.send(mensaje.c_str(), "log", millis());
}

void presionarPower(int duracion) {
  Serial.printf("[HARDWARE]: Activando Opto 1 (PIN %d) por %dms... ", PIN_PWR, duracion);
  digitalWrite(PIN_PWR, HIGH);
  delay(duracion);
  digitalWrite(PIN_PWR, LOW);
  Serial.println("Listo.");
}

void setup() {
  Serial.begin(115200);
  delay(1000); // Pausa para abrir el monitor serie
  
  Serial.println("\n\n===================================");
  Serial.println("   PC REMOTE CONTROL - ESP32-C3    ");
  Serial.println("===================================");

  pinMode(PIN_PWR, OUTPUT);
  digitalWrite(PIN_PWR, LOW);
  pinMode(PIN_PLED, INPUT); 
  pinMode(RESET_BT, INPUT_PULLUP);

  Serial.print("[SISTEMA]: Iniciando LittleFS... ");
  if (!LittleFS.begin(true)) {
    Serial.println("ERROR FATAL.");
    return;
  }
  Serial.println("OK.");

  Serial.println("[WIFI]: Iniciando Portal de Configuración/Conexión...");
  server.setAP("PC-Remote-C3", "12345678");
  server.startWiFi(5000, nullptr);

  // Mostrar IP obtenida
  if (WiFi.status() == WL_CONNECTED) {
    Serial.print("[WIFI]: Conectado con éxito. IP: ");
    Serial.println(WiFi.localIP());
  } else {
    Serial.println("[WIFI]: Modo Punto de Acceso activo (192.168.4.1)");
  }

  server.on("/", HTTP_GET, [](AsyncWebServerRequest *req) {
    Serial.println("[WEB]: Cliente solicitó la página principal.");
    req->send(200, "text/html", index_html);
  });

  server.on("/power", HTTP_GET, [](AsyncWebServerRequest *req) {
    Serial.println("[WEB]: Comando recibido -> POWER");
    presionarPower(600); 
    agregarLog("Pulso Power enviado");
    req->send(200, "text/plain", "OK");
  });

  server.on("/reset", HTTP_GET, [](AsyncWebServerRequest *req) {
    Serial.println("[WEB]: Comando recibido -> RESET FORZADO");
    presionarPower(5000); 
    agregarLog("Reset forzado enviado");
    req->send(200, "text/plain", "OK");
  });

  server.addHandler(&events);
  server.init();
  
  Serial.println("[SISTEMA]: Servidor HTTP y Eventos activos.");
  Serial.println("-----------------------------------\n");
}

void loop() {
  static unsigned long ultimoEnvio = 0;
  static bool estadoConfirmado = false;      
  static unsigned long tiempoUltimoCambio = 0; 
  const unsigned long debounceDelay = 200;    

  bool lecturaInstantanea = (digitalRead(PIN_PLED) == LOW);

  if (lecturaInstantanea != estadoConfirmado) {
    if (tiempoUltimoCambio == 0) {
      tiempoUltimoCambio = millis(); 
    }

    if ((millis() - tiempoUltimoCambio) > debounceDelay) {
      estadoConfirmado = lecturaInstantanea;
      tiempoUltimoCambio = 0; 

      if (estadoConfirmado) {
        tiempoEncendido = millis();
        Serial.println("[SENSOR]: PC Detectada ENCENDIDA.");
        agregarLog("Estado: PC ENCENDIDA");
      } else {
        Serial.println("[SENSOR]: PC Detectada APAGADA.");
        agregarLog("Estado: PC APAGADA");
      }
    }
  } else {
    tiempoUltimoCambio = 0;
  }

  // Actualización periódica silenciosa (cada 2s)
  if (millis() - ultimoEnvio > 2000) {
    ultimoEnvio = millis();
    unsigned long diff = (estadoConfirmado) ? (millis() - tiempoEncendido) : 0;
    
    String uptime = "---";
    if (estadoConfirmado) {
      unsigned long totalSeg = diff / 1000;
      int h = totalSeg / 3600;
      int m = (totalSeg % 3600) / 60;
      int s = totalSeg % 60;
      uptime = String(h) + "h " + String(m) + "m " + String(s) + "s";
    }

    String json = "{\"encendida\":" + String(estadoConfirmado ? "true" : "false") +
                  ",\"uptime\":\"" + uptime + "\"}";
    events.send(json.c_str(), "estado", millis());
  }

  // Lógica del botón físico de reset
  if (digitalRead(RESET_BT) == LOW) {
    unsigned long btStart = millis();
    Serial.println("[SISTEMA]: Botón BOOT presionado. Esperando 3s para Reset...");
    while(digitalRead(RESET_BT) == LOW) {
      if (millis() - btStart > 3000) {
        Serial.println("[SISTEMA]: !!! BORRANDO CONFIGURACIÓN Y REINICIANDO !!!");
        LittleFS.remove("/setup/config.json");
        WiFi.disconnect(true, true);
        delay(1000);
        ESP.restart();
      }
      delay(10);
    }
    Serial.println("[SISTEMA]: Presión breve cancelada.");
  }
}