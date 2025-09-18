/*
 * File: isa.h
 * Created Date: 2023-03-31 02:17:43 pm
 * Author: Mathieu Escouteloup
 * -----
 * Last Modified: 2025-09-18 03:48:37 pm
 * Modified By: Mathieu Escouteloup
 * -----
 * License: See LICENSE.md
 * Copyright (c) 2025 HerdWare
 * -----
 * Description: 
 */


#ifndef HAL_SYS_ISA_H 
#define HAL_SYS_ISA_H

#include <stdint.h>


// ******************************
//             MACRO
// ******************************
#if (XLEN >= 64)
  #define intx_t int64_t
  #define uintx_t uint64_t
#else
  #define intx_t int32_t
  #define uintx_t uint32_t
#endif

// ******************************
//            FUNCTION
// ******************************
// ------------------------------
//              GPR
// ------------------------------
#define __HAL_write_x(xreg, xlen) \
inline __attribute__ ((always_inline)) void __HAL_write_##xreg(uint##xlen##_t data) { \
  asm volatile ( \
    "mv "#xreg", %[r1]\n" \
    : \
    : [r1] "r" (data) \
    : \
  ); \
} \

#if (XLEN == 64)
__HAL_write_x(x24, 64)
__HAL_write_x(x25, 64)
__HAL_write_x(x26, 64)
__HAL_write_x(x27, 64)
__HAL_write_x(x28, 64)
__HAL_write_x(x29, 64)
__HAL_write_x(x30, 64)
__HAL_write_x(x31, 64)
#else
__HAL_write_x(x24, 32)
__HAL_write_x(x25, 32)
__HAL_write_x(x26, 32)
__HAL_write_x(x27, 32)
__HAL_write_x(x28, 32)
__HAL_write_x(x29, 32)
__HAL_write_x(x30, 32)
__HAL_write_x(x31, 32)
#endif

// ------------------------------
//              CSR
// ------------------------------
inline __attribute__ ((always_inline)) uint64_t __HAL_read_cycle() {
#if (XLEN >= 64)
  uint64_t cycle;
  asm volatile (
    "rdcycle %[r1]\n"
    : [r1] "=r" (cycle)
    : 
    : 
  );

  return cycle;
#else
  uint32_t cycle;
  uint32_t cycleh;
  asm volatile (
    "rdcycle %[r1]\n"
    "rdcycleh %[r2]\n"
    : [r1] "=r" (cycle),    // output
      [r2] "=r" (cycleh)    
    :                       // input
    :                       // registers
  );

  return ((uint64_t) cycle) | (((uint64_t) cycleh) << 32);
#endif
}

inline __attribute__ ((always_inline)) uint64_t __HAL_read_instret() {
#if (XLEN >= 64)
  uint64_t instret;
  asm volatile (
    "rdinstret %[r1]\n"
    : [r1] "=r" (instret)   
    :
    :
  );

  return instret;
#else 
  uint32_t instret;
  uint32_t instreth;
  asm volatile (
    "rdinstret %[r1]\n"
    "rdinstreth %[r2]\n"
    : [r1] "=r" (instret),  // output
      [r2] "=r" (instreth)    
    :                       // input
    :                       // registers
  );

  return ((uint64_t) instret) | (((uint64_t) instreth) << 32);
#endif
}

void HAL_wait_cycle(uint64_t cycle);

// ------------------------------
//             FENCE
// ------------------------------
inline __attribute__ ((always_inline)) void __HAL_fence_mem() {
  asm volatile (
    "fence.tso"
    :::
  );  
}

inline __attribute__ ((always_inline)) void __HAL_fence_exec() {
  asm volatile (
    "fence.exec"
    :::
  );
}

inline __attribute__ ((always_inline)) void __HAL_fence_spec() {
  asm volatile (
    "fence.spec"
    :::
  );
}

inline __attribute__ ((always_inline)) void __HAL_fence_hw() {
  asm volatile (
    "fence.hw"
    :::
  );
}

inline __attribute__ ((always_inline)) void __HAL_csrw_hwflush(uint32_t hwflush) {
  asm volatile (
    "csrw hwflush, %[r1]"
    :                     // output
    : [r1] "r" (hwflush)  // input
    :                     // registers
  );
}

inline __attribute__ ((always_inline)) void __HAL_csrw_hwencomp(uint32_t hwencomp) {
  asm volatile (
    "csrw hwencomp, %[r1]"
    :                     // output
    : [r1] "r" (hwencomp) // input
    :                     // registers
  );
}

#endif
