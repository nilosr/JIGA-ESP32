
//
// Created by carlos on 08/07/2021.
//

#include "comut.h"

Comut::Comut(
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
    unsigned int _tmpComut): tmpComut{_tmpComut}, maxtap{_taps}{
        id = identificacao;
        biUp =    _bi_Up;
        biDown = _bi_Down;
        bo1 = _bo1;
        bo2 = _bo2; 
        bo4 = _bo4;
        bo8 = _bo8;
        bo10 = _bo10;
        bo20 = _bo20;
        boComut = _boComut;
        tapatual = 1;

}

void Comut::setTap(int val) {
    if ((val > 1) &&(val < maxtap))this->tapatual = val;
};

void Comut::subir() {
    if (tapatual < maxtap) tapatual++;
}

void Comut::descer() {
     if (tapatual > 1) tapatual--;
}

long long Comut::get_Bo_tap(){
    unsigned int _bo1, _bo2, _bo4, _bo8, _bo10, _bo20;
    /* Retirado em 15/10/2025
    _bo1 = (tapatual & 0x01);
    _bo2 = ((tapatual >> 1) & 0x01);
    _bo4 = ((tapatual >> 2) & 0x01);
    _bo8 = ((tapatual >> 3) & 0x01); 
    //_bo10 = ((tapatual >> 4) & 0x01);    
    //_bo20 = ((tapatual >> 5) & 0x01);    
    if (tapatual >= 10)_bo10 = 1; else _bo10 = 0;
    if (tapatual >= 20)_bo20 = 1;} else _bo20 = 0;
    */
    
    // Alteração TAP 15/10/2025
    unsigned int unidade = tapatual % 10;
    unsigned int dezena = tapatual / 10;
    _bo1 = (unidade & 0x01);
    _bo2 = ((unidade >> 1) & 0x01);
    _bo4 = ((unidade >> 2) & 0x01);
    _bo8 = ((unidade >> 3) & 0x01);   
    if (dezena == 1 || dezena == 3){_bo10 = 1;} else {_bo10 = 0;}
    if (dezena >= 2){_bo20 = 1;} else {_bo20 = 0;}    

    bo_estado = (_bo1*bo1) | (_bo2*bo2) | (_bo4*bo4) | (_bo8*bo8) | (_bo10*bo10) | (_bo20*bo20);
    return bo_estado;
    };

void Comut::analisa(void *pvParameters) {
        //Serial.printf("\n ABT: %x FCH: %x BI: %x", totAbt, totFch, *bi);
    Comut *comutpnt = (Comut*) pvParameters;
    const TickType_t tmpCom = comutpnt->tmpComut / portTICK_PERIOD_MS;
    const TickType_t looptime = 3 / portTICK_PERIOD_MS;
    for (;;){
        if (comutpnt->biUp & io[0]) {
            Serial.printf("\nOrdem de subida do Comut %X ", comutpnt->id);
        //    comutpnt->setTap(0);
        //    vTaskDelay(tmpCom);
            comutpnt->subir();
            vTaskDelay(tmpCom);

        } else if (comutpnt->biDown & io[0]) {
            Serial.printf("\nOrdem de descida do Comut %X", comutpnt->id);
        //    comutpnt->setTap(0);
        //    vTaskDelay(tmpCom);
            comutpnt->descer();
            vTaskDelay(tmpCom);
        }
        vTaskDelay(looptime);
    }
}




unsigned int Comut::get_tap() {
return (tapatual);

}
