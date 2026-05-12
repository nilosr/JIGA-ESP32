#ifndef I2CAPI_H
#define I2CAPI_H

#include <Arduino.h>
#include "Wire.h"




//DEFINICAO DO BARRAMENTO I2C
//BINARIA
#define SDA_1 33 //32
#define SCL_1 32 //33
//RELES
#define SDA_2 27 //26
#define SCL_2 26 //27


//ENDERECO DOS MCP23017s
#define BI1ADD 0x20
#define BO1ADD 0x20
#define BO2ADD 0x21
#define BO3ADD 0x23

//ENDERECOS DOS REGISTRADORES
#define IODIRA 0x00
#define IODIRB 0x01
#define IPOLA 0x02
#define IPOLB 0x03
#define OLATA 0x14
#define OLATB 0x15
#define GPIOA 0x12
#define GPIOB 0x13

#define SLOW_SPEED   100000
#define HIGH_SPEED   400000
#define ULTRA_SPEED 1700000


extern long io[4];
extern long long bo;
extern int ReportTrig;



//Inicializa a placa
void initializeI2C();

//Programa o registrador
void progMcp(TwoWire *driver, int adress, int reg, int val);

//Retorna um unsigned int com a leitura
long lerbancos(TwoWire *driver, int address, int reg);

//salava em uma array os valores lidos
void lerbancos(TwoWire *driver, int address, int reg, int size, int *arrPos);


//Sabendo que uso o MCP23017 e vou ler os bancos GPIOA e GPIOB
//Também tem a opcao de inverter a leitura visto que as bos podem estar invertidas
std::vector<int> salvaIO(TwoWire *driver, const int address, int invert);


void progMcp(TwoWire *driver, int adress, int reg, int val) {
    driver->beginTransmission(adress);
    driver->write(reg);
    driver->write(val);
    driver->endTransmission();
}

void progMcp2(TwoWire *driver, int adress, int reg, int val1, int val2) {
    driver->beginTransmission(adress);
    driver->write(reg);
    driver->write(val1);
    driver->write(val2);
    driver->endTransmission();
}

long lerbancos(TwoWire *driver, int address, int reg) {
    int size = 2;
    int disponivel = 0;
    byte msb = 0;
    byte lsb = 0;
    //LEITURA DO I2C BI
    driver->beginTransmission(address);
    driver->write(reg); // set MCP23017 memory pointer to GPIOB address
    driver->endTransmission();
    driver->requestFrom(address, size); // request one byte of data from MCP20317
    disponivel = driver->available();
    if (disponivel != size) {
        Serial.printf("\n ERRO: Equip. 0x%X quantidade retornada diferente da solicitada. %d", address, disponivel);
    }
    msb = driver->read();
    lsb = driver->read();
    return ( (lsb << 8) | msb); // store the incoming byte into “inputs”

}


void initializeI2C() {
    Wire.begin(SDA_1, SCL_1,  (u_int32_t) 400000);
    Wire1.begin(SDA_2, SCL_2, (u_int32_t) 400000);

    progMcp(&Wire, BI1ADD, IPOLA, 0xFF);
    progMcp(&Wire, BI1ADD, IPOLB, 0xFF);

    progMcp(&Wire1, BO1ADD, IODIRA, 0x00);
    progMcp(&Wire1, BO1ADD, IODIRB, 0x00);
    progMcp(&Wire1, BO2ADD, IODIRA, 0x00);
    progMcp(&Wire1, BO2ADD, IODIRB, 0x00);
    progMcp(&Wire1, BO3ADD, IODIRA, 0x00);
    progMcp(&Wire1, BO3ADD, IODIRB, 0x00);

    //Colcar todos os contatos em 0
    progMcp(&Wire1, BO1ADD, GPIOA, 0xFF);
    progMcp(&Wire1, BO1ADD, GPIOB, 0xFF);
    progMcp(&Wire1, BO2ADD, GPIOA, 0xFF);
    progMcp(&Wire1, BO2ADD, GPIOB, 0xFF);
    progMcp(&Wire1, BO3ADD, GPIOA, 0xFF);
    progMcp(&Wire1, BO3ADD, GPIOB, 0xFF);

}

void atualizaIO() {

    //static int var = 0;
    long buff[4];
    buff[0] = lerbancos(&Wire, BI1ADD, GPIOA);
    //Inverter os bits
  //  buff[1] = lerbancos(&Wire1, BO1ADD, GPIOA);
  //  buff[2] = lerbancos(&Wire1, BO2ADD, GPIOA);
  //  buff[3] = lerbancos(&Wire1, BO3ADD, GPIOA);

    if (buff[0] != io[0]) {
        ReportTrig = 1;
        io[0] = buff[0];
    }

    // //logica simples de debounce
    // for (int i = 0; i < 4; i++) {
    //     if (buff[i] != io[i]) {
    //         var++;
    //         io[i] = buff[i];
    //     }
    // }

    // if (var > 0) {
    //     //Impressao da variacao no console
    //     Serial.printf("\nVariacao\nBI: ");
    //     for (int i = 0; i < 16; i++) {
    //         int a = (buff[0] >> i) & 0x01;
    //         Serial.printf("%X ", a);
    //     }
    //     Serial.printf("\nBO: ");
    //     for (int j = 1; j < 4; j++) {
    //         for (int i = 0; i < 16; i++) {
    //             int a = (buff[j] >> i) & 0x01;
    //             Serial.printf("%X ", a);
    //         }
    //     }
    //     var = 0;
    //     ReportTrig = 1;
    // }
};


void setIO() {
    
    //passa por todos os alarmes
    bo = 0LL;

    for (std::list<Alarme>::iterator itr = almlst.begin(); itr != almlst.end(); ++itr) {
        bo = bo | itr->bo_estado;
    }
    for (std::list<Djtri>::iterator itr = djtrilst.begin(); itr != djtrilst.end(); ++itr) {
        bo = bo | itr->get_Bo_Estado();
    }
    for (std::list<Secc>::iterator itr = secclst.begin(); itr != secclst.end(); ++itr) {
        bo = bo | itr->get_Bo_Estado();
    }
    for (std::list<Djmono>::iterator itr = djmonolst.begin(); itr != djmonolst.end(); ++itr) {
        bo = bo | itr->get_Bo_Estado();
    }

    for (std::list<Comut>::iterator itr = comutlst.begin(); itr != comutlst.end(); ++itr) {
        bo = bo | itr->get_Bo_tap();
    }

progMcp2(&Wire1, BO1ADD, GPIOA, (bo & 0xFF), ((bo >> 8) & 0xFF));
progMcp2(&Wire1, BO2ADD, GPIOA, ((bo >> 16) & 0xFF), ((bo >> 24) & 0xFF));
progMcp2(&Wire1, BO3ADD, GPIOA, ((bo >> 32) & 0xFF), ((bo >> 40) & 0xFF));

}


#endif