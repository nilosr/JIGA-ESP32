
//
// Created by carlos on 08/07/2021.
//

#include "djmono.h"


    Djmono::Djmono(int identificacao, long long bo_abt, long long bo_fch, long bi_Abt, long bi_Fch,
    long long bo_abtA, long long bo_fchA, long bi_AbtA, long bi_FchA,
    long long bo_abtB, long long bo_fchB, long bi_AbtB, long bi_FchB,
    long long bo_abtC, long long bo_fchC, long bi_AbtC, long bi_FchC,  unsigned int tmp_Abt,  unsigned int tmp_Fch) :  Djtri{identificacao, bo_abt, bo_fch, bi_Abt, bi_Fch, tmp_Abt, tmp_Fch},
    FaseA{0, bo_abtA, bo_fchA, bi_AbtA, bi_FchA, tmp_Abt, tmp_Fch},
    FaseB{1, bo_abtB, bo_fchB, bi_AbtB, bi_FchB, tmp_Abt, tmp_Fch},
    FaseC{2, bo_abtC, bo_fchC, bi_AbtC, bi_FchC, tmp_Abt, tmp_Fch}
    {
    }


    void Djmono::abrir(){
        FaseA.abrir();
        FaseB.abrir();
        FaseC.abrir();
        estado = ABERTO;

    };
    void Djmono::fechar(){
        FaseA.fechar();
        FaseB.fechar();
        FaseC.fechar();
        estado = FECHADO;
    };

void Djmono::toggleEstado() {
    if (estado == ABERTO) {
    fechar();
    }
    else {
        abrir();
    }

}

void Djmono::setEstado(DJEstado val) {
    estado = val;
    FaseA.setEstado(val);
    FaseB.setEstado(val);
    FaseC.setEstado(val);

};

DJEstado Djmono::get_Estado(){
if ((FaseA.get_Estado() == FaseB.get_Estado()) &&( FaseB.get_Estado() == FaseC.get_Estado())){
    estado = FaseA.get_Estado();
    return estado;
}
estado = INDEFINIDO;
return estado;
};

long long Djmono::get_Bo_Estado(){
get_Estado();
return (bo_estado[estado] | FaseA.get_Bo_Estado() | FaseB.get_Bo_Estado() | FaseC.get_Bo_Estado());
};


