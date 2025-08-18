/*
 * File: gpio32.h
 * Created Date: 2023-03-31 05:09:11 pm
 * Author: Mathieu Escouteloup
 * -----
 * Last Modified: 2025-06-30 08:01:18 pm
 * Modified By: Mathieu Escouteloup
 * -----
 * License: See LICENSE.md
 * Copyright (c) 2025 HerdWare
 * -----
 * Description: 
 */


#ifndef HAL_IO_GPIO32_H 
#define HAL_IO_GPIO32_H

#include <stdint.h>
#include "../sys/isa.h"

// ******************************
//             MACRO
// ******************************
#define HAL_GPIO32_ADDR_MODE      0x000
#define HAL_GPIO32_ADDR_MODE0     0x000
#define HAL_GPIO32_ADDR_MODE1     0x004
#define HAL_GPIO32_ADDR_DIN       0x020
#define HAL_GPIO32_ADDR_DOUT      0x024
#define HAL_GPIO32_ADDR_DSET      0x028
#define HAL_GPIO32_ADDR_DRST      0x02c

#define HAL_GPIO32_MASK_MODE      0b11

typedef enum {
  HAL_GPIO32_IN  = 0b00,
  HAL_GPIO32_OUT = 0b01
} t_HAL_GPIO32_MODE;

// ******************************
//           STRUCTURE
// ******************************
typedef struct {
  volatile uint32_t MODE[2];
  volatile uint32_t RESERVED0;
  volatile uint32_t RESERVED1;
  volatile uint32_t RESERVED2;
  volatile uint32_t RESERVED3;
  volatile uint32_t RESERVED4;
  volatile uint32_t RESERVED5;
  volatile uint32_t DIN;
  volatile uint32_t DOUT;
  volatile uint32_t DSET;
  volatile uint32_t DRST;
} s_HAL_GPIO32;

// ******************************
//            FUNCTIONs
// ******************************
inline __attribute__ ((always_inline)) void __HAL_gpio32_pin_mode(s_HAL_GPIO32 *GPIO32, uint8_t pin, t_HAL_GPIO32_MODE mode) {
  uint32_t reg = GPIO32->MODE[pin / 16];

  reg &= ~(HAL_GPIO32_MASK_MODE << ((pin % 16) << 1));
  reg |= (mode & HAL_GPIO32_MASK_MODE) << ((pin % 16) << 1);

  GPIO32->MODE[pin / 16] = reg;
}
void HAL_gpio32_pin_mode(s_HAL_GPIO32 *GPIO32, uint8_t pin, t_HAL_GPIO32_MODE mode);

inline __attribute__ ((always_inline)) uint8_t __HAL_gpio32_pin_read_mode(s_HAL_GPIO32 *GPIO32, uint8_t pin) {
  return (GPIO32->MODE[pin / 16] >> ((pin % 16) << 1)) & 0b11;
}
uint8_t HAL_gpio32_pin_read_mode(s_HAL_GPIO32 *GPIO32, uint8_t pin);

inline __attribute__ ((always_inline)) uint8_t __HAL_gpio32_pin_read(s_HAL_GPIO32 *GPIO32, uint8_t pin) {
  if (__HAL_gpio32_pin_read_mode(GPIO32, pin) == HAL_GPIO32_IN) {
    return (GPIO32->DIN >> pin) & 0b1;
  } else {
    return (GPIO32->DOUT >> pin) & 0b1;
  }
}
uint8_t HAL_gpio32_pin_read(s_HAL_GPIO32 *GPIO32, uint8_t pin);

inline __attribute__ ((always_inline)) uint8_t __HAL_gpio32_pin_read_in(s_HAL_GPIO32 *GPIO32, uint8_t pin) {
  __HAL_gpio32_pin_mode(GPIO32, pin, HAL_GPIO32_IN);
  return (GPIO32->DIN >> pin) & 0b1;
}
uint8_t HAL_gpio32_pin_read_in(s_HAL_GPIO32 *GPIO32, uint8_t pin);

inline __attribute__ ((always_inline)) uint8_t __HAL_gpio32_pin_read_out(s_HAL_GPIO32 *GPIO32, uint8_t pin) {
  __HAL_gpio32_pin_mode(GPIO32, pin, HAL_GPIO32_OUT);
  return (GPIO32->DOUT >> pin) & 0b1;
}
uint8_t HAL_gpio32_pin_read_out(s_HAL_GPIO32 *GPIO32, uint8_t pin);

inline __attribute__ ((always_inline)) void __HAL_gpio32_pin_write(s_HAL_GPIO32 *GPIO32, uint8_t pin, uint32_t data) {
  uint32_t reg = GPIO32->DOUT;

  __HAL_gpio32_pin_mode(GPIO32, pin, HAL_GPIO32_OUT);
  reg &= ~(1 << pin);
  reg |= ((data & 0x1) << pin);

  GPIO32->DOUT = reg;
}
void HAL_gpio32_pin_write(s_HAL_GPIO32 *GPIO32, uint8_t pin, uint32_t data);

inline __attribute__ ((always_inline)) void __HAL_gpio32_pin_set(s_HAL_GPIO32 *GPIO32, uint8_t pin) {
  __HAL_gpio32_pin_mode(GPIO32, pin, HAL_GPIO32_OUT);
  GPIO32->DSET = (1 << pin);
}
void HAL_gpio32_pin_set(s_HAL_GPIO32 *GPIO32, uint8_t pin);

inline __attribute__ ((always_inline)) void __HAL_gpio32_pin_rst(s_HAL_GPIO32 *GPIO32, uint8_t pin) {
  __HAL_gpio32_pin_mode(GPIO32, pin, HAL_GPIO32_OUT);
  GPIO32->DRST = (1 << pin);
}
void HAL_gpio32_pin_rst(s_HAL_GPIO32 *GPIO32, uint8_t pin);

inline __attribute__ ((always_inline)) void __HAL_gpio32_pin_inv(s_HAL_GPIO32 *GPIO32, uint8_t pin) {
  __HAL_gpio32_pin_mode(GPIO32, pin, HAL_GPIO32_OUT);
  GPIO32->DOUT ^= (1 << pin);
}
void HAL_gpio32_pin_inv(s_HAL_GPIO32 *GPIO32, uint8_t pin);

#endif