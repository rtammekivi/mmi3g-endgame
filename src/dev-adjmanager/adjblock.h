#ifndef ADJBLOCK_H
#define ADJBLOCK_H

#define ADJ_FAILED 0x2dffffff
#define ADJ_FLASH_ERROR 0x2d200000
#define ADJ_NO_BLOCK 0x2d000001
#define ADJ_TOO_LARGE 0x2d000002
#define ADJ_NO_HEADER 0x2d000080

#define BIOS_MAGIC "BIOSCTRL"

typedef struct adj_header {
    unsigned long flags;
    unsigned long length;
    unsigned long next;
} adj_header_t;

typedef struct adj_vars {
    unsigned headerAct;
    unsigned headerNext;
    unsigned addrAct;
    unsigned addrNext;
    unsigned sizeAct;
    unsigned sizeNext;
    unsigned reserved;
    unsigned reqSize;
    unsigned workSize;
    unsigned biosEnd;
    unsigned mode;
    unsigned status;
} adj_vars_t;

typedef struct bios_header {
    char magic[8];
    unsigned loaderSize;
    unsigned unknown0;
    unsigned unknown1;
    unsigned adjustOffset;
    unsigned startBios[2];
    unsigned startAppl[2];
    unsigned biosSize;
    unsigned unknown2;
} bios_header_t;

extern unsigned long adjBlock __asm__("d_0804b558");
extern adj_header_t adjHeader __asm__("d_0804b55c");
extern adj_vars_t adjVars __asm__("d_0804b568");
extern unsigned long biosFlash __asm__("d_0804b598");
extern bios_header_t biosRam __asm__("d_0804b59c");

int readBiosHeaderCrc(void) __asm__("FUN_080412e0");
int readHeader(adj_header_t *header, unsigned addr) __asm__("FUN_08041760");
int bcRestoreAdjustData(unsigned char *data, unsigned size, int fromRam) __asm__("FUN_08041840");
int bcGetAdjustInfo(unsigned *start, unsigned *length) __asm__("FUN_08042220");
int bcGetBiosPacketInfo(char *info) __asm__("FUN_08042960");
int bcSetStart(void) __asm__("FUN_080448e0");

#endif
