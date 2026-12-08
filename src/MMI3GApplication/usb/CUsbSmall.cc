/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */

struct CUsbByteInt {
    char m_0;
    int m_4;
};

struct CUsbSix {
    int m_0;
    int m_4;
    int m_8;
    int m_c;
    int m_10;
    int m_14;
};

void copyByteInt(CUsbByteInt *dst, const CUsbByteInt *src) __asm__("FUN_089c18f4");
void initSixTail(CUsbSix *self, const int *a, int b) __asm__("FUN_089c342c");
void initSixHead(CUsbSix *self, const int *a, int b) __asm__("FUN_089c344a");
void initSixMid(CUsbSix *self, const int *a, int b, int c, int d) __asm__("FUN_089c340c");
void decCounter(int *p) __asm__("FUN_0890e334");

void copyByteInt(CUsbByteInt *dst, const CUsbByteInt *src)
{
    dst->m_0 = src->m_0;
    dst->m_4 = src->m_4;
}

void initSixTail(CUsbSix *self, const int *a, int b)
{
    self->m_0 = *a;
    self->m_14 = b;
    self->m_4 = 0;
    self->m_8 = 0;
    self->m_c = 0;
    self->m_10 = 0;
}

void initSixHead(CUsbSix *self, const int *a, int b)
{
    self->m_0 = *a;
    self->m_4 = b;
    self->m_8 = 0;
    self->m_c = 0;
    self->m_10 = 0;
    self->m_14 = 0;
}

void initSixMid(CUsbSix *self, const int *a, int b, int c, int d)
{
    self->m_0 = *a;
    self->m_4 = 0;
    self->m_8 = b;
    self->m_c = c;
    self->m_10 = d;
    self->m_14 = 0;
}

void decCounter(int *p)
{
    int v = *p;
    *p = v > 0 ? v - 1 : 0;
}

extern const char usbDefault[] __asm__("s_0971c7f4");
extern const char usbName1[] __asm__("s_0971c8fc");
extern const char usbName2[] __asm__("s_0971c904");

const char *usbName(const int *p) __asm__("FUN_089c2020");

const char *usbName(const int *p)
{
    int v = *p;
    if (v == 1)
        return usbName1;
    if (v == 2)
        return usbName2;
    return usbDefault;
}

void zeroSix(CUsbSix *self, const int *a) __asm__("FUN_089c33ee");

void zeroSix(CUsbSix *self, const int *a)
{
    self->m_0 = *a;
    self->m_4 = 0;
    self->m_8 = 0;
    self->m_c = 0;
    self->m_10 = 0;
    self->m_14 = 0;
}
