/**
 * @file Config.h
 * @brief Contiene todas las constantes y definiciones de pines del proyecto.
 *
 * Este archivo centraliza la configuración de hardware y umbrales,
 * mejorando la mantenibilidad y reusabilidad del código al tener un
 * punto único para modificar la configuración de hardware.
 */

#ifndef CONFIG_H
#define CONFIG_H

// -----------------------------------------------------------------------------
// DEFINICIONES DE SENSORES
// -----------------------------------------------------------------------------

/// Array que contiene los pines analógicos conectados a los sensores LDR.
/// Estos pines se leen secuencialmente para generar los bits del número binario.
const int SENSORES[] = {A0, A1, A2, A3, A4};

/// Número total de sensores que forman el número binario (en este caso, 5 bits).
const int CANTIDAD_SENSORES = 5;

// -----------------------------------------------------------------------------
// DEFINICIONES DE UMBRALES Y LÓGICA
// -----------------------------------------------------------------------------

/// Umbral mínimo de lectura analógica para considerar 'no luz' (bit 0).
/// Si la lectura es < UMBRAL_LUZ, se considera '0' (Oscuro/No Luz).
/// Si la lectura es >= UMBRAL_LUZ, se considera '1' (Luz).
const int UMBRAL_LUZ = 100;

// -----------------------------------------------------------------------------
// DEFINICIONES DE BOTONES
// -----------------------------------------------------------------------------

/// Pin digital del botón utilizado para disparar la lectura de los sensores.
/// Se configura como INPUT_PULLUP (presionado = LOW).
const int PIN_BOTON_LEER = 7;

/// Pin digital del botón utilizado para simular el reseteo o informar la acción.
/// Se configura como INPUT_PULLUP (presionado = LOW).
const int PIN_BOTON_RESET = 8;

/// Tiempo de espera (en milisegundos) después de detectar una pulsación de botón.
/// Se utiliza para un anti-rebote básico y para evitar lecturas múltiples.
const int BOTON_DELAY_MS = 200;

#endif // CONFIG_H