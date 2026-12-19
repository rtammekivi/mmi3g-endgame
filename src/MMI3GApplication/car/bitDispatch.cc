/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

struct SBits {
    int pad[4];
    unsigned int count;
};

const unsigned char *bitsData(const SBits *b) __asm__("FUN_0807d964");
int handleBit(void *self, int a, int e) __asm__("FUN_08862f6c");
int handleLightBit(void *self, int a, unsigned char e) __asm__("FUN_08869880");
int handleChimeBit(void *self, int a, unsigned char e) __asm__("FUN_0886f81c");
static inline bool isClear(const SBits *bits, unsigned int idx)
{
    return !((bitsData(bits)[idx >> 3] >> (idx & 7)) & 1);
}

int dispatchBit(void *self, int a, unsigned int idx, const SBits *bits, int e) __asm__("FUN_088632e8");
int dispatchLightBit(void *self, int a, unsigned int idx, const SBits *bits, int e) __asm__("FUN_08869a60");

int dispatchChimeBit(void *self, int a, unsigned int idx, const SBits *bits, int e) __asm__("FUN_0886fd88");

int dispatchBit(void *self, int a, unsigned int idx, const SBits *bits, int e)
{
    int r = 0;
    if (bits->count * 8 > idx && !isClear(bits, idx)) {
        r = 2;
        if (handleBit(self, a, e))
            r = 1;
    }
    return r;
}

int dispatchLightBit(void *self, int a, unsigned int idx, const SBits *bits, int e)
{
    int r = 0;
    if (bits->count * 8 > idx && !isClear(bits, idx)) {
        r = 2;
        if (handleLightBit(self, a, e))
            r = 1;
    }
    return r;
}

int dispatchChimeBit(void *self, int a, unsigned int idx, const SBits *bits, int e)
{
    int r = 0;
    if (bits->count * 8 > idx && !isClear(bits, idx)) {
        r = 2;
        if (handleChimeBit(self, a, e))
            r = 1;
    }
    return r;
}
