#include "fsm.h"

int Io::check_io(bi* bi_relay, bi* bi_event){
    for (int i = 0; i < BI_SIZE; i++){
        if (bi_relay->x[i] == bi_event->x[i]) return 1;
    }
    return 0;
}

