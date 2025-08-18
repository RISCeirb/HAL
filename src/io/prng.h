/*
 * File: prng.h
 * Created Date: 2023-04-03 11:12:25 am
 * Author: Mathieu Escouteloup
 * -----
 * Last Modified: 2025-08-13 09:33:23 am
 * Modified By: Mathieu Escouteloup
 * -----
 * License: See LICENSE.md
 * Copyright (c) 2025 HerdWare
 * -----
 * Description: 
 */


#ifndef HAL_IO_PRNG_H 
#define HAL_IO_PRNG_H

#include <stdint.h>
#include "../sys/isa.h"

// ******************************
//             MACRO
// ******************************
#define HAL_PRNG_ADDR_BASE      0x000
#define HAL_PRNG_ADDR_CONFIG    0x000
#define HAL_PRNG_ADDR_LFSR      0x040

#define HAL_PRNG_CONFIG_EN      0

typedef enum {
  HAL_PRNG_OFF = 0b0,
  HAL_PRNG_ON  = 0b1,
} t_HAL_PRNG_EN;

// ******************************
//           STRUCTURE
// ******************************
typedef struct {
  volatile uint32_t CONFIG;
  volatile uint32_t RESERVED0[15];
  volatile uint32_t LFSR[16];
} s_HAL_PRNG;

// ******************************
//            FUNCTION
// ******************************
void HAL_prng_config(s_HAL_PRNG *PRNG, t_HAL_PRNG_EN en);

#endif
