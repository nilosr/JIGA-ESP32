//Colocando o servidor no core 1
//#define CONFIG_ASYNC_TCP_RUNNING_CORE 1

#define JIGA_NUMBER "jiga14"

#include <Arduino.h>
#include <WiFiMulti.h>
#include <FS.h>
#include <SPIFFS.h>
#include <ESPAsyncWebServer.h>
#include <DNSServer.h>
#include <ESPmDNS.h>
#include <iostream>
#include <stdio.h>
#include <string>

#include "esp_wifi.h"
#include "esp_timer.h"
#include "./serverHandler/serverHandler.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_log.h"
#include "nvs_flash.h"
#include "esp_event.h"
#include "esp_netif.h"
#include "lwip/ip_addr.h"

//Realmente os que serao utilizados
#include "./i2c/i2capi.h"
#include "./alarme/alarme.h"
#include "./djtri/djtri.h"
#include "./djmono/djmono.h"
#include "./secc/secc.h"
#include "./comut/comut.h"
#include "./serverHandler/serverHandler.h"

//Funcoes de Task
void vTaskReport(void *pvParameters);
void vTaskResetConfig(void *pvParameters);
void vTaskRefreshIO(void *pvParameters);

long io[4];
long long bo;
int ReportTrig;
DNSServer dnsServer;

IPAddress local_IP(192, 168, 4, 121);
// Set your Gateway IP address
IPAddress gateway(192, 168, 2, 1);
IPAddress subnet(255, 255, 128, 0);


#ifdef acPoint
//IP fixo para localizar
//Rede WIFI
//Será utilizado uma rede propria do ESP para teste. Depois usaremos a rede local para comunicacao
const char *ssid = "WEG_JIGA";
// Set your Static IP address

#else
//Rede da plataforma
#define WiFi_timeout 10000  // 10sec Wifi connection timeout
WiFiMulti wifiMulti;

#endif
//Vetor com os objetos (TIPO GLOBAL)
std::list<Alarme> almlst;
std::list<Djtri> djtrilst;
std::list<Djmono> djmonolst;
std::list<Secc> secclst;
std::list<Comut> comutlst;

//TaskHandle para cada loop
TaskHandle_t vTaskReport_Handle = nullptr;
TaskHandle_t vTaskResetConfig_Handle = nullptr;
TaskHandle_t vTaskRefreshIO_Handle = nullptr;

void setup()
{
    Serial.begin(115200);
    //LED AZUL EM 1 QDO A PLACA ESTIVER LIGADA
    pinMode(2, OUTPUT);
    //BOTAO DO BOOT
    pinMode(0, INPUT);
    // Inicializa SPIFFS
    if (!SPIFFS.begin(true))
    {
        Serial.println("Erro ao montar SPIFFs");
        return;
    }
    File file;
#ifdef acPoint
    //Inicializa rede
    WiFi.softAP(ssid);
    WiFi.softAPConfig(local_ip, gateway, subnet);
    digitalWrite(2, HIGH);
#else
//     wifiMulti.addAP("WEG_CNS", "Weg@1234");
//     wifiMulti.addAP("WEG_CNS2", "Weg@1234");
//     wifiMulti.addAP("WEG_CNS3", "Weg@1234");
//    // WiFi.config(local_ip, gateway, subnet);
//     wifiMulti.run();

    /*Inserido linha em 26/11/2025*/
    // atribuir IP fixo a jiga
    //if (!WiFi.config(local_IP, gateway, subnet)) {
    //Serial.println("FALHA ao configurar IP Estático!");
    //}

    WiFi.hostname(JIGA_NUMBER);
    WiFi.setAutoReconnect(true);
    WiFi.begin("WEG_CNS", "Weg_CNS8@");
    Serial.print("Connecting");
    while (WiFi.status() != WL_CONNECTED) { // Wait for the connection to establish
        delay(500);
        Serial.print(".");
    }

#endif

    initializeConfig();
    initializeWebServer();
    // Start mDNS with the desired hostname
    if (!MDNS.begin(JIGA_NUMBER)) {
        Serial.println("Error starting mDNS responder!");
    } else {
        Serial.println("mDNS responder started");
        MDNS.addService("http", "tcp", 80); // Advertise HTTP service, if necessary
    }

    xTaskCreatePinnedToCore(
        vTaskRefreshIO,         // Function to implement the task
        "RefreshIO",            // Name of the task
        10000,                  // Stack size in words
        NULL,                   // Task input parameter
        1,                      // Priority of the task
        &vTaskRefreshIO_Handle, // Task handle.
        0);
    xTaskCreatePinnedToCore(
        vTaskResetConfig,         // Function to implement the task
        "ResetConfig",            // Name of the task 
        10000,                    // Stack size in words 
        NULL,                     // Task input parameter 
        5,                        // Priority of the task 
        &vTaskResetConfig_Handle, // Task handle. 
        1);
    xTaskCreatePinnedToCore(
        vTaskReport,         // Function to implement the task 
        "Report",            // Name of the task 
        10000,               // Stack size in words 
        NULL,                // Task input parameter 
        4,                   // Priority of the task 
        &vTaskReport_Handle, // Task handle. 
        1);
    bo = 0LL;    
};

//Atualiza todas as IOs e registra variação
void vTaskRefreshIO(void *pvParameters)
{
    const TickType_t xDelay = 2 / portTICK_PERIOD_MS;
    //Inicializa os barramentos I2C
    initializeI2C();
    while (1)
    {
        //xSemaphoreTake(iomutex, portMAX_DELAY);
        //xSemaphoreTake(i2cmutex, portMAX_DELAY);
        atualizaIO();
        setIO();
        //xSemaphoreGive(iomutex);
        //xSemaphoreGive(i2cmutex);
        vTaskDelay(xDelay);
    }
};

//Task para resetar os ajustes
void vTaskResetConfig(void *pvParameters)
{
    static int keypressCounter = 0;
    //Delay de 1s para pressionar o botao
    const TickType_t xDelay = 2500 / portTICK_PERIOD_MS;
    while (1)
    {
        //Leitura do botao BOOT pressionado
        //keypressCounter += !digitalRead(0);
        //Funcao para limpar os ajustes.
        if (!digitalRead(0))
        {
            SPIFFS.remove("/ajustes.json");
            Serial.printf("\nConfiguracao apagada. Reiniciando.");
            ESP.restart();
        }

        #ifndef acPoint

       if (WiFi.status() != WL_CONNECTED){
            //wifiMulti.run();
           // WiFi.begin("WEG_CNS", "Weg@1234");
            Serial.println("\nWifi desconectado.");
                digitalWrite(2, LOW);

            if (WiFi.status() != WL_CONNECTED){
                WiFi.begin("WEG_CNS", "Weg@1234");
                Serial.print("Connecting");
                while (WiFi.status() != WL_CONNECTED) { // Wait for the connection to establish
                delay(500);
                Serial.print(".");
                }
            }
        } else 
        {
            //IPAddress globalIPv6 = WiFi.globalIPv6();
            Serial.println("\nConectado a: ");
            Serial.println(WiFi.SSID());
            Serial.println("IPv4: ");
            Serial.println(WiFi.localIP());
            digitalWrite(2, HIGH);
        }
        #endif
        vTaskDelay(xDelay);
    }
};

//Task de controle do report
void vTaskReport(void *pvParameters)
{
    const TickType_t xDelay = 500 / portTICK_PERIOD_MS;
    while (1)
    {
        if (ReportTrig)
        {
            //xSemaphoreTake(iomutex, portMAX_DELAY);
            enviaIO();
            //xSemaphoreGive(iomutex);
        }
        vTaskDelay(xDelay);
    }
}

void loop()
{
   //  vTaskDelay(5000 / portTICK_PERIOD_MS);
    vTaskDelete(NULL);
}

