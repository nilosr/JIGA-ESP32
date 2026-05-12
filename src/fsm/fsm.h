#ifndef FSM_H
#define FSM_H
#define BI_SIZE 16
#define BO_SIZE 48

#include <freertos/FreeRTOS.h>

typedef struct bi {int x[BI_SIZE];} bi_t;
typedef struct bo {int x[BO_SIZE];} bo_t;

class Event_data;
class Relay;


//Estados do objeto
enum State
    { 
        ESTADO_ABERTO, 
        ESTADO_FECHADO, 
        ESTADO_INDEFINIDO, 
        ESTADO_INCONSISTENTE
    };
enum Transition
    {
        TR_ABRINDO,
        TR_FECHANO
    };

class Event_data {
    Relay *relay;
    bi_t *bi; //entradas para leitura do evento 
    bo_t *bo; //saidas de disparo
    int time_now;
};

//Binarias;
class  Io
    {
    bo_t aberto;
    bo_t fechado;
    bi_t bi_abrir;
    bi_t bi_fechar;
    int check_io(bi* bi_relay, bi* bi_event); //Verifica se uma das binarias esta ativa
    }; 
//Tempos de transicao
class Tmp 
    {
        int tmp_imobilidade;
        int tmp_abertura;
        int tmp_fechamento;
    };

class Relay {
    private:
        int tick_next_state;
    
    public:
        State state;
        Transition transisition; //Estado e transicao compoe os dois elementos do estado
        Io io;
        Tmp tmp;
        bool lock; //Impede mudança do estado 
        State run_state(Event_data *data); //Roda o estado        
};


#endif //FSM_H

