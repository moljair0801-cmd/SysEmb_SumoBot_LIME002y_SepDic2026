/*
 * stm32f103c8_uteq_v4_estilo_profesor.h
 *
 * Adaptacion para STM32F103C8T6 siguiendo el estilo de acceso de la libreria STM32F407 del profesor
 * Mantiene, en lo posible, el estilo de estructuras de bits usado
 * en la libreria original.
 *
 * MCU objetivo: STM32F103C8T6 (medium-density)
 */

#ifndef STM32F103C8_UTEQ_H_
#define STM32F103C8_UTEQ_H_

#include <stdint.h>

/********************************** Library for RCC **********************************/
#define ADDR_RCC_BASE       0x40021000UL

#define RCC_OFFSET_APB2ENR  0x18UL
#define RCC_OFFSET_APB1ENR  0x1CUL
#define RCC_OFFSET_AHBENR   0x14UL

/* RCC_AHBENR */
typedef struct
{
    uint32_t dma1en       : 1;  /* Bit 0 */
    uint32_t dma2en       : 1;  /* Bit 1: not available on STM32F103C8 */
    uint32_t sramen       : 1;  /* Bit 2 */
    uint32_t reserved1    : 1;
    uint32_t flitfen      : 1;  /* Bit 4 */
    uint32_t reserved2    : 1;
    uint32_t crcen        : 1;  /* Bit 6 */
    uint32_t reserved3    : 25;
} RCC_AHBENR_t;

#define ADDR_RCC_AHBENR ((volatile RCC_AHBENR_t*)(ADDR_RCC_BASE + RCC_OFFSET_AHBENR))

/* RCC_APB1ENR */
typedef struct
{
    uint32_t tim2en      : 1;  /* Bit 0 */
    uint32_t tim3en      : 1;  /* Bit 1 */
    uint32_t tim4en      : 1;  /* Bit 2 */
    uint32_t reserved1   : 8;
    uint32_t wwdgen      : 1;  /* Bit 11 */
    uint32_t reserved2   : 2;
    uint32_t spi2en      : 1;  /* Bit 14 */
    uint32_t reserved3   : 2;
    uint32_t usart2en    : 1;  /* Bit 17 */
    uint32_t usart3en    : 1;  /* Bit 18 */
    uint32_t reserved4   : 2;
    uint32_t i2c1en      : 1;  /* Bit 21 */
    uint32_t i2c2en      : 1;  /* Bit 22 */
    uint32_t usben       : 1;  /* Bit 23 */
    uint32_t reserved5   : 3;
    uint32_t bkpen       : 1;  /* Bit 27 */
    uint32_t pwren       : 1;  /* Bit 28 */
    uint32_t reserved6   : 3;
} RCC_APB1ENR_t;

#define ADDR_RCC_APB1ENR ((volatile RCC_APB1ENR_t*)(ADDR_RCC_BASE + RCC_OFFSET_APB1ENR))

/* RCC_APB2ENR */
typedef struct
{
    uint32_t afioen      : 1;  /* Bit 0 */
    uint32_t reserved1   : 1;
    uint32_t iopaen      : 1;  /* Bit 2 */
    uint32_t iopben      : 1;  /* Bit 3 */
    uint32_t iopcen      : 1;  /* Bit 4 */
    uint32_t iopden      : 1;  /* Bit 5 */
    uint32_t iopeen      : 1;  /* Bit 6: not bonded on C8 package */
    uint32_t reserved2   : 2;
    uint32_t adc1en      : 1;  /* Bit 9 */
    uint32_t adc2en      : 1;  /* Bit 10 */
    uint32_t tim1en      : 1;  /* Bit 11 */
    uint32_t spi1en      : 1;  /* Bit 12 */
    uint32_t reserved3   : 1;
    uint32_t usart1en    : 1;  /* Bit 14 */
    uint32_t reserved4   : 17;
} RCC_APB2ENR_t;

#define ADDR_RCC_APB2ENR ((volatile RCC_APB2ENR_t*)(ADDR_RCC_BASE + RCC_OFFSET_APB2ENR))


/********************************** Library for GPIO **********************************/
#define ADDR_GPIOA_BASE     0x40010800UL
#define ADDR_GPIOB_BASE     0x40010C00UL
#define ADDR_GPIOC_BASE     0x40011000UL
#define ADDR_GPIOD_BASE     0x40011400UL

#define GPIO_OFFSET_CRL     0x00UL
#define GPIO_OFFSET_CRH     0x04UL
#define GPIO_OFFSET_IDR     0x08UL
#define GPIO_OFFSET_ODR     0x0CUL
#define GPIO_OFFSET_BSRR    0x10UL
#define GPIO_OFFSET_BRR     0x14UL
#define GPIO_OFFSET_LCKR    0x18UL

/* Cada pin usa 4 bits: MODE[1:0] + CNF[1:0].
 * NOTA: estas vistas bit-field se conservan por compatibilidad/estudio.
 * Para escribir GPIO se recomienda usar las macros REG32/GPIO_PIN_* de abajo. */
typedef struct
{
    uint32_t mode0 : 2; uint32_t cnf0 : 2;
    uint32_t mode1 : 2; uint32_t cnf1 : 2;
    uint32_t mode2 : 2; uint32_t cnf2 : 2;
    uint32_t mode3 : 2; uint32_t cnf3 : 2;
    uint32_t mode4 : 2; uint32_t cnf4 : 2;
    uint32_t mode5 : 2; uint32_t cnf5 : 2;
    uint32_t mode6 : 2; uint32_t cnf6 : 2;
    uint32_t mode7 : 2; uint32_t cnf7 : 2;
} GPIOx_CRL_t;

typedef struct
{
    uint32_t mode8  : 2; uint32_t cnf8  : 2;
    uint32_t mode9  : 2; uint32_t cnf9  : 2;
    uint32_t mode10 : 2; uint32_t cnf10 : 2;
    uint32_t mode11 : 2; uint32_t cnf11 : 2;
    uint32_t mode12 : 2; uint32_t cnf12 : 2;
    uint32_t mode13 : 2; uint32_t cnf13 : 2;
    uint32_t mode14 : 2; uint32_t cnf14 : 2;
    uint32_t mode15 : 2; uint32_t cnf15 : 2;
} GPIOx_CRH_t;

typedef struct
{
    uint32_t idr0:1; uint32_t idr1:1; uint32_t idr2:1; uint32_t idr3:1;
    uint32_t idr4:1; uint32_t idr5:1; uint32_t idr6:1; uint32_t idr7:1;
    uint32_t idr8:1; uint32_t idr9:1; uint32_t idr10:1; uint32_t idr11:1;
    uint32_t idr12:1; uint32_t idr13:1; uint32_t idr14:1; uint32_t idr15:1;
    uint32_t reserved:16;
} GPIOx_IDR_t;

typedef struct
{
    uint32_t odr0:1; uint32_t odr1:1; uint32_t odr2:1; uint32_t odr3:1;
    uint32_t odr4:1; uint32_t odr5:1; uint32_t odr6:1; uint32_t odr7:1;
    uint32_t odr8:1; uint32_t odr9:1; uint32_t odr10:1; uint32_t odr11:1;
    uint32_t odr12:1; uint32_t odr13:1; uint32_t odr14:1; uint32_t odr15:1;
    uint32_t reserved:16;
} GPIOx_ODR_t;

#define ADDR_GPIOA_CRL ((volatile GPIOx_CRL_t*)(ADDR_GPIOA_BASE + GPIO_OFFSET_CRL))
#define ADDR_GPIOB_CRL ((volatile GPIOx_CRL_t*)(ADDR_GPIOB_BASE + GPIO_OFFSET_CRL))
#define ADDR_GPIOC_CRL ((volatile GPIOx_CRL_t*)(ADDR_GPIOC_BASE + GPIO_OFFSET_CRL))
#define ADDR_GPIOD_CRL ((volatile GPIOx_CRL_t*)(ADDR_GPIOD_BASE + GPIO_OFFSET_CRL))

#define ADDR_GPIOA_CRH ((volatile GPIOx_CRH_t*)(ADDR_GPIOA_BASE + GPIO_OFFSET_CRH))
#define ADDR_GPIOB_CRH ((volatile GPIOx_CRH_t*)(ADDR_GPIOB_BASE + GPIO_OFFSET_CRH))
#define ADDR_GPIOC_CRH ((volatile GPIOx_CRH_t*)(ADDR_GPIOC_BASE + GPIO_OFFSET_CRH))
#define ADDR_GPIOD_CRH ((volatile GPIOx_CRH_t*)(ADDR_GPIOD_BASE + GPIO_OFFSET_CRH))

#define ADDR_GPIOA_IDR ((volatile GPIOx_IDR_t*)(ADDR_GPIOA_BASE + GPIO_OFFSET_IDR))
#define ADDR_GPIOB_IDR ((volatile GPIOx_IDR_t*)(ADDR_GPIOB_BASE + GPIO_OFFSET_IDR))
#define ADDR_GPIOC_IDR ((volatile GPIOx_IDR_t*)(ADDR_GPIOC_BASE + GPIO_OFFSET_IDR))
#define ADDR_GPIOD_IDR ((volatile GPIOx_IDR_t*)(ADDR_GPIOD_BASE + GPIO_OFFSET_IDR))

#define ADDR_GPIOA_ODR ((volatile GPIOx_ODR_t*)(ADDR_GPIOA_BASE + GPIO_OFFSET_ODR))
#define ADDR_GPIOB_ODR ((volatile GPIOx_ODR_t*)(ADDR_GPIOB_BASE + GPIO_OFFSET_ODR))
#define ADDR_GPIOC_ODR ((volatile GPIOx_ODR_t*)(ADDR_GPIOC_BASE + GPIO_OFFSET_ODR))
#define ADDR_GPIOD_ODR ((volatile GPIOx_ODR_t*)(ADDR_GPIOD_BASE + GPIO_OFFSET_ODR))





/********************************** Library for ADC **********************************/
#define ADDR_ADC1_BASE      0x40012400UL
#define ADDR_ADC2_BASE      0x40012800UL

#define ADC_OFFSET_SR       0x00UL
#define ADC_OFFSET_CR1      0x04UL
#define ADC_OFFSET_CR2      0x08UL
#define ADC_OFFSET_SMPR1    0x0CUL
#define ADC_OFFSET_SMPR2    0x10UL
#define ADC_OFFSET_SQR1     0x2CUL
#define ADC_OFFSET_SQR2     0x30UL
#define ADC_OFFSET_SQR3     0x34UL
#define ADC_OFFSET_DR       0x4CUL

typedef struct
{
    uint32_t awd      : 1;
    uint32_t eoc      : 1;
    uint32_t jeoc     : 1;
    uint32_t jstrt    : 1;
    uint32_t strt     : 1;
    uint32_t reserved : 27;
} ADC_SR_t;

typedef struct
{
    uint32_t awdch     : 5;
    uint32_t eocie     : 1;
    uint32_t awdie     : 1;
    uint32_t jeocie    : 1;
    uint32_t scan      : 1;
    uint32_t awdsgl    : 1;
    uint32_t jauto     : 1;
    uint32_t discen    : 1;
    uint32_t jdiscen   : 1;
    uint32_t discnum   : 3;
    uint32_t dualmod   : 4;
    uint32_t reserved1 : 2;
    uint32_t jawden    : 1;
    uint32_t awden     : 1;
    uint32_t reserved2 : 8;
} ADC_CR1_t;

typedef struct
{
    uint32_t adon      : 1;
    uint32_t cont      : 1;
    uint32_t cal       : 1;
    uint32_t rstcal    : 1;
    uint32_t reserved1 : 4;
    uint32_t dma       : 1;
    uint32_t reserved2 : 2;
    uint32_t align     : 1;
    uint32_t jextsel   : 3;
    uint32_t jexttrig  : 1;
    uint32_t reserved3 : 1;
    uint32_t extsel    : 3;
    uint32_t exttrig   : 1;
    uint32_t jswstart  : 1;
    uint32_t swstart   : 1;
    uint32_t tsvrefe   : 1;
    uint32_t reserved4 : 8;
} ADC_CR2_t;

typedef struct
{
    uint32_t sq13     : 5;
    uint32_t sq14     : 5;
    uint32_t sq15     : 5;
    uint32_t sq16     : 5;
    uint32_t l        : 4;
    uint32_t reserved : 8;
} ADC_SQR1_t;

typedef struct
{
    uint32_t sq1      : 5;
    uint32_t sq2      : 5;
    uint32_t sq3      : 5;
    uint32_t sq4      : 5;
    uint32_t sq5      : 5;
    uint32_t sq6      : 5;
    uint32_t reserved : 2;
} ADC_SQR3_t;

typedef struct
{
    uint32_t data     : 16;
    uint32_t reserved : 16;
} ADC_DR_t;

#define ADDR_ADC1_SR   ((volatile ADC_SR_t*)(ADDR_ADC1_BASE + ADC_OFFSET_SR))
#define ADDR_ADC2_SR   ((volatile ADC_SR_t*)(ADDR_ADC2_BASE + ADC_OFFSET_SR))
#define ADDR_ADC1_CR1  ((volatile ADC_CR1_t*)(ADDR_ADC1_BASE + ADC_OFFSET_CR1))
#define ADDR_ADC2_CR1  ((volatile ADC_CR1_t*)(ADDR_ADC2_BASE + ADC_OFFSET_CR1))
#define ADDR_ADC1_CR2  ((volatile ADC_CR2_t*)(ADDR_ADC1_BASE + ADC_OFFSET_CR2))
#define ADDR_ADC2_CR2  ((volatile ADC_CR2_t*)(ADDR_ADC2_BASE + ADC_OFFSET_CR2))
#define ADDR_ADC1_SQR1 ((volatile ADC_SQR1_t*)(ADDR_ADC1_BASE + ADC_OFFSET_SQR1))
#define ADDR_ADC2_SQR1 ((volatile ADC_SQR1_t*)(ADDR_ADC2_BASE + ADC_OFFSET_SQR1))
#define ADDR_ADC1_SQR3 ((volatile ADC_SQR3_t*)(ADDR_ADC1_BASE + ADC_OFFSET_SQR3))
#define ADDR_ADC2_SQR3 ((volatile ADC_SQR3_t*)(ADDR_ADC2_BASE + ADC_OFFSET_SQR3))
#define ADDR_ADC1_DR   ((volatile ADC_DR_t*)(ADDR_ADC1_BASE + ADC_OFFSET_DR))
#define ADDR_ADC2_DR   ((volatile ADC_DR_t*)(ADDR_ADC2_BASE + ADC_OFFSET_DR))


/********************************** Library for timers **********************************/
#define ADDR_TIM3_BASE      0x40000400UL
#define ADDR_TIM4_BASE      0x40000800UL

#define TIM_OFFSET_CR1      0x00UL
#define TIM_OFFSET_CR2      0x04UL
#define TIM_OFFSET_DIER     0x0CUL
#define TIM_OFFSET_SR       0x10UL
#define TIM_OFFSET_EGR      0x14UL
#define TIM_OFFSET_CCMR1    0x18UL
#define TIM_OFFSET_CCER     0x20UL
#define TIM_OFFSET_PSC      0x28UL
#define TIM_OFFSET_ARR      0x2CUL
#define TIM_OFFSET_CCR1     0x34UL

typedef struct
{
    uint32_t cen:1; uint32_t udis:1; uint32_t urs:1; uint32_t opm:1;
    uint32_t dir:1; uint32_t cms:2; uint32_t arpe:1; uint32_t ckd:2;
    uint32_t reserved:22;
} TIM_CR1_t;

typedef struct
{
    uint32_t reserved1:3;
    uint32_t ccds:1;
    uint32_t mms:3;
    uint32_t ti1s:1;
    uint32_t reserved2:24;
} TIM_CR2_t;

typedef struct
{
    uint32_t uie:1; uint32_t cc1ie:1; uint32_t cc2ie:1; uint32_t cc3ie:1;
    uint32_t cc4ie:1; uint32_t reserved1:1; uint32_t tie:1; uint32_t reserved2:1;
    uint32_t ude:1; uint32_t cc1de:1; uint32_t cc2de:1; uint32_t cc3de:1;
    uint32_t cc4de:1; uint32_t reserved3:1; uint32_t tde:1; uint32_t reserved4:17;
} TIM_DIER_t;

typedef struct
{
    uint32_t uif:1; uint32_t cc1if:1; uint32_t cc2if:1; uint32_t cc3if:1;
    uint32_t cc4if:1; uint32_t reserved1:1; uint32_t tif:1; uint32_t reserved2:2;
    uint32_t cc1of:1; uint32_t cc2of:1; uint32_t cc3of:1; uint32_t cc4of:1;
    uint32_t reserved3:19;
} TIM_SR_t;

typedef struct
{
    uint32_t ug:1; uint32_t cc1g:1; uint32_t cc2g:1; uint32_t cc3g:1;
    uint32_t cc4g:1; uint32_t reserved1:1; uint32_t tg:1; uint32_t reserved2:25;
} TIM_EGR_t;

typedef struct
{
    union {
        struct {
            uint32_t cc1s:2; uint32_t oc1fe:1; uint32_t oc1pe:1;
            uint32_t oc1m:3; uint32_t oc1ce:1;
            uint32_t cc2s:2; uint32_t oc2fe:1; uint32_t oc2pe:1;
            uint32_t oc2m:3; uint32_t oc2ce:1;
        };
        struct {
            uint32_t :2; uint32_t ic1psc:2; uint32_t ic1f:4;
            uint32_t :2; uint32_t ic2psc:2; uint32_t ic2f:4;
        };
    };
    uint32_t reserved:16;
} TIM_CCMR1_t;

typedef struct
{
    uint32_t cc1e:1; uint32_t cc1p:1; uint32_t reserved1:2;
    uint32_t cc2e:1; uint32_t cc2p:1; uint32_t reserved2:2;
    uint32_t cc3e:1; uint32_t cc3p:1; uint32_t reserved3:2;
    uint32_t cc4e:1; uint32_t cc4p:1; uint32_t reserved4:18;
} TIM_CCER_t;

typedef struct { uint32_t psc:16; uint32_t reserved:16; } TIM_PSC_t;
typedef struct { uint32_t arr:16; uint32_t reserved:16; } TIM_ARR_t;
typedef union  { struct { uint32_t ccr1:16; uint32_t reserved:16; }; uint32_t reg; } TIM_CCR1_t;

#define ADDR_TIM3_CR1   ((volatile TIM_CR1_t*)(ADDR_TIM3_BASE + TIM_OFFSET_CR1))
#define ADDR_TIM4_CR1   ((volatile TIM_CR1_t*)(ADDR_TIM4_BASE + TIM_OFFSET_CR1))
#define ADDR_TIM3_CR2   ((volatile TIM_CR2_t*)(ADDR_TIM3_BASE + TIM_OFFSET_CR2))
#define ADDR_TIM4_CR2   ((volatile TIM_CR2_t*)(ADDR_TIM4_BASE + TIM_OFFSET_CR2))
#define ADDR_TIM3_DIER  ((volatile TIM_DIER_t*)(ADDR_TIM3_BASE + TIM_OFFSET_DIER))
#define ADDR_TIM4_DIER  ((volatile TIM_DIER_t*)(ADDR_TIM4_BASE + TIM_OFFSET_DIER))
#define ADDR_TIM3_SR    ((volatile TIM_SR_t*)(ADDR_TIM3_BASE + TIM_OFFSET_SR))
#define ADDR_TIM4_SR    ((volatile TIM_SR_t*)(ADDR_TIM4_BASE + TIM_OFFSET_SR))
#define ADDR_TIM3_EGR   ((volatile TIM_EGR_t*)(ADDR_TIM3_BASE + TIM_OFFSET_EGR))
#define ADDR_TIM4_EGR   ((volatile TIM_EGR_t*)(ADDR_TIM4_BASE + TIM_OFFSET_EGR))
#define ADDR_TIM3_CCMR1 ((volatile TIM_CCMR1_t*)(ADDR_TIM3_BASE + TIM_OFFSET_CCMR1))
#define ADDR_TIM4_CCMR1 ((volatile TIM_CCMR1_t*)(ADDR_TIM4_BASE + TIM_OFFSET_CCMR1))
#define ADDR_TIM3_CCER  ((volatile TIM_CCER_t*)(ADDR_TIM3_BASE + TIM_OFFSET_CCER))
#define ADDR_TIM4_CCER  ((volatile TIM_CCER_t*)(ADDR_TIM4_BASE + TIM_OFFSET_CCER))
#define ADDR_TIM3_PSC   ((volatile TIM_PSC_t*)(ADDR_TIM3_BASE + TIM_OFFSET_PSC))
#define ADDR_TIM4_PSC   ((volatile TIM_PSC_t*)(ADDR_TIM4_BASE + TIM_OFFSET_PSC))
#define ADDR_TIM3_ARR   ((volatile TIM_ARR_t*)(ADDR_TIM3_BASE + TIM_OFFSET_ARR))
#define ADDR_TIM4_ARR   ((volatile TIM_ARR_t*)(ADDR_TIM4_BASE + TIM_OFFSET_ARR))
#define ADDR_TIM3_CCR1  ((volatile TIM_CCR1_t*)(ADDR_TIM3_BASE + TIM_OFFSET_CCR1))
#define ADDR_TIM4_CCR1  ((volatile TIM_CCR1_t*)(ADDR_TIM4_BASE + TIM_OFFSET_CCR1))


/**************************************** NVIC ****************************************/
#define ADDR_NVIC_BASE      0xE000E000UL
#define NVIC_OFFSET_ISER0   0x100UL
#define NVIC_OFFSET_ISER1   0x104UL
#define NVIC_OFFSET_IPR7    0x41CUL

/* STM32F103 medium-density IRQ0..31 */
typedef struct
{
    uint32_t wwdg:1;          /* 0  */
    uint32_t pvd:1;           /* 1  */
    uint32_t tamper:1;        /* 2  */
    uint32_t rtc:1;           /* 3  */
    uint32_t flash:1;         /* 4  */
    uint32_t rcc:1;           /* 5  */
    uint32_t exti0:1;         /* 6  */
    uint32_t exti1:1;         /* 7  */
    uint32_t exti2:1;         /* 8  */
    uint32_t exti3:1;         /* 9  */
    uint32_t exti4:1;         /* 10 */
    uint32_t dma1_ch1:1;      /* 11 */
    uint32_t dma1_ch2:1;      /* 12 */
    uint32_t dma1_ch3:1;      /* 13 */
    uint32_t dma1_ch4:1;      /* 14 */
    uint32_t dma1_ch5:1;      /* 15 */
    uint32_t dma1_ch6:1;      /* 16 */
    uint32_t dma1_ch7:1;      /* 17 */
    uint32_t adc1_2:1;        /* 18 */
    uint32_t usb_hp_can_tx:1; /* 19 */
    uint32_t usb_lp_can_rx0:1;/* 20 */
    uint32_t can_rx1:1;       /* 21 */
    uint32_t can_sce:1;       /* 22 */
    uint32_t exti9_5:1;       /* 23 */
    uint32_t tim1_brk:1;      /* 24 */
    uint32_t tim1_up:1;       /* 25 */
    uint32_t tim1_trg_com:1;  /* 26 */
    uint32_t tim1_cc:1;       /* 27 */
    uint32_t tim2:1;          /* 28 */
    uint32_t tim3:1;          /* 29 */
    uint32_t tim4:1;          /* 30 */
    uint32_t i2c1_ev:1;       /* 31 */
} NVIC_ISER0_t;

typedef struct
{
    uint32_t i2c1_er:1;       /* IRQ32 */
    uint32_t i2c2_ev:1;       /* IRQ33 */
    uint32_t i2c2_er:1;       /* IRQ34 */
    uint32_t spi1:1;          /* IRQ35 */
    uint32_t spi2:1;          /* IRQ36 */
    uint32_t usart1:1;        /* IRQ37 */
    uint32_t usart2:1;        /* IRQ38 */
    uint32_t usart3:1;        /* IRQ39 */
    uint32_t exti15_10:1;     /* IRQ40 */
    uint32_t rtc_alarm:1;     /* IRQ41 */
    uint32_t usb_wakeup:1;    /* IRQ42 */
    uint32_t reserved:21;
} NVIC_ISER1_t;

typedef struct
{
    uint32_t tim2_reserved:4; uint32_t tim2_priority:4;
    uint32_t tim3_reserved:4; uint32_t tim3_priority:4;
    uint32_t tim4_reserved:4; uint32_t tim4_priority:4;
    uint32_t i2c1_ev_reserved:4; uint32_t i2c1_ev_priority:4;
} NVIC_IPR7_t;

#define ADDR_NVIC_ISER0 ((volatile NVIC_ISER0_t*)(ADDR_NVIC_BASE + NVIC_OFFSET_ISER0))
#define ADDR_NVIC_ISER1 ((volatile NVIC_ISER1_t*)(ADDR_NVIC_BASE + NVIC_OFFSET_ISER1))
#define ADDR_NVIC_IPR7  ((volatile NVIC_IPR7_t*)(ADDR_NVIC_BASE + NVIC_OFFSET_IPR7))


/**************************************** DMA1 ****************************************/
/*
 * STM32F103 usa CANALES DMA, no STREAMS como STM32F407.
 * DMA1 dispone de 7 canales.
 */
#define ADDR_DMA1_BASE      0x40020000UL
#define NUM_DMA_CHANNELS    7U

typedef union
{
    struct {
        uint32_t gif1:1; uint32_t tcif1:1; uint32_t htif1:1; uint32_t teif1:1;
        uint32_t gif2:1; uint32_t tcif2:1; uint32_t htif2:1; uint32_t teif2:1;
        uint32_t gif3:1; uint32_t tcif3:1; uint32_t htif3:1; uint32_t teif3:1;
        uint32_t gif4:1; uint32_t tcif4:1; uint32_t htif4:1; uint32_t teif4:1;
        uint32_t gif5:1; uint32_t tcif5:1; uint32_t htif5:1; uint32_t teif5:1;
        uint32_t gif6:1; uint32_t tcif6:1; uint32_t htif6:1; uint32_t teif6:1;
        uint32_t gif7:1; uint32_t tcif7:1; uint32_t htif7:1; uint32_t teif7:1;
        uint32_t reserved:4;
    } bit;
    uint32_t reg;
} DMA_ISR_REG_t;

typedef union
{
    struct {
        uint32_t cgif1:1; uint32_t ctcif1:1; uint32_t chtif1:1; uint32_t cteif1:1;
        uint32_t cgif2:1; uint32_t ctcif2:1; uint32_t chtif2:1; uint32_t cteif2:1;
        uint32_t cgif3:1; uint32_t ctcif3:1; uint32_t chtif3:1; uint32_t cteif3:1;
        uint32_t cgif4:1; uint32_t ctcif4:1; uint32_t chtif4:1; uint32_t cteif4:1;
        uint32_t cgif5:1; uint32_t ctcif5:1; uint32_t chtif5:1; uint32_t cteif5:1;
        uint32_t cgif6:1; uint32_t ctcif6:1; uint32_t chtif6:1; uint32_t cteif6:1;
        uint32_t cgif7:1; uint32_t ctcif7:1; uint32_t chtif7:1; uint32_t cteif7:1;
        uint32_t reserved:4;
    } bit;
    uint32_t reg;
} DMA_IFCR_REG_t;

typedef union
{
    struct {
        uint32_t en:1;
        uint32_t tcie:1;
        uint32_t htie:1;
        uint32_t teie:1;
        uint32_t dir:1;
        uint32_t circ:1;
        uint32_t pinc:1;
        uint32_t minc:1;
        uint32_t psize:2;
        uint32_t msize:2;
        uint32_t pl:2;
        uint32_t mem2mem:1;
        uint32_t reserved:17;
    } bit;
    uint32_t reg;
} DMA_CCR_REG_t;

typedef struct
{
    volatile DMA_CCR_REG_t CCR;  /* +0x00 */
    volatile uint32_t CNDTR;      /* +0x04 */
    volatile uint32_t CPAR;       /* +0x08 */
    volatile uint32_t CMAR;       /* +0x0C */
    uint32_t RESERVED;            /* stride total 0x14 */
} DMA_Channel_TypeDef;

typedef struct
{
    volatile DMA_ISR_REG_t ISR;   /* +0x00 */
    volatile DMA_IFCR_REG_t IFCR; /* +0x04 */
    DMA_Channel_TypeDef CH[NUM_DMA_CHANNELS]; /* CH[0] = Channel 1 */
} DMA_TypeDef;

#define DMA1 ((volatile DMA_TypeDef*)(ADDR_DMA1_BASE))

/* Comprobaciones de tamanos esperados de bloques de registros. */
_Static_assert(sizeof(GPIOx_CRL_t) == 4U, "GPIOx_CRL_t debe ocupar 32 bits");
_Static_assert(sizeof(GPIOx_CRH_t) == 4U, "GPIOx_CRH_t debe ocupar 32 bits");
_Static_assert(sizeof(GPIOx_IDR_t) == 4U, "GPIOx_IDR_t debe ocupar 32 bits");
_Static_assert(sizeof(GPIOx_ODR_t) == 4U, "GPIOx_ODR_t debe ocupar 32 bits");
_Static_assert(sizeof(DMA_Channel_TypeDef) == 0x14U, "Stride DMA channel incorrecto");


/**************************************** USART ****************************************/
#define ADDR_USART1_BASE    0x40013800UL
#define ADDR_USART2_BASE    0x40004400UL
#define ADDR_USART3_BASE    0x40004800UL

#define USART_OFFSET_SR     0x00UL
#define USART_OFFSET_DR     0x04UL
#define USART_OFFSET_BRR    0x08UL
#define USART_OFFSET_CR1    0x0CUL

typedef struct
{
    uint32_t PE:1; uint32_t FE:1; uint32_t NE:1; uint32_t ORE:1;
    uint32_t IDLE:1; uint32_t RXNE:1; uint32_t TC:1; uint32_t TXE:1;
    uint32_t LBD:1; uint32_t CTS:1; uint32_t reserved:22;
} USART_SR_t;

typedef struct { uint32_t DR:9; uint32_t reserved:23; } USART_DR_t;

typedef struct
{
    uint32_t DIV_Fraction:4;
    uint32_t DIV_Mantissa:12;
    uint32_t reserved:16;
} USART_BRR_t;

typedef struct
{
    uint32_t SBK:1; uint32_t RWU:1; uint32_t RE:1; uint32_t TE:1;
    uint32_t IDLEIE:1; uint32_t RXNEIE:1; uint32_t TCIE:1; uint32_t TXEIE:1;
    uint32_t PEIE:1; uint32_t PS:1; uint32_t PCE:1; uint32_t WAKE:1;
    uint32_t M:1; uint32_t UE:1; uint32_t reserved:18;
} USART_CR1_t;

#define ADDR_USART1_SR  ((volatile USART_SR_t*)(ADDR_USART1_BASE + USART_OFFSET_SR))
#define ADDR_USART2_SR  ((volatile USART_SR_t*)(ADDR_USART2_BASE + USART_OFFSET_SR))
#define ADDR_USART3_SR  ((volatile USART_SR_t*)(ADDR_USART3_BASE + USART_OFFSET_SR))
#define ADDR_USART1_DR  ((volatile USART_DR_t*)(ADDR_USART1_BASE + USART_OFFSET_DR))
#define ADDR_USART2_DR  ((volatile USART_DR_t*)(ADDR_USART2_BASE + USART_OFFSET_DR))
#define ADDR_USART3_DR  ((volatile USART_DR_t*)(ADDR_USART3_BASE + USART_OFFSET_DR))
#define ADDR_USART1_BRR ((volatile USART_BRR_t*)(ADDR_USART1_BASE + USART_OFFSET_BRR))
#define ADDR_USART2_BRR ((volatile USART_BRR_t*)(ADDR_USART2_BASE + USART_OFFSET_BRR))
#define ADDR_USART3_BRR ((volatile USART_BRR_t*)(ADDR_USART3_BASE + USART_OFFSET_BRR))
#define ADDR_USART1_CR1 ((volatile USART_CR1_t*)(ADDR_USART1_BASE + USART_OFFSET_CR1))
#define ADDR_USART2_CR1 ((volatile USART_CR1_t*)(ADDR_USART2_BASE + USART_OFFSET_CR1))
#define ADDR_USART3_CR1 ((volatile USART_CR1_t*)(ADDR_USART3_BASE + USART_OFFSET_CR1))


/**************************************** EXTI + AFIO ****************************************/
#define ADDR_EXTI_BASE      0x40010400UL
#define EXTI_OFFSET_IMR     0x00UL
#define EXTI_OFFSET_RTSR    0x08UL
#define EXTI_OFFSET_FTSR    0x0CUL
#define EXTI_OFFSET_PR      0x14UL

typedef struct
{
    uint32_t mr0:1; uint32_t mr1:1; uint32_t mr2:1; uint32_t mr3:1;
    uint32_t mr4:1; uint32_t mr5:1; uint32_t mr6:1; uint32_t mr7:1;
    uint32_t mr8:1; uint32_t mr9:1; uint32_t mr10:1; uint32_t mr11:1;
    uint32_t mr12:1; uint32_t mr13:1; uint32_t mr14:1; uint32_t mr15:1;
    uint32_t mr16:1; uint32_t mr17:1; uint32_t mr18:1; uint32_t reserved:13;
} EXTI_IMR_t;

typedef struct
{
    uint32_t tr0:1; uint32_t tr1:1; uint32_t tr2:1; uint32_t tr3:1;
    uint32_t tr4:1; uint32_t tr5:1; uint32_t tr6:1; uint32_t tr7:1;
    uint32_t tr8:1; uint32_t tr9:1; uint32_t tr10:1; uint32_t tr11:1;
    uint32_t tr12:1; uint32_t tr13:1; uint32_t tr14:1; uint32_t tr15:1;
    uint32_t tr16:1; uint32_t tr17:1; uint32_t tr18:1; uint32_t reserved:13;
} EXTI_TR_t;

typedef struct
{
    uint32_t pr0:1; uint32_t pr1:1; uint32_t pr2:1; uint32_t pr3:1;
    uint32_t pr4:1; uint32_t pr5:1; uint32_t pr6:1; uint32_t pr7:1;
    uint32_t pr8:1; uint32_t pr9:1; uint32_t pr10:1; uint32_t pr11:1;
    uint32_t pr12:1; uint32_t pr13:1; uint32_t pr14:1; uint32_t pr15:1;
    uint32_t pr16:1; uint32_t pr17:1; uint32_t pr18:1; uint32_t reserved:13;
} EXTI_PR_t;

#define ADDR_EXTI_IMR  ((volatile EXTI_IMR_t*)(ADDR_EXTI_BASE + EXTI_OFFSET_IMR))
#define ADDR_EXTI_RTSR ((volatile EXTI_TR_t*)(ADDR_EXTI_BASE + EXTI_OFFSET_RTSR))
#define ADDR_EXTI_FTSR ((volatile EXTI_TR_t*)(ADDR_EXTI_BASE + EXTI_OFFSET_FTSR))
#define ADDR_EXTI_PR   ((volatile EXTI_PR_t*)(ADDR_EXTI_BASE + EXTI_OFFSET_PR))

/* En STM32F103 se usa AFIO, no SYSCFG */
#define ADDR_AFIO_BASE       0x40010000UL
#define AFIO_OFFSET_EXTICR1  0x08UL
#define AFIO_OFFSET_EXTICR2  0x0CUL
#define AFIO_OFFSET_EXTICR3  0x10UL
#define AFIO_OFFSET_EXTICR4  0x14UL

typedef struct
{
    uint32_t exti0:4; uint32_t exti1:4; uint32_t exti2:4; uint32_t exti3:4;
    uint32_t reserved:16;
} AFIO_EXTICR1_t;

#define ADDR_AFIO_EXTICR1 ((volatile AFIO_EXTICR1_t*)(ADDR_AFIO_BASE + AFIO_OFFSET_EXTICR1))


/*************************************** SysTick ***************************************/
#define ADDR_SYSTICK_BASE    0xE000E010UL
#define STK_OFFSET_CTRL      0x00UL
#define STK_OFFSET_LOAD      0x04UL
#define STK_OFFSET_VAL       0x08UL

typedef struct
{
    uint32_t enable:1;
    uint32_t tickint:1;
    uint32_t clksource:1;
    uint32_t reserved1:13;
    uint32_t countflag:1;
    uint32_t reserved2:15;
} STK_CTRL_t;

typedef struct { uint32_t reload:24;  uint32_t reserved:8; } STK_LOAD_t;
typedef struct { uint32_t current:24; uint32_t reserved:8; } STK_VAL_t;

#define ADDR_STK_CTRL ((volatile STK_CTRL_t*)(ADDR_SYSTICK_BASE + STK_OFFSET_CTRL))
#define ADDR_STK_LOAD ((volatile STK_LOAD_t*)(ADDR_SYSTICK_BASE + STK_OFFSET_LOAD))
#define ADDR_STK_VAL  ((volatile STK_VAL_t*)(ADDR_SYSTICK_BASE + STK_OFFSET_VAL))



#endif /* STM32F103C8_UTEQ_H_ */
