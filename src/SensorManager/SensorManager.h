/**
 * @file SensorManager.h
 * @brief Interfaz para gestionar la lectura, conversión y procesamiento de los datos de los sensores.
 *
 * Este archivo define las funciones públicas para inicializar los pines de los
 * sensores y para realizar la lógica principal de lectura analógica,
 * aplicando un umbral para obtener un valor binario, y finalmente
 * convirtiéndolo a un número decimal.
 *
 * Se basa en las definiciones de pines y umbrales proporcionadas en @ref Config.h.
 */

#ifndef SENSOR_MANAGER_H
#define SENSOR_MANAGER_H

#include <Arduino.h>
#include "Config.h" // Incluye las definiciones de pines y CANTIDAD_SENSORES

// -----------------------------------------------------------------------------
// FUNCIONES PÚBLICAS
// -----------------------------------------------------------------------------

/**
 * @brief Inicializa los pines de los sensores.
 *
 * Configura todos los pines listados en el array \p SENSORES (definido en Config.h)
 * como entradas (\p INPUT). Debe llamarse una vez en la función \p setup().
 */
void SensorManager_init();

/**
 * @brief Lee los sensores y convierte la lectura a un número decimal.
 *
 * Realiza los siguientes pasos:
 * 1. Lectura analógica de cada sensor definido en \p SENSORES.
 * 2. Conversión de cada lectura a un bit binario (0 o 1) utilizando el \p UMBRAL_LUZ.
 * 3. Ensamblaje de los bits para formar un número decimal de \p CANTIDAD_SENSORES bits.
 *
 * @return El número decimal (\p int) resultante de la lectura binaria de los sensores.
 * El rango de retorno es $0$ a $2^{\text{CANTIDAD\_SENSORES}} - 1$.
 */
int SensorManager_readAndConvert();

#endif // SENSOR_MANAGER_H