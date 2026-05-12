//
// Created by carlos on 06/07/2021.
//

#ifndef JIGAESP_ALARME_H
#define JIGAESP_ALARME_H

#include <cstdint>

extern long long bo;

enum AlmEstado {
    ATIVO = 2,
    INATIVO = 1
};

class Alarme {
public:
    //Cada equipamento vai guardar o banco certo da bo
    long long bo_alm = 0;
    long long bo_estado = 0;
    int id;
    AlmEstado estado = INATIVO;

    explicit Alarme(int id);

 //   void toggleEstado();
    void ativar();
    void desativar();
};





#endif //JIGAESP_ALARME_H
