#ifndef FLASH_H
#define FLASH_H

#define FLASH_READ 1
#define FLASH_WRITE 2
#define FLASH_ERASE 3

#define ACCESS_FFS 0
#define ACCESS_DIRECT 1

#define FLASHIO_OPEN_FAILED 0x10
#define FLASHIO_DENIED 0x11
#define FLASHIO_FAILED 0x12

extern unsigned dataWidth __asm__("d_0804b5d8");
extern unsigned accessMode __asm__("d_0804b5e0");
extern unsigned flashMapped __asm__("d_0804b5e4");
extern unsigned flashBaseAddr __asm__("d_0804b5ec");
extern unsigned sectorSize __asm__("d_0804b5f4");
extern int flashError __asm__("d_0804b600");
extern unsigned flashSize __asm__("d_0804b608");
extern int verbose __asm__("d_0804b620");

int flashRawIo(int dev, int function, unsigned arg0, unsigned arg1, void *arg2) __asm__("FUN_08042ca0");

#endif
