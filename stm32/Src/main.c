
#include <stdint.h>
#include <stdlib.h>
#include "stm32f103c8_uteq_v4.h"

/* Variables UART */
uint8_t datoUART;
char bufferUART[24];
uint8_t indice = 0;

/* Valores de los gatillos */
volatile uint16_t gatilloIzq = 0;
volatile uint16_t gatilloDer = 0;

/* Funciones */
void ConfigurarGPIO(void);
void ConfigurarUSART1(void);
void ProcesarDatos(void);
void ControlarMotores(void);

int main(void)
{
    ConfigurarGPIO();
    ConfigurarUSART1();

    while(1)
    {
        /* Recibir datos del ESP32 */
        if(ADDR_USART1_SR->RXNE == 1)
        {
            datoUART = (uint8_t)ADDR_USART1_DR->DR;

            if(datoUART == '\n')
            {
                if(indice > 0)
                    ProcesarDatos();

                indice = 0;
            }
            else if(datoUART != '\r')
            {
                if(indice < sizeof(bufferUART) - 1)
                    bufferUART[indice++] = datoUART;
                else
                    indice = 0;
            }
        }

        /* Controlar motores y LED */
        ControlarMotores();
    }
}

void ConfigurarGPIO(void)
{
    volatile uint32_t *GPIOB_CRL = (volatile uint32_t*)0x40010C00;
    volatile uint32_t *GPIOB_ODR = (volatile uint32_t*)0x40010C0C;

    /* Habilitar relojes GPIOA, GPIOB y GPIOC */
    ADDR_RCC_APB2ENR->iopaen = 1;
    ADDR_RCC_APB2ENR->iopben = 1;
    ADDR_RCC_APB2ENR->iopcen = 1;

    /* PB0 y PB1 como salidas de propósito general */
    *GPIOB_CRL &= ~(0xFF);
    *GPIOB_CRL |= 0x22;

    /* Apagar PB0 y PB1 */
    *GPIOB_ODR &= ~(0x03);

    /* PC13 como salida */
    ADDR_GPIOC_CRH->mode13 = 2;
    ADDR_GPIOC_CRH->cnf13 = 0;
    ADDR_GPIOC_ODR->odr13 = 1;
}

void ConfigurarUSART1(void)
{
    /* Habilitar USART1 */
    ADDR_RCC_APB2ENR->usart1en = 1;

    /* PA9 como TX */
    ADDR_GPIOA_CRH->mode9 = 3;
    ADDR_GPIOA_CRH->cnf9 = 2;

    /* PA10 como RX */
    ADDR_GPIOA_CRH->mode10 = 0;
    ADDR_GPIOA_CRH->cnf10 = 1;

    /* Baud rate 115200 con reloj APB2 de 8 MHz */
    ADDR_USART1_BRR->DIV_Mantissa = 4;
    ADDR_USART1_BRR->DIV_Fraction = 5;

    /* Habilitar recepción y USART */
    ADDR_USART1_CR1->RE = 1;
    ADDR_USART1_CR1->UE = 1;
}

void ProcesarDatos(void)
{
    char *separador;
    char *fin;
    long izq;
    long der;

    bufferUART[indice] = '\0';
    separador = NULL;

    for(uint8_t i = 0; i < indice; i++)
    {
        if(bufferUART[i] == ',')
        {
            separador = &bufferUART[i];
            break;
        }
    }

    if(separador == NULL)
        return;

    *separador = '\0';

    izq = strtol(bufferUART, &fin, 10);

    if(fin == bufferUART || *fin != '\0')
        return;

    der = strtol(separador + 1, &fin, 10);

    if(fin == separador + 1 || *fin != '\0')
        return;

    if(izq < 0 || izq > 1023 || der < 0 || der > 1023)
        return;

    gatilloIzq = (uint16_t)izq;
    gatilloDer = (uint16_t)der;
}

void ControlarMotores(void)
{
    volatile uint32_t *GPIOB_ODR = (volatile uint32_t*)0x40010C0C;

    /* Motor izquierdo: PB0 */
    if(gatilloIzq > 50)
        *GPIOB_ODR |= (1 << 0);
    else
        *GPIOB_ODR &= ~(1 << 0);

    /* Motor derecho: PB1 */
    if(gatilloDer > 50)
        *GPIOB_ODR |= (1 << 1);
    else
        *GPIOB_ODR &= ~(1 << 1);

    /* LED indicador */
    if(gatilloIzq > 50 || gatilloDer > 50)
        ADDR_GPIOC_ODR->odr13 = 0;
    else
        ADDR_GPIOC_ODR->odr13 = 1;
}
