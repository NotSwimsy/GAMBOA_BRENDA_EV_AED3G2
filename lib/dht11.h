#ifndef DHT11_H
#define DHT11_H

#include "stm32f103xb.h"
#include <stdio.h>
#include <stdint.h>

typedef struct {
    // Configuración
    GPIO_TypeDef* port;       
    uint16_t      pin_num;    
    
    // Datos
    float         temperature;
    float         humidity;
} dht11_t;

   void dht11_init(dht11_t* sensor);
   bool dht11_read(dht11_t* sensor);

#endif