
//
// Created by carlos on 08/07/2021.
//

#include "djtri.h"




Djtri::Djtri(int identificacao, long long bo_abt, long long bo_fch, long bi_Abt, long bi_Fch,  unsigned int tmp_Abt,  unsigned int tmp_Fch): bo_estado{0, bo_abt, bo_fch, (bo_fch | bo_abt)},
tmpAbt{tmp_Abt}, tmpFch{tmp_Fch}{

    id = identificacao;
    biAbt = bi_Abt;
    biFch = bi_Fch;
    estado = ABERTO;

}

Djtri::~Djtri(){

}




void Djtri::toggleEstado() {
    if (estado == ABERTO) estado = FECHADO;
    else estado = ABERTO;
};

void Djtri::setEstado(DJEstado val) {
    this->estado = val;
    //     if (val == INDEFINIDO) bo = bo & (~bo_estado[ABERTO]) & (~bo_estado[FECHADO]);
    //  if (val == ABERTO) bo = (bo | bo_estado[ABERTO]) & ~bo_estado[FECHADO];
    //   if (val == FECHADO) bo = (bo | bo_estado[FECHADO]) & ~bo_estado[ABERTO];
};

void Djtri::abrir() {
    estado = ABERTO;
   // bo = (bo | bo_estado[ABERTO] ) & ~bo_estado[FECHADO];
}

void Djtri::fechar() {
    estado = FECHADO;
    //bo = (bo | bo_estado[FECHADO] ) & ~bo_estado[ABERTO];
}



void Djtri::analisa(void *pvParameters) {
        //Serial.printf("\n ABT: %x FCH: %x BI: %x", totAbt, totFch, *bi);
    Djtri *djpnt = (Djtri*) pvParameters;
    const TickType_t tmpAb = djpnt->tmpAbt / portTICK_PERIOD_MS;
    const TickType_t tmpFc = djpnt->tmpFch / portTICK_PERIOD_MS;
    const TickType_t looptime = 3 / portTICK_PERIOD_MS;
    const auto _biAbt = djpnt->biAbt;
    const auto _biFch = djpnt->biFch;
    for (;;){
        if ((_biAbt & io[0]) && (djpnt->estado != ABERTO)) {
//            Serial.printf("\nOrdem de abertura do DJ %X ", djpnt->id);

            vTaskDelay(tmpAb);
            djpnt->abrir();
      

        } else if ((_biFch & io[0]) && (djpnt->estado != FECHADO)) {
//            Serial.printf("\nOrdem de fechamento do DJ %X", djpnt->id);
            vTaskDelay(tmpFc);
            djpnt->fechar();
        
        }
        vTaskDelay(looptime);
    }
}


long long Djtri::get_Bo_Estado(){
        return(bo_estado[estado]);
    };

DJEstado Djtri::get_Estado() {
return (estado);

}
