/**
 * @file main.ino
 * @brief Programa principal del sistema de lectura de sensores LDR.
 *
 * Este archivo contiene las funciones estándar de Arduino (\p setup() y \p loop())
 * y se encarga de coordinar la inicialización de los módulos (sensores y botones)
 * y la lógica de respuesta a los eventos de los botones.
 *
 * La lógica principal se basa en dos acciones controladas por botones:
 * 1. Informar un evento de RESET.
 * 2. Leer los sensores, convertir el valor a decimal y enviarlo por el puerto serial.
 */

#include "Config.h"       // Definiciones de constantes globales
#include "SensorManager.h"  // Funciones para gestionar los sensores
#include "BotonManager.h"  // Funciones para gestionar los botones

// -----------------------------------------------------------------------------
// FUNCIÓN SETUP
// -----------------------------------------------------------------------------

/**
 * @brief Inicializa el sistema de hardware y comunicación.
 *
 * Esta función es llamada una sola vez al inicio del programa.
 * 1. Inicia la comunicación Serial.
 * 2. Llama a las funciones de inicialización de los módulos de Sensores y Botones.
 */
void setup() {
  // 1. Inicializar comunicación serial a 9600 baudios
  Serial.begin(9600);

  // 2. Inicializar pines de los módulos (sensores como INPUT, botones como INPUT_PULLUP)
  SensorManager_init();
  BotonManager_init();

  Serial.println("Sistema iniciado. Presione botón para leer o resetear.");
}

// -----------------------------------------------------------------------------
// FUNCIÓN LOOP
// -----------------------------------------------------------------------------

/**
 * @brief Bucle principal de ejecución del programa.
 *
 * Esta función se ejecuta continuamente y se encarga de:
 * 1. Detectar si el botón de RESET ha sido presionado.
 * 2. Detectar si el botón de LECTURA ha sido presionado, en cuyo caso
 * ejecuta la lógica de lectura y la envía al monitor serial.
 */
void loop() {

  // 1) BOTÓN RESET (opcional, solo informa)
  // La función maneja el debounce internamente y solo devuelve true una vez por pulsación.
  if (BotonManager_isResetPressed()) {
    Serial.println("RESET");
    // Lógica de reseteo real se podría implementar aquí (e.g., resetear contadores, etc.)
  }

  // 2) BOTÓN PARA LEER
  if (BotonManager_isReadPressed()) {
    // Llama al módulo SensorManager para realizar la lectura y conversión.
    int numeroDecimal = SensorManager_readAndConvert();

    // Envía el resultado al puerto serial en un formato fácil de procesar.
    Serial.print("DECIMAL: ");
    Serial.println(numeroDecimal);
  }
}