/*
 * File: dma.h
 * Created Date: 2023-04-03 11:12:25 am
 * Author: Mathieu Escouteloup
 * -----
 * Last Modified: 2025-08-21 08:58:12 pm
 * Modified By: Mathieu Escouteloup
 * -----
 * License: See LICENSE.md
 * Copyright (c) 2025 HerdWare
 * -----
 * Description: 
 */


#ifndef HAL_IO_DMA_H 
#define HAL_IO_DMA_H

#include <stdint.h>
#include "../sys/isa.h"

// ******************************
//             MACRO
// ******************************
#define HAL_DMA_ADDR_BASE         0x000
#define HAL_DMA_ADDR_CONFIG       0x000
#define HAL_DMA_ADDR_STATUS       0x004
#define HAL_DMA_ADDR_RADDR        0x010
#define HAL_DMA_ADDR_RADDRH       0x014
#define HAL_DMA_ADDR_WADDR        0x018
#define HAL_DMA_ADDR_WADDRH       0x01c
#define HAL_DMA_ADDR_OFFSET       0x020
#define HAL_DMA_ADDR_OFFSETH      0x024
#define HAL_DMA_ADDR_DATA         0x040
#define HAL_DMA_ADDR_DATA0        0x040
#define HAL_DMA_ADDR_DATA0H       0x044
#define HAL_DMA_ADDR_DATA1        0x048
#define HAL_DMA_ADDR_DATA1H       0x04c
#define HAL_DMA_ADDR_DATA2        0x050
#define HAL_DMA_ADDR_DATA2H       0x054
#define HAL_DMA_ADDR_DATA3        0x058
#define HAL_DMA_ADDR_DATA3H       0x05c

#define HAL_DMA_CONFIG_START      0
#define HAL_DMA_CONFIG_SIZE       8
#define HAL_DMA_CONFIG_RINTF      16
#define HAL_DMA_CONFIG_WINTF      24

#define HAL_DMA_STATUS_IDLE       0
#define HAL_DMA_STATUS_ERROR      1
#define HAL_DMA_STATUS_END        2
#define HAL_DMA_STATUS_OWN        3

#define HAL_DMA_MASK_CONFIG_START 0b1
#define HAL_DMA_MASK_CONFIG_SIZE  0b111
#define HAL_DMA_MASK_CONFIG_RINTF 0b1
#define HAL_DMA_MASK_CONFIG_WINTF 0b1

#define HAL_DMA_MASK_STATUS_IDLE  0b1
#define HAL_DMA_MASK_STATUS_ERROR 0b1
#define HAL_DMA_MASK_STATUS_END   0b1
#define HAL_DMA_MASK_STATUS_OWN   0b1

typedef enum {
  HAL_DMA_OFF = 0b0,
  HAL_DMA_ON  = 0b1,
} t_HAL_DMA_START;

typedef enum {
  HAL_DMA_SIZE_B0 = 0,
  HAL_DMA_SIZE_B1 = 1,
  HAL_DMA_SIZE_B2 = 2,
  HAL_DMA_SIZE_B4 = 3,
  HAL_DMA_SIZE_B8 = 4,
  HAL_DMA_SIZE_B16 = 5
} t_HAL_DMA_SIZE;

typedef enum {
  HAL_DMA_INTF_MILK = 0,
  HAL_DMA_INTF_DATA = 1
} t_HAL_DMA_INTF;

// ******************************
//           STRUCTURE
// ******************************
typedef struct {
  volatile uint32_t CONFIG;
  volatile uint32_t STATUS;
  volatile uint32_t RESERVED0[2];
  volatile uint32_t RADDR[2];
  volatile uint32_t WADDR[2];
  volatile uint32_t OFFSET[2];
  volatile uint32_t RESERVED1[6];
  volatile uint32_t DATA[8];
} s_HAL_DMA;

// ******************************
//            FUNCTION
// ******************************
void HAL_dma_config(s_HAL_DMA *DMA, t_HAL_DMA_START start, t_HAL_DMA_SIZE size, t_HAL_DMA_INTF rintf, t_HAL_DMA_INTF wintf);

inline __attribute__ ((always_inline)) void __HAL_dma_wait_idle(s_HAL_DMA *DMA) {
  while (!(DMA->STATUS & (HAL_DMA_MASK_STATUS_IDLE << HAL_DMA_STATUS_IDLE)));
}

#endif
