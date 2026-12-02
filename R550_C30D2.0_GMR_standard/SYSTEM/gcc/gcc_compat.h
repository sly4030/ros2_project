#ifndef GCC_COMPAT_H
#define GCC_COMPAT_H
#define __weak __attribute__((weak))
#define __nop() __asm volatile("nop")
#ifndef __ASSEMBLER__
#include <stdint.h>
typedef struct __attribute__((packed)) { uint32_t value; } gcc_unaligned_u32;
typedef struct __attribute__((packed)) { uint16_t value; } gcc_unaligned_u16;
#define __UNALIGNED_UINT32(x) (((gcc_unaligned_u32 *)(x))->value)
#define __UNALIGNED_UINT32_READ(x) (((const gcc_unaligned_u32 *)(x))->value)
#define __UNALIGNED_UINT32_WRITE(x, v) (((gcc_unaligned_u32 *)(x))->value = (v))
#define __UNALIGNED_UINT16_READ(x) (((const gcc_unaligned_u16 *)(x))->value)
#define __UNALIGNED_UINT16_WRITE(x, v) (((gcc_unaligned_u16 *)(x))->value = (v))
#endif
#endif
