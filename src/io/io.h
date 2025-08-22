/*
 * File: io.h
 * Created Date: 2022-01-13 12:53:57 pm
 * Author: Mathieu Escouteloup
 * -----
 * Last Modified: 2025-08-21 05:27:43 pm
 * Modified By: Mathieu Escouteloup
 * -----
 * License: See LICENSE.md
 * Copyright (c) 2025 HerdWare
 * -----
 * Description: 
 */


#ifndef HAL_IO_H 
#define HAL_IO_H

#include "gpio32.h"
#include "prng.h"
#include "scan7s.h"
#include "uart.h"
#include "d32.h"
#include "dma.h"


// ******************************
//      TO DO: NOT AVAILABLE 
// ******************************
typedef struct {
  volatile uint32_t RESERVED0;
} s_HAL_PLIC;

typedef struct {
  volatile uint32_t RESERVED0;
} s_HAL_ADVTIMER;

typedef struct {
  volatile uint32_t RESERVED0;
} s_HAL_TIMER;

typedef struct {
  volatile uint32_t RESERVED0;
} s_HAL_SPI;

typedef struct {
  volatile uint32_t RESERVED0;
} s_HAL_I2C;

typedef struct {
  volatile uint32_t RESERVED0;
} s_HAL_RORNG;

typedef struct {
  volatile uint32_t RESERVED0;
} s_HAL_PS2KB;

typedef struct {
  volatile uint32_t RESERVED0;
} s_HAL_ETH_MAC;

#endif
