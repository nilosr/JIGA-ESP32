#ifndef RELE_H
#define RELE_H

#include <vector>
#include <algorithm>
#include <functional>
#include <map>

#include "esp_timer.h"
#include "Arduino.h"

enum state_t{
    INTERMEDIARIO,
    ABERTO,
    FECHADO,
    INDEFINIDO,
    ABRINDO,
    FECHANDO,
    NUM_STATES
};


class io_t {
    public:
    std::vector<int> biAb; //Entradas para operar a abertura
    std::vector<int> biFc; //Entradas para operar o fechamento
    std::vector<int> boAb; //Saidas para estado aberto
    std::vector<int> boFc; //Saidas para estado fechado
};

class tmp_t  {
    public:
    uint64_t tAbt;
    uint64_t tFch; 
    uint64_t tImob; 
};

class instance_data {
    public:
    io_t io;
    tmp_t tmp;
    uint64_t t; //estampa do tempo de manobra
    std::vector<int> bi; //Entradas atuadas
    std::vector<int> bo; //Saida de contatos
    bool lock;// Bloqueia o comando
    bool triggered;
};

    state_t do_aberto(instance_data *data);
    state_t  do_abrindo(instance_data *data);
    state_t  do_fechado(instance_data *data);
    state_t  do_fechando(instance_data *data);

    std::map<std::pair<state_t, state_t>, std::function<state_t(instance_data *data)>> state_table{
    {{ABERTO,ABERTO}, do_aberto},
    {{ABERTO,INDEFINIDO}, do_fechando},
    {{INDEFINIDO,FECHADO}, do_fechado},
    {{FECHADO,FECHADO}, do_fechado},
    {{FECHADO,INDEFINIDO}, do_abrindo},
    {{INDEFINIDO,ABERTO}, do_aberto},  
    };

    state_t run_state(std::pair<state_t, state_t> states, instance_data *data){
    return state_table[states](data);
};


class Rele {
    public:
    instance_data _data;
    int _id;
    std::pair<state_t, state_t> state;
    
    Rele(instance_data *data, int id);
    void update_state(std::vector<int> input_val, std::vector<int> output_val);//Atualiza o estado
    std::vector<int> result(); //Retorna as BOs conforme o estado equipamento
    long long result_legacy(); //Retorna no formato de saida antigo  
};

class ReleMono:Rele {
public:
Rele fA;
Rele fB;
Rele fC;
};


class DjList {
    public:
    static std::vector<Rele> lista; // todos os reles;
    static void analisa(void *pvParameters);

};


#endif //BIESTAVEL_H