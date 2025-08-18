/*
 * File: prng.c
 * Created Date: 2023-04-03 11:12:25 am
 * Author: Mathieu Escouteloup
 * -----
 * Last Modified: 2025-08-13 09:03:36 am
 * Modified By: Mathieu Escouteloup
 * -----
 * License: See LICENSE.md
 * Copyright (c) 2025 HerdWare
 * -----
 * Description: 
 */


#include "prng.h"

void HAL_prng_config(s_HAL_PRNG *PRNG, t_HAL_PRNG_EN en) {
  PRNG->CONFIG = ((en & HAL_PRNG_CONFIG_EN) << HAL_PRNG_CONFIG_EN);
}

