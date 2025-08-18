/*
 * File: d32.h
 * Created Date: 2023-03-31 05:09:11 pm
 * Author: Mathieu Escouteloup
 * -----
 * Last Modified: 2025-06-30 07:57:49 pm
 * Modified By: Mathieu Escouteloup
 * -----
 * License: See LICENSE.md
 * Copyright (c) 2025 HerdWare
 * -----
 * Description: 
 */


#ifndef HAL_IO_D32_H 
#define HAL_IO_D32_H

#include <stdint.h>
#include "../sys/isa.h"


// ******************************
//             MACRO
// ******************************
#define HAL_D32_ADDR_VALID     0x000
#define HAL_D32_ADDR_DIN       0x004
#define HAL_D32_ADDR_READY     0x008
#define HAL_D32_ADDR_DOUT      0x00c

// ******************************
//           STRUCTURE
// ******************************
typedef struct {
  volatile uint32_t VALID;
  volatile uint32_t DIN;
  volatile uint32_t READY;
  volatile uint32_t DOUT;
} s_HAL_D32;

// ******************************
//            FUNCTION
// ******************************

#endif