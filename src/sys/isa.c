/*
 * File: isa.c
 * Created Date: 2023-03-31 02:17:43 pm
 * Author: Mathieu Escouteloup
 * -----
 * Last Modified: 2025-06-30 08:09:01 pm
 * Modified By: Mathieu Escouteloup
 * -----
 * License: See LICENSE.md
 * Copyright (c) 2025 HerdWare
 * -----
 * Description: 
 */


#include "isa.h"


void HAL_wait_cycle(uint64_t cycle) {
  uint64_t base = __HAL_read_cycle();

  while (base + cycle > __HAL_read_cycle());
}