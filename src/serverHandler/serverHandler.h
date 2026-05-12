#ifndef SERVER_HANDLER_H
#define SERVER_HANDLER_H

#include <vector>
#include <string>
#include <ESPAsyncWebServer.h>
#include <ArduinoJson.h>
#include <SPIFFS.h>
#include <./confighandler/configHandler.h>
#include <vector>
#include "AsyncJson.h"

extern long long bo;
extern long io[4];
extern int ReportTrig;

extern std::list<Alarme> almlst;
extern std::list<Djtri> djtrilst;
extern std::list<Djmono> djmonolst;
extern std::list<Secc> secclst;

AsyncWebServer server(80);
AsyncWebSocket ws("/ws");           // access at ws://[esp ip]/ws
AsyncEventSource events("/events"); // event source (Server-Sent events)

void enviaIO();
void onWsEvent(AsyncWebSocket *server, AsyncWebSocketClient *client, AwsEventType type, void *arg, uint8_t *data,
               size_t len);
void initializeWebServer();

class CaptiveRequestHandler : public AsyncWebHandler
{
public:
    CaptiveRequestHandler(){};
    virtual ~CaptiveRequestHandler(){};

    bool canHandle(AsyncWebServerRequest *request)
    {
        return true;
    };
    void handleRequest(AsyncWebServerRequest *request)
    {
        request->send(SPIFFS, "/index.html", "text/html");
    };
};

void onWsEvent(AsyncWebSocket *server, AsyncWebSocketClient *client, AwsEventType type, void *arg, uint8_t *data,
               size_t len)
{
    if (type == WS_EVT_CONNECT)
    {
        Serial.printf("\nws[%s][%u] conectado", server->url(), client->id());
        enviaIO();
    }
    else if (type == WS_EVT_DISCONNECT)
    {
        Serial.printf("\nws[%s][%u] desconectado", server->url(), client->id());
    }
    else if (type == WS_EVT_DATA)
    {
        AwsFrameInfo *info = (AwsFrameInfo *)arg;
        String msg = "";
        if (info->final && info->index == 0 && info->len == len)
        {
            //the whole message is in a single frame and we got all of it's data
            if (info->opcode == WS_TEXT)
            {
                for (size_t i = 0; i < info->len; i++)
                {
                    msg += (char)data[i];
                }
            }
            else
            {
                char buff[3];
                for (size_t i = 0; i < info->len; i++)
                {
                    sprintf(buff, "%02x ", (uint8_t)data[i]);
                    msg += buff;
                }
            }
            Serial.printf("%s\n", msg.c_str());
        }
        else
        {
            //message is comprised of multiple frames or the frame is split into multiple packets
            if (info->opcode == WS_TEXT)
            {
                for (size_t i = 0; i < len; i++)
                {
                    msg += (char)data[i];
                }
            }
            else
            {
                char buff[3];
                for (size_t i = 0; i < len; i++)
                {
                    sprintf(buff, "%02x ", (uint8_t)data[i]);
                    msg += buff;
                }
            }
            Serial.printf("%s\n", msg.c_str());
        }
    }
}

void enviaIO()

{
    char buffer[4097];
    DynamicJsonDocument jsonBuffer(4096);
    JsonObject ind = jsonBuffer.createNestedObject("ind");

    //salvar alarmes
    JsonArray ind_eqp = ind.createNestedArray("eqp");

    for (std::list<Alarme>::iterator itr = almlst.begin(); itr != almlst.end(); ++itr)
    {
        JsonObject ind_eqp_obj = ind_eqp.createNestedObject();

        ind_eqp_obj["id"] = itr->id;
        ind_eqp_obj["val"] = itr->estado;
    }
    //salvar djtri

    for (std::list<Djtri>::iterator itr = djtrilst.begin(); itr != djtrilst.end(); ++itr)
    {
        JsonObject ind_eqp_obj = ind_eqp.createNestedObject();

        ind_eqp_obj["id"] = itr->id;
        ind_eqp_obj["val"] = (int)itr->get_Estado();
    }

    //Salvar secc
    for (std::list<Secc>::iterator itr = secclst.begin(); itr != secclst.end(); ++itr)
    {
        JsonObject ind_eqp_obj = ind_eqp.createNestedObject();

        ind_eqp_obj["id"] = itr->id;
        ind_eqp_obj["val"] = (int)itr->get_Estado();
    }

    //Salvar djmono

    for (std::list<Djmono>::iterator itr = djmonolst.begin(); itr != djmonolst.end(); ++itr)
    {
        JsonObject ind_eqp_obj = ind_eqp.createNestedObject();

        ind_eqp_obj["id"] = itr->id;
        ind_eqp_obj["val"] = (int)itr->get_Estado();
        ind_eqp_obj["valA"] = (int)itr->FaseA.get_Estado();
        ind_eqp_obj["valB"] = (int)itr->FaseB.get_Estado();
        ind_eqp_obj["valC"] = (int)itr->FaseC.get_Estado();
    }

    for (std::list<Comut>::iterator itr = comutlst.begin(); itr != comutlst.end(); ++itr)
    {
        JsonObject ind_eqp_obj = ind_eqp.createNestedObject();

        ind_eqp_obj["id"] = itr->id;
        ind_eqp_obj["val"] = (int)itr->get_tap();
    }



    serializeJson(jsonBuffer, buffer);
    ws.textAll(buffer);
    jsonBuffer.clear();

    ind = jsonBuffer.createNestedObject("ind");
    JsonArray ind_bi = ind.createNestedArray("bi");
    //salvar na BI
    for (int i = 0; i < 16; i++)
    {
        JsonObject ind_bi_obj = ind_bi.createNestedObject();
        char id[4] = "";
        char val[4] = "";
        sprintf(id, "%d", (i + 1));
        sprintf(val, "%ld", ((io[0] >> i) & 0x01));
        ind_bi_obj["id"] = id;
        ind_bi_obj["val"] = val;
    }
    serializeJson(jsonBuffer, buffer);
    ws.textAll(buffer);
    jsonBuffer.clear();

    ind = jsonBuffer.createNestedObject("ind");
    JsonArray ind_bo = ind.createNestedArray("bo");
    //salvar bo
    //   for (int j = 1; j < 4; j++)
    //  //   {for (int i = 0; i < 16; i++)
    //          {
    //             JsonObject ind_bo_obj = ind_bo.createNestedObject();
    //             char id[4] = "";
    //             char val[4] = "";
    //             sprintf(id, "%d", ((i + 1) + (j - 1) * 16));
    //             sprintf(val, "%d", ((io[j] >> i) & 0x01));
    //             //Serial.printf("\nID %s VAL %s ", id, val);
    //             ind_bo_obj["id"] = id;
    //             ind_bo_obj["val"] = val;
    //         }
    for (int i = 0; i < 48; i++)
    {
        JsonObject ind_bo_obj = ind_bo.createNestedObject();
        char id[4] = "";
        char val[4] = "";
        sprintf(id, "%d", (i + 1));
        sprintf(val, "%lld", ((bo >> i) & 0x01));
        //Serial.printf("\nID %s VAL %s ", id, val);
        ind_bo_obj["id"] = id;
        ind_bo_obj["val"] = val;
    }
    // }
    serializeJson(jsonBuffer, buffer);
    ws.textAll(buffer);
    jsonBuffer.clear();
    ReportTrig = 0;
}

void initializeWebServer()
{

    //Inicializa o servidor Websocket
    ws.onEvent(onWsEvent);
    server.addHandler(&ws);

    //Inicializa o servidor de eventos
    server.addHandler(&events);

    AsyncCallbackJsonWebHandler *almhandler = new AsyncCallbackJsonWebHandler("/setalm", [](AsyncWebServerRequest *request,
                                                                                            JsonVariant &json)
                                                                              {
                                                                                  int id = json["id"];
                                                                                  int val = json["val"];
                                                                                  Serial.printf("\nSolicitado atuar alarme de %d em %d", id, val);

                                                                                  std::list<Alarme>::iterator itr;

                                                                                  for (itr = almlst.begin(); itr != almlst.end(); itr++)
                                                                                  {
                                                                                      if ((itr->id == id) & (val == 2))
                                                                                          itr->ativar();
                                                                                      if ((itr->id == id) & (val == 1))
                                                                                          itr->desativar();
                                                                                  }
                                                                                  request->send(200);

                                                                                  ReportTrig = 1;
                                                                              });
    server.addHandler(almhandler);

    AsyncCallbackJsonWebHandler *djtrihandler = new AsyncCallbackJsonWebHandler("/setdjtri", [](AsyncWebServerRequest *request,
                                                                                                JsonVariant &json)
                                                                                {
                                                                                    int id = json["id"];
                                                                                    int val = json["val"];
                                                                                    Serial.printf("\nSolicitado atuar djtri de %d em %d", id, val);

                                                                                    std::list<Djtri>::iterator itr;

                                                                                    for (itr = djtrilst.begin(); itr != djtrilst.end(); ++itr)
                                                                                    {
                                                                                        if ((itr->id == id) & (val == 1))
                                                                                            itr->abrir();
                                                                                        if ((itr->id == id) & (val == 2))
                                                                                            itr->fechar();
                                                                                    }
                                                                                    request->send(200);

                                                                                    ReportTrig = 1;
                                                                                });
    server.addHandler(djtrihandler);

    AsyncCallbackJsonWebHandler *secchandler = new AsyncCallbackJsonWebHandler("/setsecc", [](AsyncWebServerRequest *request,
                                                                                              JsonVariant &json)
                                                                               {
                                                                                   int id = json["id"];
                                                                                   int val = json["val"];
                                                                                   Serial.printf("\nSolicitado atuar secc de %d em %d", id, val);

                                                                                   for (std::list<Secc>::iterator itr = secclst.begin(); itr != secclst.end(); ++itr)
                                                                                   {
                                                                                       if ((itr->id == id) & (val == 1))
                                                                                           itr->abrir();
                                                                                       if ((itr->id == id) & (val == 2))
                                                                                           itr->fechar();
                                                                                   }
                                                                                   request->send(200);

                                                                                   ReportTrig = 1;
                                                                               });
    server.addHandler(secchandler);

    AsyncCallbackJsonWebHandler *djmonohandler = new AsyncCallbackJsonWebHandler("/setdjmono", [](AsyncWebServerRequest *request,
                                                                                                  JsonVariant &json)
                                                                                 {
                                                                                     int id = json["id"];
                                                                                     int val = json["val"];
                                                                                     Serial.printf("\nSolicitado atuar DJ monopolar %d em %d", id, val);

                                                                                     std::list<Djmono>::iterator itrmono;

                                                                                     for (itrmono = djmonolst.begin(); itrmono != djmonolst.end(); ++itrmono)
                                                                                     {
                                                                                       //  if ((itrmono->id == id) & (val == 1))
                                                                                       //      itrmono->abrir();
                                                                                      //   if ((itrmono->id == id) & (val == 2))
                                                                                      //       itrmono->fechar();
                                                                                      itrmono->setEstado(static_cast<DJEstado>(val));
                                                                                     }
                                                                                     request->send(200);

                                                                                     ReportTrig = 1;
                                                                                 });
    server.addHandler(djmonohandler);


    AsyncCallbackJsonWebHandler *comuthandler = new AsyncCallbackJsonWebHandler("/setcomut", [](AsyncWebServerRequest *request,
                                                                                                  JsonVariant &json)
                                                                                 {
                                                                                     int id = json["id"];
                                                                                     int val = json["val"];
                                                                                     Serial.printf("\nSolicitado atuar comutador de %d em %d", id, val);

                                                                                     std::list<Comut>::iterator itrcomut;

                                                                                     for (itrcomut = comutlst.begin(); itrcomut != comutlst.end(); ++itrcomut)
                                                                                     {
                                                                                         if ((itrcomut->id == id) & (val == 1))
                                                                                             itrcomut->subir();
                                                                                         if ((itrcomut->id == id) & (val == 2))
                                                                                             itrcomut->descer();
                                                                                     }
                                                                                     request->send(200);

                                                                                     ReportTrig = 1;
                                                                                 });
    server.addHandler(comuthandler);



    //server.addHandler(new CaptiveRequestHandler()).setFilter(ON_AP_FILTER);

    server.on(
        "/setconfig", HTTP_POST, [](AsyncWebServerRequest *request) {}, NULL,
        [](AsyncWebServerRequest *request, uint8_t *data, size_t len, size_t index, size_t total)
        {
            File file;

            //Começo da mensagem
            if (!index)
            {
                if (SPIFFS.exists("/ajustes.json"))
                    SPIFFS.remove("/ajustes.json");
                file = SPIFFS.open("/ajustes.json", FILE_WRITE);
                file.write(data, len);
                file.close();
            }
            else
            {
                file = SPIFFS.open("/ajustes.json", FILE_APPEND);
                file.write(data, len);
                file.close();
            }

            if (len + index == total)
            {
                Serial.println("\nConfiguracao vinda via POST salva com sucesso. Reiniciando");                
                ESP.restart();
            }
        });

    server.serveStatic("/getconfig", SPIFFS, "/ajustes.json");
    server.serveStatic("/static/js/main.chunk.js", SPIFFS, "/static/js/main.chunk.js");
    server.serveStatic("/static/js/2.chunk.js", SPIFFS, "/static/js/2.chunk.js");
    server.serveStatic("/static/css/main.chunk.css", SPIFFS, "/static/css/main.chunk.css");
    server.serveStatic("/", SPIFFS, "/").setDefaultFile("index.html");
    server.begin();
}

#endif
