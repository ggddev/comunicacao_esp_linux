#include <Arduino.h>
#include <WiFi.h>
#include <PubSubClient.h>
#include <ArduinoJson.h>
#include <HTTPClient.h>
#include <Botao.h>

void botaoEnviarMensagem();

Botao btnEnviar(0);

const char* SSID = "SENAI EDUCACIONAL";
const char* SENHA = "info@134";

const char* ipv4_server = "54.166.216.233";

const int PORTA = 1883;
const char* TOPICO = "senai134/comunicacao-linux-esp";

WiFiClient wifiClient;
PubSubClient mqtt(wifiClient);

void setup() {
    Serial.begin(115200);
    Serial.println();
    btnEnviar.iniciar();
    WiFi.begin(SSID, SENHA);
    while(WiFi.status() != WL_CONNECTED){
        Serial.print(".");
        delay(500);
    }
    delay(1000);

    Serial.printf("\n\rConectado com sucesso a rede %s \n\r", SSID);
    Serial.printf("\n\rConectando ao servidor Broker %s \n\r", ipv4_server);

    mqtt.setServer(ipv4_server, PORTA);
    
    String id = "esp32G-" + String((uint32_t)ESP.getEfuseMac(), HEX);

    bool ipv4Conectado = false;
    ipv4Conectado = mqtt.connect(id.c_str());

    if(ipv4Conectado){
        Serial.printf("\n\rIPv4 %s conectado com sucesso!\n\r", ipv4_server);
    } else{
        Serial.printf("Falha ao conectar ao IPv4 %s \n\r", ipv4_server);
        Serial.print("Falha: ");
        Serial.println(mqtt.state());
    }
}

void loop() {
    btnEnviar.atualizar();
    mqtt.loop();

    if(btnEnviar.pressionou()){
        botaoEnviarMensagem();
    }
}

void botaoEnviarMensagem(){
    static unsigned long ultimoEnvio = 0;
    const unsigned long tempoEntreEnvios = 5000;
    
    if(millis() - ultimoEnvio > tempoEntreEnvios){
        ultimoEnvio = millis();

        JsonDocument doc;
        String mensagem = "Mensagem enviada com sucesso!";
        doc["mensagem"] = mensagem;

        serializeJson(doc, mensagem);

        mqtt.publish(TOPICO, mensagem.c_str());
        Serial.printf("Mensagem a ser enviada no tópico %s: \n\r%s\n\r", TOPICO, mensagem.c_str());

    }
}