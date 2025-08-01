//**************************** */
// Librerias
//**************************** */
#include <Arduino.h>

// Definir pines de LEDs
#define LED1 2
#define LED2 4
#define LED3 15
#define LED4 18

// Botones
#define BTN1 12
#define BTN2 26

// Variables
int contador = 0;
// Definir estado de los botones siendo false por ser Pulldown
bool estadoBTN1 = false;
bool estadoBTN2 = false;

// Variables para el anti-rebote con millis()
// Long tiene 32 bits
// const es una variable no modiflicabe que ocupa CPU del ESP32

unsigned long tiempoAnteriorBTN1 = 0; //aqui se pueden ver el numero de milisegundos que transcurren desde que el codigo inicio
unsigned long tiempoAnteriorBTN2 = 0; //Usingned long son 32 bits (puede representar números enteros no negativos que van desde 0 hasta aproximadamente 4.29 mil millones.)
const long tiempoEspera = 50;  // Tiempo de espera para anti-rebote 

void setup() {
  // Configurar pines como entradas o salidas
  pinMode(LED1, OUTPUT);
  pinMode(LED2, OUTPUT);
  pinMode(LED3, OUTPUT);
  pinMode(LED4, OUTPUT);

  //Botones son entradas
  pinMode(BTN1, INPUT_PULLDOWN); // da 0 y cuando esta presionado da 1
  pinMode(BTN2, INPUT_PULLDOWN);
}

void loop() {
  // Leer el estado de los botones
  bool btn1 = digitalRead(BTN1) == HIGH;
  bool btn2 = digitalRead(BTN2) == HIGH;

  // Incrementar contador si se presiona el botón 1
  // millis() mide el tiempo en milisegundos
  if (btn1 && !estadoBTN1 && (millis() - tiempoAnteriorBTN1) > tiempoEspera) { //compara el tiempo de espera con el estado anterior del boton para ver si sigue presionado
    contador++; // Incrementa el valor del contador en 1
    // Asegurar de que sea circular
    if (contador > 4) {
      contador = 0; // Reiniciar contador si supera 4
    }
    estadoBTN1 = true;  // Cambiar el estado del botón 1 a presionado/activo
    tiempoAnteriorBTN1 = millis();  // Actualizar el tiempo de la última pulsación
  }

  // Decrementar contador si se presiona el botón 2
  if (btn2 && !estadoBTN2 && (millis() - tiempoAnteriorBTN2) > tiempoEspera) {
    contador--; //Decrementa el valor actual en 1
    if (contador < 0) {
      contador = 4; // Reiniciar contador si es menor que 0
    }
    estadoBTN2 = true;  // Cambiar el estado del botón 2 a presionado
    tiempoAnteriorBTN2 = millis();  // Actualizar el tiempo de la última pulsación en milisegundos
  }

  // Restablecer el estado de los botones cuando ya no se presionan
  if (!btn1) {
    estadoBTN1 = false;
  }
  if (!btn2) {
    estadoBTN2 = false;
  }

  // Apagar todas las LEDs
  digitalWrite(LED1, LOW);
  digitalWrite(LED2, LOW);
  digitalWrite(LED3, LOW);
  digitalWrite(LED4, LOW);

  // Encender los LEDs según el valor del contador
  if (contador == 1) {
    digitalWrite(LED1, HIGH);
  } 
  else if (contador == 2) {
    digitalWrite(LED2, HIGH);
  } 
  else if (contador == 3) {
    digitalWrite(LED3, HIGH);
  } 
  else if (contador == 4) {
    digitalWrite(LED4, HIGH);
  }
}