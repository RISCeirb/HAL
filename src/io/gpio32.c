/*
 * File: gpio32.c
 * Created Date: 2023-03-31 05:10:01 pm
 * Author: Mathieu Escouteloup
 * -----
 * Last Modified: 2025-06-30 08:14:46 pm
 * Modified By: Mathieu Escouteloup
 * -----
 * License: See LICENSE.md
 * Copyright (c) 2025 HerdWare
 * -----
 * Description: 
 */


#include "gpio32.h"


void HAL_gpio32_pin_mode(s_HAL_GPIO32 *GPIO32, uint8_t pin, t_HAL_GPIO32_MODE mode) {
  __HAL_gpio32_pin_mode(GPIO32, pin, HAL_GPIO32_IN);
}

uint8_t HAL_gpio32_pin_read_mode(s_HAL_GPIO32 *GPIO32, uint8_t pin) {
  return __HAL_gpio32_pin_read_mode(GPIO32, pin);
}

uint8_t HAL_gpio32_pin_read(s_HAL_GPIO32 *GPIO32, uint8_t pin) {
  return __HAL_gpio32_pin_read(GPIO32, pin);
}

uint8_t HAL_gpio32_pin_read_in(s_HAL_GPIO32 *GPIO32, uint8_t pin) {
  return __HAL_gpio32_pin_read_in(GPIO32, pin);
}

uint8_t HAL_gpio32_pin_read_out(s_HAL_GPIO32 *GPIO32, uint8_t pin) {
  return __HAL_gpio32_pin_read_out(GPIO32, pin);
}

void HAL_gpio32_pin_write(s_HAL_GPIO32 *GPIO32, uint8_t pin, uint32_t data) {
  __HAL_gpio32_pin_write(GPIO32, pin, data);
}

void HAL_gpio32_pin_set(s_HAL_GPIO32 *GPIO32, uint8_t pin) {
  __HAL_gpio32_pin_set(GPIO32, pin);
}

void HAL_gpio32_pin_rst(s_HAL_GPIO32 *GPIO32, uint8_t pin) {
  __HAL_gpio32_pin_rst(GPIO32, pin);
}

void HAL_gpio32_pin_inv(s_HAL_GPIO32 *GPIO32, uint8_t pin) {
  __HAL_gpio32_pin_inv(GPIO32, pin);
}