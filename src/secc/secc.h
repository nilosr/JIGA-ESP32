//
// Created by carlos on 08/07/2021.
//

#ifndef JIGAESP_SECC_H
#define JIGAESP_SECC_H
#include <chrono>
#include <Arduino.h>
#include <ArduinoJson.h>

#include "common/common.h"


extern long io[4];
extern long long bo;
class Secc {
    protected:
    //Esse na inicializacao da instancia ira conter cada combinacao da bo
    const long long bo_estado[4];
    const unsigned int tmpMan;
    const unsigned int tmpImob;
    
    DJEstado estado;


public:

    long biAbt;
    long biFch;
    int id;


    Secc(int identificacao, long long bo_abt, long long bo_fch, long bi_Abt, long bi_Fch, unsigned int tmp_Man = 1000,  unsigned int tmp_Imob = 1500);
    ~Secc();

    static void analisa(void *pvParameters);
    virtual void toggleEstado();
    virtual void setEstado(DJEstado val);
    virtual void abrir();
    virtual void fechar();
    virtual long long get_Bo_Estado();
    virtual DJEstado get_Estado();
};




#endif //JIGAESP_DJTRI_H


