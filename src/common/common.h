//
// Created by carlos on 20/07/2021.
//

#ifndef JIGAESP_COMMON_H
#define JIGAESP_COMMON_H


enum Progresso {
    REPOUSO,
    ABERTURA,
    FECHAMENTO,
};

enum DJEstado{
    INDEFINIDO = 0,
    ABERTO = 1,
    FECHADO = 2,
    INCONSISTENTE = 3,
};


enum Fase{
    A,
    B,
    C
};

#endif //JIGAESP_COMMON_H
