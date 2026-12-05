#include <p33FJ32MC202.h>
#include "adc.h"
#include "config.h"  

#define NUM_PINES_AD 6 // Número de pines A/D


// ------------------------------------------------------
// ------------ VARIABLES GLOBALES AL MÓDULO ------------
// ------------------------------------------------------

static unsigned int medida_adc[] = {0, 0, 0, 0, 0, 0};
static unsigned char pin_configurado[] = {0, 0, 0, 0, 0, 0};
static unsigned char pin_ad = 0;



//void __attribute__((interrupt, no_auto_psv))_ADC1Interrupt(void);



void configurarPinADC(unsigned char pin_analogico) {

    // Comprobar que el argumento es válido
if (pin_analogico >= NUM_PINES_AD)
return;

// Configurar como entrada
if (pin_analogico <= 1)
TRISA |= 1 << pin_analogico;
else
TRISB |= 1 << (pin_analogico - 2);
AD1PCFGL &= ~(1 << pin_analogico); // Pin analógico
pin_configurado[pin_analogico] = 1;
}


void inicializarADC(void) {
AD1CON3 = 0x0105; // Muestreo: 1 ciclo, ADCS = 5
IFS0bits.AD1IF = 0; // Borrar la bandera
IEC0bits.AD1IE = 1; // Habilitar interrupciones
IPC3bits.AD1IP = 4; // Prioridad interrupciones
AD1CON1 = 0x80E0; // ON, conversión automática
// Seleccionar el primer pin analógico configurado
unsigned char i = 0;
for (i = 0; i < NUM_PINES_AD; i++) {
    if (pin_configurado[i] == 1) {
        pin_ad = i;
        break;
    }
}
AD1CHS0 = pin_ad;
AD1CON1 |= 1 << 1; // Empezar a muestrear
}

unsigned int getMedidaADC(unsigned char pin_analogico) {
if (pin_analogico >= NUM_PINES_AD)
return 0;
else
return medida_adc[pin_analogico];
}



void __attribute__((interrupt, no_auto_psv))_ADC1Interrupt(void) {
IFS0bits.AD1IF = 0; // Borrar la bandera
medida_adc[pin_ad] = ADC1BUF0; // Guardar la medida
// Buscar el siguiente A/D que se debe muestrear
// ¡ATENCIÓN! Bloquea el programa si no hay ningún
// pin analógico configurado
do {
pin_ad++;
if (pin_ad >= NUM_PINES_AD)
pin_ad = 0;
} while (pin_configurado[pin_ad] == 0);
AD1CHS0 = pin_ad; // Seleccionar el nuevo pin AD
AD1CON1 |= 1 << 1; // Empezar a muestrear
}




unsigned int interpolarSensor(unsigned int medida_adc){
    unsigned int vec_adc[] = {137 , 235 , 317 , 353 , 470 , 599 , 653 , 707 , 999 , 1023 , 1023 , 1023 , 1023};
    unsigned int vec_f[] = {100 , 200 , 250 , 300 , 500 , 600 , 700 , 800 , 1000 , 1200 , 1300 , 1700 , 1800};
    unsigned char n = 13;
    unsigned int fuerza=0;
    unsigned int i=0;
    long num = 1;
    long denom = 1;
    
    
    if (medida_adc <= vec_adc[0]){
        fuerza = vec_f[0];
    }else if (medida_adc >= vec_adc[n-1]){
        fuerza = vec_f[n-1];
    }else{
        for(i=0; i<n-1 ;i++){           
         
            if(medida_adc>=vec_adc[i] && medida_adc<=vec_adc[i+1]){
                
                num = (vec_f[i+1] -  vec_f[i])*(medida_adc-vec_adc[i]);
                denom = vec_adc[i+1] -  vec_adc[i];
                
                fuerza = vec_f[i] + (num/denom);
                
            }    
            
        }    
    }
    
    return fuerza;
    
}