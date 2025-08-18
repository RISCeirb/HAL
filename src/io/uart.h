/*
 * File: uart.h
 * Created Date: 2023-03-31 05:25:47 pm
 * Author: Mathieu Escouteloup
 * -----
 * Last Modified: 2025-07-09 08:30:13 pm
 * Modified By: Mathieu Escouteloup
 * -----
 * License: See LICENSE.md
 * Copyright (c) 2025 HerdWare
 * -----
 * Description: 
 */


#ifndef HAL_IO_UART_H 
#define HAL_IO_UART_H

#include <stdint.h>
#include "../sys/isa.h"


// ******************************
//             MACRO
// ******************************
#define HAL_UART_ADDR_CONFIG        0x000
#define HAL_UART_ADDR_CYCLE         0x004
#define HAL_UART_ADDR_STATUS        0x008
#define HAL_UART_ADDR_DATA          0x010

#define HAL_UART_CONFIG_EN          0
#define HAL_UART_CONFIG_D8          1
#define HAL_UART_CONFIG_PARITY      2
#define HAL_UART_CONFIG_STOP        3
#define HAL_UART_CONFIG_LOOP        5
#define HAL_UART_CONFIG_IRQ_RX      24
#define HAL_UART_CONFIG_IRQ_TX      28

#define HAL_UART_STATUS_RX_IDLE     0
#define HAL_UART_STATUS_TX_IDLE     1
#define HAL_UART_STATUS_AV_U8       8  
#define HAL_UART_STATUS_AV_U16      9 
#define HAL_UART_STATUS_AV_U32      10
#define HAL_UART_STATUS_AV_U64      11
#define HAL_UART_STATUS_FULL_U8     16
#define HAL_UART_STATUS_FULL_U16    17
#define HAL_UART_STATUS_FULL_U32    18 
#define HAL_UART_STATUS_FULL_U64    19 

#define HAL_UART_MASK_CONFIG_EN     0b1
#define HAL_UART_MASK_CONFIG_D8     0b1
#define HAL_UART_MASK_CONFIG_PARITY 0b1
#define HAL_UART_MASK_CONFIG_STOP   0b11
#define HAL_UART_MASK_CONFIG_LOOP   0b1
#define HAL_UART_MASK_CONFIG_IRQ_RX 0b111
#define HAL_UART_MASK_CONFIG_IRQ_TX 0b1

typedef enum {
  HAL_UART_OFF = 0b0,
  HAL_UART_ON  = 0b1,
} t_HAL_UART_EN;

typedef enum {
  HAL_UART_D7  = 0b0,
  HAL_UART_D8  = 0b1
} t_HAL_UART_D8;

typedef enum {
  HAL_UART_PARITY_NO  = 0b0,
  HAL_UART_PARITY_YES = 0b1
} t_HAL_UART_PARITY;

typedef enum {
  HAL_UART_STOP_ZERO  = 0b00,
  HAL_UART_STOP_ONE   = 0b01,
  HAL_UART_STOP_TWO   = 0b10
} t_HAL_UART_STOP;

typedef enum {
  HAL_UART_LOOP_NO    = 0b0,
  HAL_UART_LOOP_YES   = 0b1
} t_HAL_UART_LOOP;

typedef enum {
  HAL_UART_IRQ_RX_NO  = 0b000,
  HAL_UART_IRQ_RX_B1  = 0b001,
  HAL_UART_IRQ_RX_B2  = 0b010,
  HAL_UART_IRQ_RX_B4  = 0b011,
  HAL_UART_IRQ_RX_B8  = 0b100
} t_HAL_UART_IRQ_RX;

typedef enum {
  HAL_UART_IRQ_TX_NO  = 0b0,
  HAL_UART_IRQ_TX_YES = 0b1
} t_HAL_UART_IRQ_TX;

#define HAL_UART_BAUD_9600        (HAL_CPU_FREQ / 9600)
#define HAL_UART_BAUD_19200       (HAL_CPU_FREQ / 19200)
#define HAL_UART_BAUD_115200      (HAL_CPU_FREQ / 115200)
#define HAL_UART_BAUD_230400      (HAL_CPU_FREQ / 230400)

// ******************************
//           STRUCTURE
// ******************************
typedef struct {
  volatile uint32_t CONFIG;
  volatile uint32_t CYCLE;
  volatile uint32_t STATUS;
  volatile uint32_t RESERVED0;
  volatile uint8_t RX_DATA[8];
  volatile uint8_t TX_DATA[8];
} s_HAL_UART;

// ******************************
//            FUNCTION
// ******************************
volatile uint8_t HAL_uart_tx_idle(s_HAL_UART *UART);
volatile uint8_t HAL_uart_tx_full_u8(s_HAL_UART *UART);
volatile uint8_t HAL_uart_tx_full_u16(s_HAL_UART *UART);
volatile uint8_t HAL_uart_tx_full_u32(s_HAL_UART *UART);
volatile uint8_t HAL_uart_rx_idle(s_HAL_UART *UART);
volatile uint8_t HAL_uart_rx_av_u8(s_HAL_UART *UART);
volatile uint8_t HAL_uart_rx_av_u16(s_HAL_UART *UART);
volatile uint8_t HAL_uart_rx_av_u32(s_HAL_UART *UART);

void HAL_uart_config(s_HAL_UART *UART, t_HAL_UART_EN en, t_HAL_UART_D8 d8, t_HAL_UART_PARITY parity, t_HAL_UART_STOP stop, t_HAL_UART_LOOP loop, t_HAL_UART_IRQ_RX irq_rx, t_HAL_UART_IRQ_TX irq_tx, uint32_t cycle);

inline __attribute__ ((always_inline)) void __HAL_uart_rx_wait_idle(s_HAL_UART *UART) {
  while (!(UART->STATUS & (1 << HAL_UART_STATUS_RX_IDLE)));
}

inline __attribute__ ((always_inline)) void __HAL_uart_tx_wait_idle(s_HAL_UART *UART) {
  while (!(UART->STATUS & (1 << HAL_UART_STATUS_TX_IDLE)));
}

inline __attribute__ ((always_inline)) void HAL_uart_tx_u8(s_HAL_UART *UART, uint8_t data) {
  *((volatile uint8_t *) UART->TX_DATA) = data;
}

inline __attribute__ ((always_inline)) void HAL_uart_tx_u16(s_HAL_UART *UART, uint16_t data) {
  *((volatile uint16_t *) UART->TX_DATA) = data;
}

inline __attribute__ ((always_inline)) void HAL_uart_tx_u32(s_HAL_UART *UART, uint32_t data) {
  *((volatile uint32_t *) UART->TX_DATA) = data;
}

void HAL_uart_tx_array(s_HAL_UART *UART, uint8_t *data, uint32_t size);

inline __attribute__ ((always_inline)) uint8_t HAL_uart_rx_u8(s_HAL_UART *UART) {
  return *((volatile uint8_t *) UART->RX_DATA);
}

inline __attribute__ ((always_inline)) uint16_t HAL_uart_rx_u16(s_HAL_UART *UART) {
  return *((volatile uint16_t *) UART->RX_DATA);
}

inline __attribute__ ((always_inline)) uint32_t HAL_uart_rx_u32(s_HAL_UART *UART) {
  return *((volatile uint32_t *) UART->RX_DATA);
}

inline __attribute__ ((always_inline)) void __HAL_uart_rx_array(s_HAL_UART *UART, uint8_t *data, uint32_t size) {
  uint32_t index = 0;

  while (index < size) {
    if (HAL_uart_rx_av_u8(UART)) {
      data[index] = HAL_uart_rx_u8(UART);
      index = index + 1;
    }
  }
}
void HAL_uart_rx_array(s_HAL_UART *UART, uint8_t *data, uint32_t size);

inline __attribute__ ((always_inline)) void __HAL_uart_tx_array(s_HAL_UART *UART, uint8_t *data, uint32_t size) {
  uint32_t index = 0;

  while (index < size) {
    if (!HAL_uart_tx_full_u8(UART)) {
      HAL_uart_tx_u8(UART, data[index]);
      index = index + 1;
    }
  }
}
void HAL_uart_tx_array(s_HAL_UART *UART, uint8_t *data, uint32_t size);

inline __attribute__ ((always_inline)) void __HAL_uart_tx_string(s_HAL_UART *UART, uint8_t *data) {
  uint32_t index = 0;

  while (data[index] != '\0') {
    if (!HAL_uart_tx_full_u8(UART)) {
      HAL_uart_tx_u8(UART, data[index]);
      index = index + 1;
    }
  }
}
void HAL_uart_tx_string(s_HAL_UART *UART, uint8_t *data);
#endif
