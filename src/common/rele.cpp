#include "rele.h"


state_t do_aberto(instance_data *data){
    data->triggered = !data->triggered && !data->lock && std::includes(
        data->io.biFc.begin(),data->io.biFc.end(),
        data->bi.begin(), data->bi.end()); // Se existe um trig para abertura


    if (data->triggered) data->t = esp_timer_get_time() + data->tmp.tImob;
    if (data->t >= esp_timer_get_time() ) {
        data->t = esp_timer_get_time() + data->tmp.tFch;
        return INDEFINIDO;

    
    }
    return ABERTO;
};

state_t do_fechado(instance_data *data){
    data->triggered = !data->triggered && !data->lock && std::includes(
        data->io.biAb.begin(),data->io.biAb.end(),
        data->bi.begin(), data->bi.end()); // Se existe um trig para abertura


    if (data->triggered) data->t = esp_timer_get_time() + data->tmp.tImob;
    if (data->t >= esp_timer_get_time() ) {
        data->t = esp_timer_get_time() + data->tmp.tAbt;
        return INDEFINIDO;

    
    }
    return FECHADO;
};




state_t  do_abrindo(instance_data *data){
    if (data->t >= esp_timer_get_time()){
    data->triggered = 0;
    return ABERTO;
    }
    return INDEFINIDO;
};

state_t  do_fechando(instance_data *data){

    if (data->t >= esp_timer_get_time()){
    data->triggered = 0;
    return FECHADO;
    }

    return INDEFINIDO;
};



    Rele::Rele(instance_data *data, int id){
        _data = *data;
        _id = id;
        std::sort(_data.io.biAb.begin(), _data.io.biAb.end());
        std::sort(_data.io.biFc.begin(), _data.io.biFc.end());
        state = {ABERTO, ABERTO};
    };


 void Rele::update_state(std::vector<int> input_val, std::vector<int> output_val){
     _data.bi = input_val;
    state_t next_state = run_state(state, &_data);
    if (next_state == state.second) return;
    else {
        state.first = state.second;
        state.second = next_state;
        return;
    }
 };