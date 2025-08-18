/*
 * File: scan7s.c
 * Created Date: 2023-04-03 11:12:25 am
 * Author: Mathieu Escouteloup
 * -----
 * Last Modified: 2025-07-10 07:41:39 am
 * Modified By: Mathieu Escouteloup
 * -----
 * License: See LICENSE.md
 * Copyright (c) 2025 HerdWare
 * -----
 * Description: 
 */


#include "scan7s.h"

void HAL_scan7s_config(s_HAL_SCAN7S *SCAN7S, uint8_t en, t_HAL_SCAN7S_BSEG bseg, t_HAL_SCAN7S_BALL ball, t_HAL_SCAN7S_MODE mode, uint32_t cycle) {
  SCAN7S->CONFIG = 
    ((en & HAL_SCAN7S_MASK_CONFIG_EN) << HAL_SCAN7S_CONFIG_EN) |
    ((bseg & HAL_SCAN7S_MASK_CONFIG_BSEG) << HAL_SCAN7S_CONFIG_BSEG) |
    ((ball & HAL_SCAN7S_MASK_CONFIG_BALL) << HAL_SCAN7S_CONFIG_BALL) |
    ((mode & HAL_SCAN7S_MASK_CONFIG_MODE) << HAL_SCAN7S_CONFIG_MODE)
  ;
  SCAN7S->CYCLE = cycle;
}
