//
// Created by carlos on 08/07/2021.
//

#ifndef JIGAESP_COMUT_H
#define JIGAESP_COMUT_H
#include <chrono>
#include <Arduino.h>
#include <ArduinoJson.h>

#include "common/common.h"


//Variavel Global da IO
extern long io[4];

class Comut {
    protected:
    //Esse na inicializacao da instancia ira conter cada combinacao da bo
    long long bo_estado;
    unsigned int tapatual;

    const unsigned int tmpComut;
    const unsigned int maxtap;

public:

    long biUp;
    long biDown;
    int id;
    long long bo1;
    long long bo2; 
    long long bo4;
    long long bo8;
    long long bo10;
    long long bo20;
    long long boComut;


    Comut(
    int identificacao,
    unsigned int _taps,
    long long _bi_Up, 
    long _bi_Down, 
    long long _bo1, 
    long long _bo2, 
    long long _bo4,
    long long _bo8,
    long long _bo10,
    long long _bo20,
    long long _boComut,
    unsigned int _tmpComut = 5000);
    //~Comut();

    static void analisa(void *pvParameters);
    void setTap(int val);
    void subir();
    void descer();
 
    long long get_Bo_tap();
    unsigned int get_tap();




};




#endif //JIGAESP_COMUT_H


