#include <WiFi.h>
#include <PubSubClient.h>

// --- Configurações dos Pinos (Batendo com a sua imagem!) ---
const int LDR_PIN = 34;    // Pino AO do seu sensor de luz
const int BUZZER_PIN = 14; // Pino do seu Buzzer
const int LED_PIN = 22;    // Pino do seu LED

// --- Configurações da Adafruit IO (MQTT) ---
const char* MQTT_SERVER = "io.adafruit.com";
const int MQTT_PORT = 1883;
const char* MQTT_USER = "Ma23lina"; 
const char* MQTT_KEY = "SUA_ADAFRUIT_KEY_AQUI";    
const char* MQTT_FEED = "Ma23lina/feeds/status-caixa";

// --- Configurações do Wi-Fi Simulado do Wokwi ---
const char* SSID = "Wokwi-GUEST";
const char* PASSWORD = "";

WiFiClient espClient;
PubSubClient client(espClient);

// Variáveis de controle do alarme
unsigned long anteriorMillis = 0;
const long intervaloAlarme = 5000; // Alarme dispara a cada 5 segundos para testar
bool alarmeAtivo = false;
int limiteLuzAberta = 1000; // Valor abaixo disso indica caixa aberta (luz entrou no Wokwi)

void setup() {
  Serial.begin(115200);
  
  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(LED_PIN, OUTPUT);
  pinMode(LDR_PIN, INPUT);

  // Inicializa o Wi-Fi
  conectarWiFi();
  client.setServer(MQTT_SERVER, MQTT_PORT);
}

void conectarWiFi() {
  Serial.print("Conectando ao Wi-Fi ");
  WiFi.begin(SSID, PASSWORD);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nWi-Fi Conectado!");
}

void conectarMQTT() {
  while (!client.connected()) {
    Serial.print("Conectando ao Broker MQTT Adafruit IO...");
    
    // Enviando o usuário e a chave para autenticar corretamente
    if (client.connect("ESP32_CaixaRemedios_FIAP_Molina", MQTT_USER, MQTT_KEY)) {
      Serial.println("Conectado com sucesso!");
    } else {
      Serial.print("Falha na conexão. Erro: ");
      Serial.print(client.state());
      Serial.println(" Tentando novamente em 2 segundos...");
      delay(2000);
    }
  }
}

void loop() {
  if (!client.connected()) {
    conectarMQTT();
  }
  client.loop();

  unsigned long atualMillis = millis();
  int valorLuz = analogRead(LDR_PIN);

  // Simula a hora do remédio chegando por tempo ativo
  if (atualMillis - anteriorMillis >= intervaloAlarme && !alarmeAtivo) {
    alarmeAtivo = true;
    Serial.println("--- HORA DO REMÉDIO! ---");
    client.publish(MQTT_FEED, "Alarme Ativo - Tomar Remedio!");
  }

  // Se o alarme estiver tocando, pisca o LED e toca o Buzzer
  if (alarmeAtivo) {
    digitalWrite(LED_PIN, HIGH);
    tone(BUZZER_PIN, 1000); // Toca o alarme na frequência 1000Hz
    delay(200);
    digitalWrite(LED_PIN, LOW);
    noTone(BUZZER_PIN);
    delay(200);

    // Verifica se a pessoa abriu a caixa (luz aumentou)
    if (valorLuz < limiteLuzAberta) {
      alarmeAtivo = false;
      anteriorMillis = atualMillis; // Reinicia o temporizador
      digitalWrite(LED_PIN, LOW);
      noTone(BUZZER_PIN);
      
      Serial.println("Caixa aberta detectada! Remedio consumido.");
      client.publish(MQTT_FEED, "Remedio Tomado! Caixa Aberta.");
    }
  }
} // Essa era a chave que faltava fechar!