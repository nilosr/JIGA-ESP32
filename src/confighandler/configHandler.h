#ifndef CONFIG_HEADER_H
#define CONFIG_HEADER_H
#include <Arduino.h>
#include <SPIFFS.h>

#include <ArduinoJson.h>
#include <vector>
#include <string>
#include <list>

#include "alarme/alarme.h"
#include "djtri/djtri.h"
#include "djmono/djmono.h"
#include "secc/secc.h"
#include "comut/comut.h"

#define MEMORIA_PADRAO 10000

//Vetor com os alarmes
extern std::list<Alarme> almlst;
extern std::list<Djtri> djtrilst;
extern std::list<Djmono> djmonolst;
extern std::list<Secc> secclst;
extern std::list<Comut> comutlst;

void LoadConfig(std::list<Alarme> *alm_lista,
                std::list<Djtri> *djtri_lista,
                std::list<Secc> *secc_lista,
                std::list<Djmono> *djmono_lista,
                std::list<Comut> *comutlst);

void initializeConfig()
{

    //Inicializa os ajustes
    LoadConfig(&almlst, &djtrilst, &secclst, &djmonolst, &comutlst);

    //Cria um task para cada equipamento
    for (auto itr = djtrilst.begin(); itr != djtrilst.end(); ++itr)
    {
        Serial.printf("\n Criando task para DJ tri: %x", itr->id);
        xTaskCreate(
            Djtri::analisa, /* Function to implement the task */
            "Djtri",        /* Name of the task */
            8000,           /* Stack size in words */
            (void *)&*itr,  /* Task input parameter */
            0,              /* Priority of the task */
            nullptr         /* Task handle. */
        );
    }
    //Cria um task para o disjuntor monopolar
    for (auto itr = djmonolst.begin(); itr != djmonolst.end(); ++itr)
    {
        Serial.printf("\n Criando task para Dj mono: %x", itr->id);
        //Para o disjuntor principal
        xTaskCreate(
            Djmono::analisa, /* Function to implement the task */
            "DjMon",         /* Name of the task */
            8000,            /* Stack size in words */
            (void *)&*itr,   /* Task input parameter */
            0,               /* Priority of the task */
            nullptr          /* Task handle. */
        );
        //Fase A
        xTaskCreate(
            Djmono::analisa,     /* Function to implement the task */
            "DjMonA",            /* Name of the task */
            8000,                /* Stack size in words */
            (void *)&itr->FaseA, /* Task input parameter */
            0,                   /* Priority of the task */
            nullptr              /* Task handle. */
        );
        //Fase B
        xTaskCreate(
            Djmono::analisa,     /* Function to implement the task */
            "DjMonB",            /* Name of the task */
            8000,                /* Stack size in words */
            (void *)&itr->FaseB, /* Task input parameter */
            0,                   /* Priority of the task */
            nullptr              /* Task handle. */
        );
        //FaseC
        xTaskCreate(
            Djmono::analisa,     /* Function to implement the task */
            "DjMonC",            /* Name of the task */
            8000,                /* Stack size in words */
            (void *)&itr->FaseC, /* Task input parameter */
            0,                   /* Priority of the task */
            nullptr             /* Task handle. */
        );                       /* Core where the task should run */
    }
    //Cria um task para seccionadora
    for (auto itr = secclst.begin(); itr != secclst.end(); ++itr)
    {
        Serial.printf("\n Criando task para Secc: %x", itr->id);
        xTaskCreate(
            Secc::analisa, /* Function to implement the task */
            "Secc",        /* Name of the task */
            8000,          /* Stack size in words */
            (void *)&*itr, /* Task input parameter */
            2,             /* Priority of the task */
            nullptr        /* Task handle. */
        );
    }

    for (auto itr = comutlst.begin(); itr != comutlst.end(); ++itr)
    {
        Serial.printf("\n Criando task para Comut: %x", itr->id);
        xTaskCreate(
            Comut::analisa, /* Function to implement the task */
            "Comut",        /* Name of the task */
            8000,          /* Stack size in words */
            (void *)&*itr, /* Task input parameter */
            2,             /* Priority of the task */
            nullptr        /* Task handle. */
        );
    }


}

//Essa funcao ficou muito grande. Passivel de melhoria.
void LoadConfig(std::list<Alarme> *alm_lista,
                std::list<Djtri> *djtri_lista,
                std::list<Secc> *secc_lista,
                std::list<Djmono> *djmono_lista,
                std::list<Comut> *comut_lista)
{

    File file = SPIFFS.open("/ajustes.json", FILE_READ);

    DynamicJsonDocument doc(50000);
    DeserializationError error = deserializeJson(doc, file);

    if (error)
    {
        Serial.print(F("Falha na analise do JSON: "));
        Serial.println(error.f_str());
        file.close();
        return;
    }
    JsonArray eqp = doc["cfg"]["eqp"];
    for (JsonObject elem : eqp)
    {
        const char *idTipo = elem["idTipo"];
        int id = elem["id"];

        if (!strcmp(idTipo, "alm"))
        {
            Serial.printf("\nCarregando alarme %d", id);
            Alarme alm(id);
            JsonArray arrbo = elem["bo"];
            for (int bo : arrbo)
            {
                Serial.printf("\nAlm BO carregada: %llX %X", alm.bo_alm, bo);
                alm.bo_alm = alm.bo_alm | (0x01LL << (bo - 1));
            }
            alm_lista->push_back(alm);
        }

        if (!strcmp(idTipo, "djtri"))
        {

            long buff_biAbt = 0;
            long buff_biFch = 0;
            long long buff_bo_abt = 0;
            long long buff_bo_fch = 0;
            for (int bi : elem["biAbt"].as<JsonArray>())
            {
                buff_biAbt = buff_biAbt | (0x01LL << (bi - 1));
            }
            for (int bi : elem["biFch"].as<JsonArray>())
            {
                buff_biFch = buff_biFch | (0x01LL << (bi - 1));
            }
            for (int bo : elem["boAbt"].as<JsonArray>())
            {
                buff_bo_abt = buff_bo_abt | (0x01LL << (bo - 1));
            }
            for (int bo : elem["boFch"].as<JsonArray>())
            {
                buff_bo_fch = buff_bo_fch | (0x01LL << (bo - 1));
            }
            int _tmpAbt = elem["tmpAbt"].as<int>();
            int _tmpFch = elem["tmpFch"].as<int>();
            Serial.printf("\nTempos salvos: %d %d", _tmpAbt, _tmpFch);
            Djtri dj(id, buff_bo_abt, buff_bo_fch, buff_biAbt, buff_biFch, _tmpAbt, _tmpFch);
            djtri_lista->push_back(dj);
        }

        if (!strcmp(idTipo, "secc"))
        {

            long buff_biAbt = 0;
            long buff_biFch = 0;
            long long buff_bo_abt = 0;
            long long buff_bo_fch = 0;
            for (int bi : elem["biAbt"].as<JsonArray>())
            {
                buff_biAbt = buff_biAbt | (0x01LL << (bi - 1));
            }
            for (int bi : elem["biFch"].as<JsonArray>())
            {
                buff_biFch = buff_biFch | (0x01LL << (bi - 1));
            }
            for (int bo : elem["boAbt"].as<JsonArray>())
            {
                buff_bo_abt = buff_bo_abt | (0x01LL << (bo - 1));
            }
            for (int bo : elem["boFch"].as<JsonArray>())
            {
                buff_bo_fch = buff_bo_fch | (0x01LL << (bo - 1));
            }

            int _tmpMan = elem["tmpMan"].as<int>();
            int _tmpImob = elem["tmpImob"].as<int>();
            Serial.printf("\nTempos salvos: %d %d", _tmpMan, _tmpImob);
            Secc secc(id, buff_bo_abt, buff_bo_fch, buff_biAbt, buff_biFch, _tmpMan, _tmpImob);
            secc_lista->push_back(secc);
        }
        if (!strcmp(idTipo, "djmono"))
        {

            long buff_biAbt = 0;
            long buff_biAbtA = 0;
            long buff_biAbtB = 0;
            long buff_biAbtC = 0;
            long buff_biFch = 0;
            long buff_biFchA = 0;
            long buff_biFchB = 0;
            long buff_biFchC = 0;
            long long buff_bo_abt = 0;
            long long buff_bo_abtA = 0;
            long long buff_bo_abtB = 0;
            long long buff_bo_abtC = 0;
            long long buff_bo_fch = 0;
            long long buff_bo_fchA = 0;
            long long buff_bo_fchB = 0;
            long long buff_bo_fchC = 0;

            for (int bi : elem["biAbt"].as<JsonArray>())
            {
                buff_biAbt = buff_biAbt | (0x01LL << (bi - 1));
            }
            for (int bi : elem["biAbtA"].as<JsonArray>())
            {
                buff_biAbtA = buff_biAbtA | (0x01LL << (bi - 1));
            }
            for (int bi : elem["biAbtB"].as<JsonArray>())
            {
                buff_biAbtB = buff_biAbtB | (0x01LL << (bi - 1));
            }
            for (int bi : elem["biAbtC"].as<JsonArray>())
            {
                buff_biAbtC = buff_biAbtC | (0x01LL << (bi - 1));
            }
            for (int bi : elem["biFch"].as<JsonArray>())
            {
                buff_biFch = buff_biFch | (0x01LL << (bi - 1));
            }
            for (int bi : elem["biFchA"].as<JsonArray>())
            {
                buff_biFchA = buff_biFchA | (0x01LL << (bi - 1));
            }
            for (int bi : elem["biFchB"].as<JsonArray>())
            {
                buff_biFchB = buff_biFchB | (0x01LL << (bi - 1));
            }
            for (int bi : elem["biFchC"].as<JsonArray>())
            {
                buff_biFchC = buff_biFchC | (0x01LL << (bi - 1));
            }
            for (int bo : elem["boAbt"].as<JsonArray>())
            {
                buff_bo_abt = buff_bo_abt | (0x01LL << (bo - 1));
            }
            for (int bo : elem["boAbtA"].as<JsonArray>())
            {
                buff_bo_abtA = buff_bo_abtA | (0x01LL << (bo - 1));
            }
            for (int bo : elem["boAbtB"].as<JsonArray>())
            {
                buff_bo_abtB = buff_bo_abtB | (0x01LL << (bo - 1));
            }
            for (int bo : elem["boAbtC"].as<JsonArray>())
            {
                buff_bo_abtC = buff_bo_abtC | (0x01LL << (bo - 1));
            }
            for (int bo : elem["boFch"].as<JsonArray>())
            {
                buff_bo_fch = buff_bo_fch | (0x01LL << (bo - 1));
            }
            for (int bo : elem["boFchA"].as<JsonArray>())
            {
                buff_bo_fchA = buff_bo_fchA | (0x01LL << (bo - 1));
            }
            for (int bo : elem["boFchB"].as<JsonArray>())
            {
                buff_bo_fchB = buff_bo_fchB | (0x01LL << (bo - 1));
            }
            for (int bo : elem["boFchC"].as<JsonArray>())
            {
                buff_bo_fchC = buff_bo_fchC | (0x01LL << (bo - 1));
            }

            int tmpAbt = elem["tmpAbt"].as<int>();
            int tmpFch = elem["tmpFch"].as<int>();

            Djmono dj(id, buff_bo_abt, buff_bo_fch, buff_biAbt, buff_biFch,
                      buff_bo_abtA, buff_bo_fchA, buff_biAbtA, buff_biFchA,
                      buff_bo_abtB, buff_bo_fchB, buff_biAbtB, buff_biFchB,
                      buff_bo_abtC, buff_bo_fchC, buff_biAbtC, buff_biFchC,
                      tmpAbt, tmpFch);
            djmono_lista->push_back(dj);
        }
            if (!strcmp(idTipo, "comut"))
        {

            long buff_biUp = 0;
            long buff_biDown = 0;
            long long buff_bo1 = 0;
            long long buff_bo2 = 0;
            long long buff_bo4 = 0;
            long long buff_bo8 = 0;
            long long buff_bo10 = 0;
            long long buff_bo20 = 0;
            long long buff_boComut = 0;
            for (int bi : elem["biUp"].as<JsonArray>())
            {
                buff_biUp = buff_biUp | (0x01LL << (bi - 1));
            }
            for (int bi : elem["biDown"].as<JsonArray>())
            {
                buff_biDown = buff_biDown | (0x01LL << (bi - 1));
            }
            for (int bo : elem["bo1"].as<JsonArray>())
            {
                buff_bo1 = buff_bo1 | (0x01LL << (bo - 1));
            }
            for (int bo : elem["bo2"].as<JsonArray>())
            {
                buff_bo2 = buff_bo2 | (0x01LL << (bo - 1));
            }
            for (int bo : elem["bo4"].as<JsonArray>())
            {
                buff_bo4 = buff_bo4 | (0x01LL << (bo - 1));
            }
            for (int bo : elem["bo8"].as<JsonArray>())
            {
                buff_bo8 = buff_bo8 | (0x01LL << (bo - 1));
            }
            for (int bo : elem["bo10"].as<JsonArray>())
            {
                buff_bo10 = buff_bo10 | (0x01LL << (bo - 1));
            }
            for (int bo : elem["bo20"].as<JsonArray>())
            {
                buff_bo20 = buff_bo20 | (0x01LL << (bo - 1));
            }
            for (int bo : elem["boComut"].as<JsonArray>())
            {
                buff_boComut = buff_boComut | (0x01LL << (bo - 1));
            }            
            int _tmpComut = elem["tmpComut"].as<int>();
            int _taps = elem["taps"].as<int>();
            Serial.printf("\nComutador: %d", _tmpComut);
            Comut comut(id, _taps,  buff_biUp, buff_biDown, buff_bo1, buff_bo2, buff_bo4, buff_bo8, buff_bo10, buff_bo20, buff_boComut, _tmpComut);
            comut_lista->push_back(comut);
        }




    }
    file.close();
}

#endif