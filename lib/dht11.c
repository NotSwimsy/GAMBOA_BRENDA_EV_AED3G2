#ifndef DHT11_H_
#define DHT11_H_

#include "dht11.h"

void dht11_init(dht11_t*sensor) {
    sensor->port->CRL&=~(0x0F<<(sensor->pin_num*4)); 
    sensor->port->CRL|=(0x08<<(sensor->pin_num*4));  
    sensor->port->ODR|=(1<<sensor->pin_num); 
}
bool dht11_read(dht11_t*sensor) {
    uint8_t data[5]={0};
    uint32_t timeout;
    int i,j;
    set_pin_output_open_drain(sensor);
    sensor->port->ODR&=~(1<< sensor->pin_num);
    delay_us(20000);
    sensor->port->ODR|=(1 <<sensor->pin_num); 
    delay_us(40);
    set_pin_input(sensor);

    timeout= 0;
    while (leer_pin(sensor)&&+timeout<1000)delay_us(1);
    if(timeout>=1000) return false;
    timeout=0;
    while(!leer_pin(sensor)&&++timeout<1000) delay_us(1);
    if(timeout>=1000) 
    return false;
    timeout=0;
    while(leer_pin(sensor)&&++timeout<1000) delay_us(1);
    if(timeout >=1000) return false;
    for(i=0;i<5;++i) {
        for(j=0;j<8;++j){
        timeout= 0;
         while(!leer_pin(sensor)&&++timeout<1000) delay_us(1);
            if(timeout>=1000)
            return false;
         timeout= 0;
            while (leer_pin(sensor)&&++timeout<1000) delay_us(1);
            if(timeout>=1000) return false;
           if(timeout>40) {
            data[i]|=(1<<(7-j));
          }
        }
    }


    if(data[4]!=((data[0]+data[1]+data[2]+data[3])&0xFF)){
        return false;
    }

sensor->humidity=data[0]; 
sensor->humidity=data[1];
sensor->temperature=data[2];
sensor->temperature=data[3];
    return true;
}
