/*
 * File: time.h
 * Created Date: 2023-08-03 11:45:29 am
 * Author: Mathieu Escouteloup
 * -----
 * Last Modified: 2025-06-30 08:11:38 pm
 * Modified By: Mathieu Escouteloup
 * -----
 * License: See LICENSE.md
 * Copyright (c) 2025 HerdWare
 * -----
 * Description: 
 */


#ifndef HAL_SYS_TIME_H 
#define HAL_SYS_TIME_H

#include <stdint.h>


// ******************************
//             MACRO
// ******************************

// ******************************
//           STRUCTURE
// ******************************
typedef struct {
  uint8_t sec;
  uint8_t min;
  uint8_t hour;
  uint8_t day;
  uint8_t date;
  uint8_t month;
  uint16_t year;
} s_HAL_time;


// ******************************
//            ASSEMBLY
// ******************************

// ******************************
//            FUNCTION
// ******************************

#endif