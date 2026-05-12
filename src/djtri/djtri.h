//
// Created by carlos on 08/07/2021.
//

#ifndef JIGAESP_DJTRI_H
#define JIGAESP_DJTRI_H
#include <chrono>
#include <Arduino.h>
#include <ArduinoJson.h>

#include "common/common.h"

//Variavel Global da IO
extern long io[4];
extern long long bo;

class Djtri
{
protected:
    //Esse na inicializacao da instancia ira conter cada combinacao da bo
    const long long bo_estado[4];
    DJEstado estado;

    const unsigned int tmpAbt;
    const unsigned int tmpFch;

public:
    long biAbt;
    long biFch;
    int id;

    Djtri(int identificacao, long long bo_abt, long long bo_fch, long bi_Abt, long bi_Fch, unsigned int tmp_Abt = 35, unsigned int tmp_Fch = 45);
    ~Djtri();

    static void analisa(void *pvParameters);
    virtual void toggleEstado();
    virtual void setEstado(DJEstado val);
    virtual void abrir();
    virtual void fechar();

    virtual long long get_Bo_Estado();
    virtual DJEstado get_Estado();
};

#endif //JIGAESP_DJTRI_H
