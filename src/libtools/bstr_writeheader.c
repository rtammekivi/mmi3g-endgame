typedef struct BStrW {
    int w0;
    int ext;
    int w8[4];
    int f24, w28;
    unsigned char ver[3];
    unsigned char pad;
    int f36;
} BStrW;

extern unsigned crc32_update(unsigned crc, const void *buf, unsigned len) __asm__("FUN_00011d6c");

int bstr_header_crc(BStrW *h, int a, unsigned *out) __asm__("FUN_00017bac");

int bstr_header_crc(BStrW *h, int a, unsigned *out)
{
    int rc = 0;
    unsigned t = 0;
    unsigned crc;
    if (h == 0)
        rc = 1;
    else if (out == 0)
        rc = 2;
    else {
        t = 0x42535452;
        crc = crc32_update(0, &t, 4);
        crc = crc32_update(crc, &a, 4);
        crc = crc32_update(crc, &h->f24, 4);
        t = 0x24242424;
        crc = crc32_update(crc, &t, 4);
        t = 16;
        crc = crc32_update(crc, &t, 4);
        crc = crc32_update(crc, &h->f36, 4);
        if (h->ext == 0)
            t = (h->ver[0] << 16) | (h->ver[1] << 8) | h->ver[2] | 0x56000000;
        else
            t = 0x56010006;
        *out = crc32_update(crc, &t, 4);
    }
    return rc;
}
