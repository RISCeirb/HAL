/*
 * File: uart.c
 * Created Date: 2023-03-31 05:30:03 pm
 * Author: Mathieu Escouteloup
 * -----
 * Last Modified: 2025-08-12 02:44:33 pm
 * Modified By: Mathieu Escouteloup
 * -----
 * License: See LICENSE.md
 * Copyright (c) 2025 HerdWare
 * -----
 * Description: 
 */


#include "uart.h"


void HAL_uart_config(s_HAL_UART *UART, t_HAL_UART_EN en, t_HAL_UART_D8 d8, t_HAL_UART_PARITY parity, t_HAL_UART_STOP stop, t_HAL_UART_LOOP loop, t_HAL_UART_IRQ_RX irq_rx, t_HAL_UART_IRQ_TX irq_tx, uint32_t cycle) {
  UART->CONFIG = 
    ((en & HAL_UART_MASK_CONFIG_EN) << HAL_UART_CONFIG_EN) | 
    ((d8 & HAL_UART_MASK_CONFIG_D8) << HAL_UART_CONFIG_D8) | 
    ((parity & HAL_UART_MASK_CONFIG_PARITY) << HAL_UART_CONFIG_PARITY) | 
    ((stop & HAL_UART_MASK_CONFIG_STOP) << HAL_UART_CONFIG_STOP) |  
    ((loop & HAL_UART_MASK_CONFIG_LOOP) << HAL_UART_CONFIG_LOOP) | 
    ((irq_rx & HAL_UART_MASK_CONFIG_IRQ_RX) << HAL_UART_CONFIG_IRQ_RX) | 
    ((irq_tx & HAL_UART_MASK_CONFIG_IRQ_TX) << HAL_UART_CONFIG_IRQ_TX)
  ;
  UART->CYCLE = cycle;
}

volatile uint8_t HAL_uart_rx_idle(s_HAL_UART *UART) {
  __HAL_fence_mem();
  return (UART->STATUS >> HAL_UART_STATUS_RX_IDLE) & 1;
}

volatile uint8_t HAL_uart_tx_idle(s_HAL_UART *UART) {
  __HAL_fence_mem();
  return (UART->STATUS >> HAL_UART_STATUS_TX_IDLE) & 1;
}

volatile uint8_t HAL_uart_tx_full_u8(s_HAL_UART *UART) {
  __HAL_fence_mem();
  return (UART->STATUS >> HAL_UART_STATUS_FULL_U8) & 1;
}

volatile uint8_t HAL_uart_tx_full_u16(s_HAL_UART *UART) {
  __HAL_fence_mem();
  return (UART->STATUS >> HAL_UART_STATUS_FULL_U16) & 1;
}

volatile uint8_t HAL_uart_tx_full_u32(s_HAL_UART *UART) {
  __HAL_fence_mem();
  return (UART->STATUS >> HAL_UART_STATUS_FULL_U32) & 1;
}

volatile uint8_t HAL_uart_rx_av_u8(s_HAL_UART *UART) {
  __HAL_fence_mem();
  return (UART->STATUS >> HAL_UART_STATUS_AV_U8) & 1;
}

volatile uint8_t HAL_uart_rx_av_u16(s_HAL_UART *UART) {
  __HAL_fence_mem();
  return (UART->STATUS >> HAL_UART_STATUS_AV_U16) & 1;
}

volatile uint8_t HAL_uart_rx_av_u32(s_HAL_UART *UART) {
  __HAL_fence_mem();
  return (UART->STATUS >> HAL_UART_STATUS_AV_U32) & 1;
}

void HAL_uart_rx_array(s_HAL_UART *UART, uint8_t *data, uint32_t size) {
  __HAL_uart_rx_array(UART, data, size);
}

void HAL_uart_tx_array(s_HAL_UART *UART, uint8_t *data, uint32_t size) {
  __HAL_uart_tx_array(UART, data, size);
}

void HAL_uart_tx_string(s_HAL_UART *UART, uint8_t *data) {
  __HAL_uart_tx_string(UART, data);
}