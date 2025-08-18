/*
 * File: scan7s.h
 * Created Date: 2023-04-03 11:12:25 am
 * Author: Mathieu Escouteloup
 * -----
 * Last Modified: 2025-07-09 08:41:21 pm
 * Modified By: Mathieu Escouteloup
 * -----
 * License: See LICENSE.md
 * Copyright (c) 2025 HerdWare
 * -----
 * Description: 
 */


#ifndef HAL_IO_SCAN7S_H 
#define HAL_IO_SCAN7S_H

#include <stdint.h>
#include "../sys/isa.h"

// ******************************
//             MACRO
// ******************************
#define HAL_SCAN7S_ADDR_BASE          0x000
#define HAL_SCAN7S_ADDR_CONFIG        0x000
#define HAL_SCAN7S_ADDR_CYCLE         0x004
#define HAL_SCAN7S_ADDR_STATUS        0x008
#define HAL_SCAN7S_ADDR_SEG70         0x010
#define HAL_SCAN7S_ADDR_SEG71         0x014
#define HAL_SCAN7S_ADDR_CONV0         0x018
#define HAL_SCAN7S_ADDR_CONV1         0x01c

#define HAL_SCAN7S_CONFIG_EN          0
#define HAL_SCAN7S_CONFIG_EN0         0
#define HAL_SCAN7S_CONFIG_EN1         1
#define HAL_SCAN7S_CONFIG_EN2         2
#define HAL_SCAN7S_CONFIG_EN3         3
#define HAL_SCAN7S_CONFIG_EN4         4
#define HAL_SCAN7S_CONFIG_EN5         5
#define HAL_SCAN7S_CONFIG_EN6         6
#define HAL_SCAN7S_CONFIG_EN7         7    
#define HAL_SCAN7S_CONFIG_BSEG        8
#define HAL_SCAN7S_CONFIG_BALL        9
#define HAL_SCAN7S_CONFIG_MODE        10

#define HAL_SCAN7S_MASK_CONFIG_EN     0b11111111
#define HAL_SCAN7S_MASK_CONFIG_BSEG   0b1
#define HAL_SCAN7S_MASK_CONFIG_BALL   0b1
#define HAL_SCAN7S_MASK_CONFIG_MODE   0b1

typedef enum {
  HAL_SCAN7S_OFF = 0b0,
  HAL_SCAN7S_ON  = 0b1,
} t_HAL_SCAN7S_EN;

typedef enum {
  HAL_SCAN7S_BSEG_0 = 0b0,
  HAL_SCAN7S_BSEG_1 = 0b1,
} t_HAL_SCAN7S_BSEG;

typedef enum {
  HAL_SCAN7S_BALL_0 = 0b0,
  HAL_SCAN7S_BALL_1 = 0b1,
} t_HAL_SCAN7S_BALL;

typedef enum {
  HAL_SCAN7S_MODE_SAME  = 0b0,
  HAL_SCAN7S_MODE_CHAIN = 0b1,
} t_HAL_SCAN7S_MODE;

// ******************************
//           STRUCTURE
// ******************************
typedef struct {
  volatile uint32_t CONFIG;
  volatile uint32_t CYCLE;
  volatile uint32_t STATUS;
  volatile uint32_t RESERVED0;
  volatile uint8_t SEG7[8];
  volatile uint8_t CONV[8];
} s_HAL_SCAN7S;

// ******************************
//            FUNCTION
// ******************************
void HAL_scan7s_config(s_HAL_SCAN7S *SCAN7S, uint8_t en, t_HAL_SCAN7S_BSEG bseg, t_HAL_SCAN7S_BALL ball, t_HAL_SCAN7S_MODE mode, uint32_t cycle);
inline __attribute__ ((always_inline)) void __HAL_scan7s_write_s0_3_u32(s_HAL_SCAN7S *SCAN7S, uint32_t data) {
  *(((volatile uint32_t *) SCAN7S->SEG7) + 0) = data;
}

inline __attribute__ ((always_inline)) void __HAL_scan7s_write_s4_7_u32(s_HAL_SCAN7S *SCAN7S, uint32_t data) {
  *(((volatile uint32_t *) SCAN7S->SEG7) + 1) = data;
}

inline __attribute__ ((always_inline)) void __HAL_scan7s_write_c0_3_u32(s_HAL_SCAN7S *SCAN7S, uint32_t data) {
  *(((volatile uint32_t *) SCAN7S->CONV) + 0) = data;
}

inline __attribute__ ((always_inline)) void __HAL_scan7s_write_c4_7_u32(s_HAL_SCAN7S *SCAN7S, uint32_t data) {
  *(((volatile uint32_t *) SCAN7S->CONV) + 1) = data;
}

#endif
