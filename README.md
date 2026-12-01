# MiniSumoBot UTEQ – Minisumo Controlado con Xbox, STM32 y ESP32

Proyecto Final de Sistemas Embebidos – Universidad Tecnológica de Querétaro (UTEQ) – Periodo Sep-Dic 2026

## Integrantes

- Luis Jair Campuzano Morales
- Samuel Daniel Monroy Hernández
- Jesús Alejandro Velázquez Ortiz

## Descripción general

Minisumobot de dos ruedas controlado de forma manual con un **control de Xbox**. El ESP32 se encarga de la conexión con el control y la placa **STM32F407 (STM32F407G-DISC1)** procesa las órdenes para mover los motores mediante un puente H.

El robot va montado en una carcasa diseñada para el formato minisumo y se alimenta por completo con pilas, por lo que no depende de ningún cable externo.

## Problemática y justificación

El robot sumo es un reto clásico de robótica móvil que integra sensado, control en tiempo real y accionamiento de motores en un solo sistema. Este proyecto permite aplicar los temas de la materia: GPIO, temporizadores con PWM, comunicación UART y programación de un microcontrolador STM32, además de la integración con un segundo microcontrolador (ESP32) para la comunicación inalámbrica con el control.

## Arquitectura del sistema

### Entradas

- Control de Xbox: envía los comandos de movimiento (avanzar, retroceder, girar y detener) por Bluetooth al ESP32.
- ESP32: recibe las órdenes del control y las pasa a la STM32F407.

### Procesamiento

- STM32F407 (STM32F407G-DISC1): interpreta los comandos recibidos y genera las señales PWM y de dirección para los motores.
- ESP32: interfaz inalámbrica con el control de Xbox.

### Salidas

- 2 motores N20 con reductor y ruedas especiales para sumobot.
- Puente H L298 para controlar la velocidad (PWM) y el sentido de giro de los motores.

### Alimentación

- Pilas para las placas (STM32 y ESP32).
- Pilas independientes para los motores.

### Estructura física

- Carcasa para el minisumobot que aloja las placas, el puente H, los motores y las pilas.

## Lógica de control

1. El control de Xbox envía los comandos por Bluetooth al ESP32.
2. El ESP32 transmite la orden a la STM32F407.
3. La STM32F407 ajusta el PWM y la dirección de cada motor a través del puente H L298.
4. El robot avanza, retrocede, gira o se detiene según el comando recibido.

## Plan por etapas

| Etapa | Objetivo |
|-------|----------|
| 1 (real) | Presentación de la propuesta, viabilidad y arquitectura. |
| 2 | Demostración del 75% de los módulos funcionando de forma aislada y 50% de avance en el prototipo físico |
| 3 | Entrega final: funcionamiento al 100%, prototipo completo y revisión del código fuente |

## Estructura del repositorio

```
/
├── README.md
├── presentacion/
│   └── Presentacion_Etapa1_SumoBot.pptx
├── stm32/        (código de la STM32)
├── esp32/        (código del ESP32 para el control de Xbox)
├── Piezas/       (diseños de chasis y tapa)
└── docs/         (reporte PDF, diagramas y costos)

```

## Herramientas

- Microcontroladores: STM32F407G-DISC1 y ESP32
- Entorno de desarrollo: STM32CubeIDE (STM32) y Arduino IDE (ESP32)
- Driver de motores: puente H L298
- Motores: 2 × N20 con ruedas especiales para sumobot
- Control: mando de Xbox
- Lenguaje: C / C++
