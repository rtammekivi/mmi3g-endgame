#ifndef NDR_NAVUTIL_H
#define NDR_NAVUTIL_H

unsigned long get32(const void *p) __asm__("FUN_080808a4");
void swap32(unsigned long *p) __asm__("FUN_0808086a");
unsigned short get16(const void *p) __asm__("FUN_080808c4");
long getLong(const void *p) __asm__("FUN_080808e8");
unsigned short getU16(const void *p) __asm__("FUN_08080908");

#endif
