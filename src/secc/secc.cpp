
//
// Created by carlos on 08/07/2021.
//

#include "secc.h"

Secc::Secc(int identificacao,
           long long bo_abt,
           long long bo_fch,
           long bi_Abt,
           long bi_Fch,
           unsigned int tmp_Man,
           unsigned int tmp_Imob) : bo_estado{0, bo_abt, bo_fch, (bo_fch | bo_abt)},
           tmpMan{tmp_Man},
                                    tmpImob{tmp_Imob}

{
    id = identificacao;
    biAbt = bi_Abt;
    biFch = bi_Fch;
    estado = ABERTO;
}

Secc::~Secc()
{
}
void Secc::toggleEstado()
{
    if (estado == ABERTO)
        estado = FECHADO;
    else
        estado = ABERTO;
};

void Secc::setEstado(DJEstado val)
{
    this->estado = val;
    // if (val == INDEFINIDO) bo = bo & (~bo_estado[ABERTO]) & (~bo_estado[FECHADO]);
    //  if (val == ABERTO) bo = bo | (bo_estado[ABERTO]) & (~bo_estado[FECHADO]);
    //   if (val == FECHADO) bo = bo | (bo_estado[FECHADO]) & (~bo_estado[ABERTO]);
};

void Secc::abrir()
{
    estado = ABERTO;
    // bo = bo | (bo_estado[ABERTO]) & (~bo_estado[FECHADO]);
}

void Secc::fechar()
{
    estado = FECHADO;
    // bo = bo | (bo_estado[FECHADO]) & (~bo_estado[ABERTO]);
}

void Secc::analisa(void *pvParameters)
{

    Secc *secpnt = (Secc *)pvParameters;

    const TickType_t xDelayManobra = secpnt->tmpMan / portTICK_PERIOD_MS;
    const TickType_t xDelayImbolidade = secpnt->tmpImob / portTICK_PERIOD_MS;

    const TickType_t looptime = 100 / portTICK_PERIOD_MS;
for(;;)
{
    if ((secpnt->biAbt & io[0]) && (secpnt->estado != ABERTO))
    {
        Serial.printf("\nOrdem de abertura da SECC %x", secpnt->id);
        vTaskDelay(xDelayImbolidade);
        secpnt->setEstado(INDEFINIDO);
        vTaskDelay(xDelayManobra);
        secpnt->setEstado(ABERTO);
       
    }
    else if ((secpnt->biFch & io[0]) && (secpnt->estado != FECHADO))
    {
        Serial.printf("\nOrdem de fechamento da SECC %x", secpnt->id);
        vTaskDelay(xDelayImbolidade);
        secpnt->setEstado(INDEFINIDO);
        vTaskDelay(xDelayManobra);
        secpnt->setEstado(FECHADO);
     
    }
    vTaskDelay(looptime);
    }
}

long long Secc::get_Bo_Estado()
{
    return (bo_estado[estado]);
};

DJEstado Secc::get_Estado()
{
    return (estado);
}
