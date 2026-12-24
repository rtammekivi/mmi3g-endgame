/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
/* asmtree-syms: __assert=0x0804cd20 */
extern "C" void __assert(const char *condition, const char *file, int line, const char *function);

extern const char g_hasData[] __asm__("s_09a1c0d4");
extern const char g_isInteger[] __asm__("s_09a1c13c");
extern const char g_file[] __asm__("s_09a1c0dc");

int readInteger(const void *data) __asm__("FUN_08e7d15c");
unsigned short readShort(const void *data) __asm__("FUN_08e7d17c");
void swapInteger(int *value) __asm__("FUN_08e7d124");

class CSensorTelegramField {
public:
    unsigned short getLength() const __asm__("FUN_093812f2");
    const unsigned char *getData() const __asm__("FUN_09381314");
    int getInteger() const __asm__("FUN_09381364");
};

int CSensorTelegramField::getInteger() const
{
    const unsigned char *data = getData();
    if (!data)
        __assert(g_hasData, g_file, 344, 0);
    unsigned short length = getLength();
    if (!(length > 0 && length <= 4))
        __assert(g_isInteger, g_file, 347, 0);
    switch (length) {
    case 1:
        return *data;
    case 2:
        return readShort(data);
    case 4:
        return readInteger(data);
    }
    return 0;
}

int getDataChecksum(const unsigned char *data, unsigned size, int isSwapped) __asm__("FUN_093814a8");

int getDataChecksum(const unsigned char *data, unsigned size, int isSwapped)
{
    enum { Polynomial = 0x4c11db7, Step = 199 };

    int checksum = 0;
    const int *words = (const int *)data;
    unsigned left = size;
    if (!data)
        __assert(g_hasData, g_file, 403, 0);
    while (left > 3) {
        if (checksum < 0)
            checksum = checksum * 2 ^ Polynomial;
        else
            checksum = checksum * 2;
        checksum += Step;
        int value = readInteger(words++);
        if (isSwapped)
            swapInteger(&value);
        checksum += value;
        left -= 4;
    }
    if (left) {
        const unsigned char *bytes = (const unsigned char *)words;
        do {
            checksum += *bytes++;
        } while (--left);
    }
    return checksum;
}
