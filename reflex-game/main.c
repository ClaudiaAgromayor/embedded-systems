

// JUEGO DE REFLEJOS
// Claudia Agromayor, Jorge Álvarez y Roberto Fernández




//HARDWARE
// FSR en AN0 (RA0), AN1(RA1), AN4(RB2) OJO QUITAR JUMPER PULSADOR INTEGRADO
// Potenciometro INTEGRADO en AN5 (RB3)
// BUZZER en RB6
// DISPLAY en RB8 y RB9
// Pulsador en RB10
// LEDS externos en RB13,14,15 OJO QUITAR JUMPER LEDS INTEGRADOS



#include <p33FJ32MC202.h>
#include <stdlib.h>             // Para usar rand
#include "config.h"
#include "adc.h"
#include "timer.h"
#include "pwm.h"
#include "display.h"
#include <stdint.h>            // Para el display




static unsigned int ticks = 0;
static unsigned int segundos = 0;

static unsigned int buzz = 0;
static unsigned int ticks_buzzer = 0;



int main(void) {

    inicializarReloj();

    TRISB |= (1<<10);                                    // Pulsador
    TRISB &= ~((1<<6)|(1<<13)|(1<<14)|(1<<15));         // Buzzer + LEDS
    PORTB &= ~((1<<6)|(1<<13)|(1<<14)|(1<<15));
    

    configurarPinADC(0);                                //FSR
    configurarPinADC(1);                                //FSR
    configurarPinADC(4);                                //FSR
    configurarPinADC(5);                                //Potenciometro


    inicializarTimer1(1);     // 0,1 ms
    inicializarPWM(1<<6);    
    inicializarADC();

    
    unsigned int estado=0;

    unsigned int pulsador = 0;  
    unsigned int pulsador_ant;

    unsigned int i=0;
    unsigned int j=0;
    unsigned int puntos = 0;
    unsigned int led_random []={0, 0, 0};      // la posicion 0 es para led 13 y la 2 para 15

    unsigned int fuerza [] = {0,0,0};          // la posicion 0 es para fsr en AN0 y la 2 para fsr en AN4
    unsigned int medida_adc []={0, 0, 0, 0};   // de posicion 0 a 2 es para FSRs y la 3 para potenciometro
    unsigned int periodo = 20;
    
    int n_aleatorio = 0;
    int n_aleatorio_antiguo;      // Para evitar que de como acierto varias veces un solo golpe obligando a cambiar de pin aleatorio
    
    
    n_aleatorio_antiguo = n_aleatorio;
    n_aleatorio = rand() % 3;                   // devuelve 0,1,2
    
    

    while(1){
        
        
        while (estado==0){
            
            TM1637_DisplayNumber(puntos);           // Mostrar puntos anterior partida por pantalla
            PORTB &= ~((1<<13)|(1<<14)|(1<<15));        // Apagar LEDs    
            periodoPWM(6,periodo);
            dcPWM(6, 0);                                // Apagar buzzer
            
            
            //CAMBIO DE ESTADO
            pulsador_ant= pulsador;        
            pulsador = (PORTB >> 10) & 0x1;
            if (pulsador > pulsador_ant){
                ticks = 0;                              // Reiniciar Tiempo
                segundos=0;
                puntos = 0;                             // Reiniciar Puntos
                estado = 1;                             // Cambio de estado
            } 
            
            
        }
        while(estado==1){
            
            // Mostrar puntos por pantalla
            TM1637_DisplayNumber(puntos);
            
            //Lectura e interpolación medidas FSRs
            medida_adc[0] = getMedidaADC(0);
            medida_adc[1] = getMedidaADC(1);
            medida_adc[2] = getMedidaADC(4);

            fuerza[0] = interpolarSensor(medida_adc[0]);
            fuerza[1] = interpolarSensor(medida_adc[1]);
            fuerza[2] = interpolarSensor(medida_adc[2]);
            
            // Lectura Potenciometro y adapación de periodo buzzer
            medida_adc[3] = getMedidaADC(5);
            periodo = 20.4 + medida_adc[3] * 0.017595;
            
            // Encendido Led Aleatorio
            PORTB |= (1 << (n_aleatorio+13));
           
            // Asignación de 1 al vector led_random en la posicion del led aleatorio
            for (j=0;j<3;j++){
                if( j== n_aleatorio){
                    led_random[j] = 1;
                }else{
                    led_random[j] = 0;
                }
            }
            
            // CASO DE ACIERTO
            for (i=0;i<3;i++){
                
                //Si la fuerza del vector asociado al pin aleatorio es mayor que 1:
                if ((fuerza[i] > 250) && (led_random[i]==1)){     
                    puntos++;                           // Sumo Puntuación
                    ticks_buzzer=0;
                    buzz=1;
                    while (buzz==1){                    // Entra en semi estado de Ruido
                        periodoPWM(6,periodo);
                        dcPWM(6, periodo/2);            // Encender buzzer
                    }
                    dcPWM(6, 0);                                //Apagar buzzer 
                    PORTB &= ~((1<<13)|(1<<14)|(1<<15));        // Apagar LEDs
                    
                    // Tomar un nuevo valor aleatorio entre 0 y 2
                    do{
                    n_aleatorio = rand() % 3;              
                    }while(n_aleatorio == n_aleatorio_antiguo);
                    
                    n_aleatorio_antiguo = n_aleatorio;
                }
                
            }
            
            //CAMBIO DE ESTADO (No borro puntuación hasta nueva partida)
            
            if(segundos>=20){
                ticks=0;
                segundos=0;
                estado=0;
            }
            
        }     
       

    }
    return 0;
}



void __attribute__((interrupt, no_auto_psv))_T1Interrupt(void){
    IFS0bits.T1IF = 0; 
    
    ticks++;
    
    if(ticks>10000){
        ticks=0;
        segundos++;
    }

    
    if (buzz==1){
        ticks_buzzer++;
    }
    if(ticks_buzzer>=1000){      //equivale a 100 ms de buzzer
        ticks_buzzer=0;
        buzz=0;
    }
    
}








