//
// Created by carlos on 06/07/2021.
//
#include "alarme.h"


Alarme::Alarme(int id) {
    this->id = id;
}
// void Alarme::toggleEstado() {
//     if (this->estado == ATIVO) this->desativar();
//     else this->ativar();
// };

void Alarme::ativar() {
    this->estado = ATIVO;
    this->bo_estado = this->bo_alm;
    //bo = bo | this->bo_alm;
}
void Alarme::desativar() {
    this->estado = INATIVO;
    this->bo_estado = 0x000000;
    //bo = bo & ~this->bo_alm;
}

