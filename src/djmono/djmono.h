//
// Created by carlos on 08/07/2021.
//

#ifndef JIGAESP_DJMONO_H
#define JIGAESP_DJMONO_H
#include <chrono>
#include <Arduino.h>
#include <ArduinoJson.h>

#include "common/common.h"
#include "djtri/djtri.h"
#include "common/common.h"

class Djmono : public Djtri {
public:
Djtri FaseA;
Djtri FaseB;
Djtri FaseC;

    Djmono(int identificacao, long long bo_abt, long long bo_fch, long bi_Abt, long bi_Fch,
    long long bo_abtA, long long bo_fchA, long bi_AbtA, long bi_FchA,
    long long bo_abtB, long long bo_fchB, long bi_AbtB, long bi_FchB,
    long long bo_abtC, long long bo_fchC, long bi_AbtC, long bi_FchC,  unsigned int tmp_Abt = 35,  unsigned int tmp_Fch = 45);


    void abrir() override;
    void fechar() override;
    void toggleEstado() override;
    void setEstado(DJEstado val) override;

    DJEstado get_Estado() override;

    long long get_Bo_Estado() override;
};




#endif //JIGAESP_DJMONO_H


