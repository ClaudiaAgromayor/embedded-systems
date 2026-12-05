#ifndef ADC_H
#define	ADC_H

void inicializarADC(void);
unsigned int interpolarSensor(unsigned int medida_adc);
unsigned int getMedidaADC(unsigned char pin_analogico);
void configurarPinADC(unsigned char pin_analogico);

#endif	/* ADC_H */




