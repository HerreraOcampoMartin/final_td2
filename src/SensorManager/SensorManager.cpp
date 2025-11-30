/**
 * @file SensorManager.cpp
 * @brief Implementación de las funciones para gestionar la lectura y conversión de los datos de los sensores.
 */

#include "SensorManager.h"

// -----------------------------------------------------------------------------
// INICIALIZACIÓN
// -----------------------------------------------------------------------------

/**
 * @brief Inicializa los pines de los sensores como entradas.
 *
 * Itera sobre el array \p SENSORES (definido en Config.h) y configura cada pin
 * como una entrada digital o analógica (en este caso, la función \p pinMode()
 * configura el pin para uso general, pero se leerá analógicamente).
 */
void SensorManager_init() {
  // Inicializar los pines de los sensores como INPUT
  for (int i = 0; i < CANTIDAD_SENSORES; i++) {
    pinMode(SENSORES[i], INPUT);
  }
}

// -----------------------------------------------------------------------------
// LÓGICA DE LECTURA Y CONVERSIÓN
// -----------------------------------------------------------------------------

/**
 * @brief Lee los sensores y convierte la lectura a un número decimal.
 *
 * @return El número decimal resultante de la lectura binaria de los sensores.
 */
int SensorManager_readAndConvert() {
  int binario[CANTIDAD_SENSORES];
  int numeroDecimal = 0;

  // 1. Leer sensores y generar bits (0 o 1)
  // ------------------------------------------
  for (int i = 0; i < CANTIDAD_SENSORES; i++) {
    // Realiza la lectura analógica (valor de 0 a 1023 en la mayoría de Arduinos)
    int valor = analogRead(SENSORES[i]);

    // Aplica la lógica de umbral para generar el bit binario:
    // Si el valor analógico es menor que UMBRAL_LUZ, el bit es 0 (oscuro/no luz).
    // Si el valor es igual o mayor, el bit es 1 (luz).
    binario[i] = (valor < UMBRAL_LUZ) ? 0 : 1;
  }

  // 2. Convertir binario a decimal
  // ------------------------------------------
  for (int i = 0; i < CANTIDAD_SENSORES; i++) {
    // Cálculo del peso (posición) del bit:
    // El primer sensor (i=0) corresponde al bit más significativo (MSB),
    // con un peso de $