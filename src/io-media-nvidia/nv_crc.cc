/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct hc_Crc;

void hc_crc_setup(hc_Crc *c, int type) __asm__("FUN_0824b720");
void hc_crc_ctor2(hc_Crc *c, int bits, unsigned poly, unsigned init, int refin, int refout,
                  unsigned xorout) __asm__("FUN_0824b800");

void hc_crc_default2(hc_Crc *c) __asm__("hc_crc_default2");
void hc_crc_default2(hc_Crc *c)
{
    hc_crc_setup(c, 5);
}

void hc_crc_default(hc_Crc *c) __asm__("FUN_0824b680");
void hc_crc_default(hc_Crc *c)
{
    hc_crc_setup(c, 5);
}

void hc_crc_type_ctor2(hc_Crc *c, int type) __asm__("FUN_0824b6a0");
void hc_crc_type_ctor2(hc_Crc *c, int type)
{
    hc_crc_setup(c, type);
}

void hc_crc_type_ctor1(hc_Crc *c, int type) __asm__("FUN_0824b6c0");
void hc_crc_type_ctor1(hc_Crc *c, int type)
{
    hc_crc_setup(c, type);
}

void hc_crc_ctor2b(hc_Crc *c, int bits, unsigned poly, unsigned init, int refin, int refout,
                   unsigned xorout) __asm__("FUN_0824b6e0");
void hc_crc_ctor2b(hc_Crc *c, int bits, unsigned poly, unsigned init, int refin, int refout,
                   unsigned xorout)
{
    hc_crc_ctor2(c, bits, poly, init, refin, refout, xorout);
}

void hc_crc_ctor1(hc_Crc *c, int bits, unsigned poly, unsigned init, int refin, int refout,
                  unsigned xorout) __asm__("FUN_0824b700");
void hc_crc_ctor1(hc_Crc *c, int bits, unsigned poly, unsigned init, int refin, int refout,
                  unsigned xorout)
{
    hc_crc_ctor2(c, bits, poly, init, refin, refout, xorout);
}

void hc_crc_setup(hc_Crc *c, int type)
{
    switch (type) {
    case 0:
        hc_crc_ctor2(c, 16, 0x8005, 0, 1, 1, 0);
        break;
    case 1:
        hc_crc_ctor2(c, 16, 0x1021, 0xffff, 0, 0, 0);
        break;
    case 2:
        hc_crc_ctor2(c, 16, 0x8408, 0, 1, 1, 0);
        break;
    case 3:
        hc_crc_ctor2(c, 16, 0x8005, 0, 0, 0, 0);
        break;
    case 4:
        hc_crc_ctor2(c, 16, 0x8005, 0, 1, 1, 0);
        break;
    case 5:
    default:
        hc_crc_ctor2(c, 32, 0x04c11db7, 0xffffffff, 1, 1, 0xffffffff);
        break;
    }
}
