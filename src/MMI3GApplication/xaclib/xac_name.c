/* cflags: -std=gnu99 -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: memcpy=0x08049910 */

void *memcpy(void *to, const void *from, unsigned size);

int xacGetVectorText(void *vector, int language, int kind, void *text, int size, int flags) __asm__("FUN_082775e4");
int xacGetVectorName(void *vector, int language, int kind, void *text) __asm__("FUN_08277910");
int xacConvertText(const void *text, void *converted, int size) __asm__("FUN_08277d94");
void xacConvertTextInPlace(void *text) __asm__("FUN_08277dcc");
unsigned xacReadLong(const unsigned char *data) __asm__("FUN_08277f0a");
unsigned xacReadNumber(const unsigned char *data, int size) __asm__("FUN_08277f3c");

int xacGetVectorName(void *vector, int language, int kind, void *text)
{
    if (text == 0)
        return -1;
    return xacGetVectorText(vector, language, kind, text, 0, 0);
}

void xacConvertTextInPlace(void *text)
{
    char converted[224];
    int size;
    if (text) {
        size = xacConvertText(text, converted, 224);
        if (size > 0)
            memcpy(text, converted, size);
    }
}

unsigned xacReadLong(const unsigned char *data)
{
    unsigned value;
    if (!data)
        return 0;
    value = *data++;
    value = value << 8 | *data++;
    value = value << 8 | *data++;
    value = value << 8 | *data;
    return value;
}

unsigned xacReadNumber(const unsigned char *data, int size)
{
    unsigned value;
    if (!data)
        return 0;
    switch (size) {
    case 2:
        value = *data++;
        value = value << 8 | *data;
        return value;
    case 4:
        return xacReadLong(data);
    }
    return 0;
}
