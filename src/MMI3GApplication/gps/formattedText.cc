/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fcheck-new */
/* asmtree-syms: snprintf=0x080492f0 */
extern "C" int snprintf(char *buffer, unsigned size, const char *format, ...);

bool appendSigned(int value, const char *format, char *buffer, unsigned size, unsigned &length) __asm__("FUN_08e7ce48");
bool appendUnsigned(unsigned value, const char *format, char *buffer, unsigned size, unsigned &length) __asm__("FUN_08e7cef4");
bool appendLong(long value, const char *format, char *buffer, unsigned size, unsigned &length) __asm__("FUN_08e7cfa0");
bool appendText(const char *value, const char *format, char *buffer, unsigned size, unsigned &length) __asm__("FUN_08e7d04c");

bool appendSigned(int value, const char *format, char *buffer, unsigned size, unsigned &length)
{
    unsigned rest = size - length;
    if (rest <= 1)
        return false;
    if (rest > size)
        return false;
    int amount = snprintf(buffer + length, rest, format, value);
    if (amount > 0) {
        if ((unsigned)amount >= rest) {
            buffer[size - 1] = 0;
            length = size - 1;
            return false;
        }
        length += amount;
        return true;
    }
    buffer[length] = 0;
    return false;
}

bool appendUnsigned(unsigned value, const char *format, char *buffer, unsigned size, unsigned &length)
{
    unsigned rest = size - length;
    if (rest <= 1)
        return false;
    if (rest > size)
        return false;
    int amount = snprintf(buffer + length, rest, format, value);
    if (amount > 0) {
        if ((unsigned)amount >= rest) {
            buffer[size - 1] = 0;
            length = size - 1;
            return false;
        }
        length += amount;
        return true;
    }
    buffer[length] = 0;
    return false;
}

bool appendLong(long value, const char *format, char *buffer, unsigned size, unsigned &length)
{
    unsigned rest = size - length;
    if (rest <= 1)
        return false;
    if (rest > size)
        return false;
    int amount = snprintf(buffer + length, rest, format, value);
    if (amount > 0) {
        if ((unsigned)amount >= rest) {
            buffer[size - 1] = 0;
            length = size - 1;
            return false;
        }
        length += amount;
        return true;
    }
    buffer[length] = 0;
    return false;
}

bool appendText(const char *value, const char *format, char *buffer, unsigned size, unsigned &length)
{
    unsigned rest = size - length;
    if (rest <= 1)
        return false;
    if (rest > size)
        return false;
    int amount = snprintf(buffer + length, rest, format, value);
    if (amount > 0) {
        if ((unsigned)amount >= rest) {
            buffer[size - 1] = 0;
            length = size - 1;
            return false;
        }
        length += amount;
        return true;
    }
    buffer[length] = 0;
    return false;
}
