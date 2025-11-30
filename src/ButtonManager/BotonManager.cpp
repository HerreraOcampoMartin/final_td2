/**
 * @file BotonManager.cpp
 * @brief Implementación de las funciones para gestionar la interacción con los botones.
 *
 * Este archivo contiene la lógica para inicializar los pines de los botones
 * y una función utilitaria para verificar su estado de pulsación,
 * incluyendo un mecanismo básico de anti-rebote (debounce).
 */

// Se utiliza "BotonManager.h" según la estructura de archivos que has proporcionado.
#include "BotonManager.h" 

// -----------------------------------------------------------------------------
// INICIALIZACIÓN
// -----------------------------------------------------------------------------

/**
 * @brief Inicializa los pines de los botones.
 *
 * Configura los pines \p PIN_BOTON_LEER y \p PIN_BOTON_RESET (definidos en Config.h)
 * como entradas con resistencia pull-up interna (\p INPUT_PULLUP), lo que significa
 * que el pin estará en estado HIGH cuando no esté presionado y LOW cuando esté presionado.
 */
void BotonManager_init() {
  // Inicializar los pines de los botones como INPUT_PULLUP
  pinMode(PIN_BOTON_LEER, INPUT_PULLUP);
  pinMode(PIN_BOTON_RESET, INPUT_PULLUP);
}

// -----------------------------------------------------------------------------
// LÓGICA INTERNA DE ANTI-REBOTE (DEBOUNCE)
// -----------------------------------------------------------------------------

/**
 * @brief Función interna para manejar la pulsación y anti-rebote básico.
 *
 * Esta función es bloqueante: si detecta una pulsación (\p LOW), espera activamente
 * a que el botón sea liberado (\p HIGH) antes de aplicar un retardo final.
 * Esto asegura que cada pulsación sea contada solo una vez.
 *
 * @param pin El pin digital del botón a revisar.
 * @return \p true si el botón fue presionado (LOW) y se esperó a su liberación.
 * @return \p false si el botón no está siendo presionado actualmente (HIGH).
 */
bool checkBotonPress(int pin) {
  // Verificar si el botón está presionado (LOW, debido a INPUT_PULLUP)
  if (digitalRead(pin) == LOW) {
    // Espera activa (bloqueante) hasta que el botón sea liberado (HIGH).
    // Esto previene la doble detección mientras el usuario mantiene pulsado.
    while (digitalRead(pin) == LOW);
    
    // Pequeño retardo (delay) después de la liberación para manejar el anti-rebote físico.
    delay(BOTON_DELAY_MS);
    return true;
  }
  return false;
}

// -----------------------------------------------------------------------------
// FUNCIONES PÚBLICAS DE CONSULTA
// -----------------------------------------------------------------------------

/**
 * @brief Revisa si el botón de Lectura ha sido presionado.
 *
 * Utiliza la función interna \p checkBotonPress() con el pin de lectura.
 *
 * @return \p true si se detectó una pulsación en el botón de lectura.
 */
bool BotonManager_isReadPressed() {
  return checkBotonPress(PIN_BOTON_LEER);
}

/**
 * @brief Revisa si el botón de Reset ha sido presionado.
 *
 * Utiliza la función interna \p checkBotonPress() con el pin de reset.
 *
 * @return \p true si se detectó una pulsación en el botón de reset.
 */
bool BotonManager_isResetPressed() {
  return checkBotonPress(PIN_BOTON_RESET);
}