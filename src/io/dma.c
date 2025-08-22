/*
 * File: dma.c
 * Created Date: 2023-04-03 11:12:25 am
 * Author: Mathieu Escouteloup
 * -----
 * Last Modified: 2025-08-21 08:51:04 pm
 * Modified By: Mathieu Escouteloup
 * -----
 * License: See LICENSE.md
 * Copyright (c) 2025 HerdWare
 * -----
 * Description: 
 */


#include "dma.h"

void HAL_dma_config(s_HAL_DMA *DMA, t_HAL_DMA_START start, t_HAL_DMA_SIZE size, t_HAL_DMA_INTF rintf, t_HAL_DMA_INTF wintf) {
  DMA->CONFIG =
    ((start & HAL_DMA_MASK_CONFIG_START) << HAL_DMA_CONFIG_START) |
    ((size & HAL_DMA_MASK_CONFIG_SIZE) << HAL_DMA_CONFIG_SIZE) |
    ((rintf & HAL_DMA_MASK_CONFIG_RINTF) << HAL_DMA_CONFIG_RINTF) |
    ((wintf & HAL_DMA_MASK_CONFIG_WINTF) << HAL_DMA_CONFIG_WINTF);
}