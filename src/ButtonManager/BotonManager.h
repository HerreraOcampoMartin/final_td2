/**
 * @file BotonManager.h
 * @brief Interfaz para gestionar la lectura y el estado de los botones.
 *
 * Este archivo define las funciones públicas necesarias para inicializar los
 * pines de los botones y para consultar si han sido presionados.
 *
 * Las funciones de consulta (\p is...Pressed) implementan un mecanismo de
 * anti-rebote básico al esperar la liberación del botón, haciendo que la
 * lógica en \p loop() sea limpia.
 *
 * Se basa en las definiciones de pines y tiempos proporcionadas en @ref Config.h.
 */

#ifndef BOTON_MANAGER_H
#define BOTON_MANAGER_H

#include <Arduino.h>
#include "Config.h" // Incluye PIN_BOTON_LEER, PIN_BOTON_RESET y BOTON_DELAY_MS

// -----------------------------------------------------------------------------
// FUNCIONES PÚBLICAS
// -----------------------------------------------------------------------------

/**
 * @brief Inicializa los pines de los botones.
 *
 * Configura los pines \p PIN_BOTON_LEER y \p PIN_BOTON_RESET (definidos en Config.h)
 * como entradas con resistencia pull-up interna (\p INPUT_PULLUP).
 * Se debe llamar una vez en la función \p setup().
 */
void BotonManager_init();

/**
 * @brief Revisa si el botón de Lectura ha sido presionado.
 *
 * Detecta una pulsación (transición de HIGH a LOW) y bloquea temporalmente
 * la ejecución mientras el botón está presionado, añadiendo un retardo de
 * anti-rebote (\p BOTON_DELAY_MS) después de la liberación.
 *
 * @return \p true si el botón de Lectura fue presionado y liberado. \p false en caso contrario.
 */
bool BotonManager_isReadPressed();

/**
 * @brief Revisa si el botón de Reset ha sido presionado.
 *
 * Detecta una pulsación (transición de HIGH a LOW) y bloquea temporalmente
 * la ejecución mientras el botón está presionado, añadiendo un retardo de
 * anti-rebote (\p BOTON_DELAY_MS) después de la liberación.
 *
 * @return \p true si el botón de Reset fue presionado y liberado. \p false en caso contrario.
 */
bool BotonManager_isResetPressed();

#endif // BOTON_MANAGER_H