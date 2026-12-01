
#include <Bluepad32.h>

#define LED_AZUL 2

// Pines UART2
#define UART_TX 17
#define UART_RX 16

#define VELOCIDAD_UART 115200

ControllerPtr control = nullptr;

// ----------------------------------------------------
// Cuando se conecta el control
// ----------------------------------------------------
void onConnectedController(ControllerPtr ctl)
{
  control = ctl;

  digitalWrite(LED_AZUL, HIGH);

  Serial.println("Control conectado");
}

// ----------------------------------------------------
// Cuando se desconecta el control
// ----------------------------------------------------
void onDisconnectedController(ControllerPtr ctl)
{
  if(control == ctl)
  {
    control = nullptr;
  }

  digitalWrite(LED_AZUL, LOW);

  Serial.println("Control desconectado");
}

// ----------------------------------------------------
// SETUP
// ----------------------------------------------------
void setup()
{
  Serial.begin(115200);

  // Configuracion UART2
  Serial2.begin(VELOCIDAD_UART, SERIAL_8N1, UART_RX, UART_TX);

  pinMode(LED_AZUL, OUTPUT);
  digitalWrite(LED_AZUL, LOW);

  BP32.setup(&onConnectedController, &onDisconnectedController);

  Serial.println("Esperando control...");
}

// ----------------------------------------------------
// LOOP
// ----------------------------------------------------
void loop()
{
  BP32.update();

  int motorIzq = 0;
  int motorDer = 0;

  // Comprobar conexion
  if(control != nullptr && control->isConnected())
  {
    // Leer gatillos
    motorIzq = control->brake();      // LT
    motorDer = control->throttle();   // RT

    // Boton B = PARO
    if(control->b())
    {
      motorIzq = 0;
      motorDer = 0;
    }
  }

  // --------------------------------------------------
  // TRANSMISION UART AL STM32
  // Formato: motorIzq,motorDer\n
  // --------------------------------------------------

  Serial2.print(motorIzq);
  Serial2.print(",");
  Serial2.println(motorDer);

  // --------------------------------------------------
  // MONITOR SERIAL
  // --------------------------------------------------

  Serial.print("Izquierdo: ");
  Serial.print(motorIzq);

  Serial.print(" | Derecho: ");
  Serial.println(motorDer);

  delay(20);
}

