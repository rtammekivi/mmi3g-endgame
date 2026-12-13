/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */

struct CDDValue {
    int get() __asm__("FUN_0809d03c");
    int m_value;
};

int ddConvert088bcaa0(const int &v) __asm__("FUN_088bcaa0");
int ddConvert088bcb34(const int &v) __asm__("FUN_088bcb34");
int ddConvert088bcb6c(const int &v) __asm__("FUN_088bcb6c");
int ddFrameToDDP(const int &frame) __asm__("FUN_088bcc54");
int ddConvert088bcdcc(const int &v) __asm__("FUN_088bcdcc");
int ddConvert088bcf94(char *self) __asm__("FUN_088bcf94");
int ddBcdToInt(unsigned int bcd) __asm__("FUN_088bcffc");
int ddConvert088bd048(const unsigned char &v) __asm__("FUN_088bd048");
int ddConvert088bd098(const unsigned char &v) __asm__("FUN_088bd098");
int ddConvert088bd0dc(char *self) __asm__("FUN_088bd0dc");
int ddConvert088bd138(char *self) __asm__("FUN_088bd138");
int ddConvert088bd190(const int &v) __asm__("FUN_088bd190");
int ddConvert088bd1b0(const unsigned int &v) __asm__("FUN_088bd1b0");
int ddConvert088bd3b4(const unsigned char &v) __asm__("FUN_088bd3b4");
int ddConvert088bd3d8(unsigned int v) __asm__("FUN_088bd3d8");
int ddConvert088bd460(int v) __asm__("FUN_088bd460");

int ddConvert088bcaa0(const int &v)
{
    switch (v) {
    case 1:
        return 1;
    case 2:
        return 2;
    case 3:
        return 3;
    case 4:
        return 4;
    case 5:
        return 5;
    case 6:
        return 6;
    }
    return 0;
}

int ddConvert088bcb34(const int &v)
{
    switch (v) {
    case 1:
        return 6;
    case 2:
        return 7;
    case 3:
        return 8;
    case 4:
        return 9;
    }
    return 0xff;
}

int ddConvert088bcb6c(const int &v)
{
    switch (v) {
    case 1:
        return 1;
    case 2:
        return 2;
    case 3:
        return 3;
    case 4:
        return 4;
    }
    return 0;
}

int ddFrameToDDP(const int &frame)
{
    int r;
    switch (frame) {
    case 1:
        r = 1;
        break;
    case 2:
        r = 2;
        break;
    case 3:
        r = 3;
        break;
    default:
        r = 0;
        break;
    }
    return r;
}

int ddConvert088bcdcc(const int &v)
{
    int r;
    switch (v) {
    case 1:
        r = 1;
        break;
    case 2:
        r = 2;
        break;
    case 3:
        r = 3;
        break;
    default:
        r = 0;
        break;
    }
    return r;
}

int ddConvert088bcf94(char *self)
{
    int r;
    switch (((CDDValue *)(self + 0x1a8))->get()) {
    case 0:
        r = 1;
        break;
    case 3:
        r = 2;
        break;
    case 7:
        r = 3;
        break;
    case 11:
        r = 4;
        break;
    case 19:
        r = 5;
        break;
    case 65:
        r = 6;
        break;
    case 67:
        r = 7;
        break;
    default:
        r = 0;
        break;
    }
    return r;
}

int ddBcdToInt(unsigned int bcd)
{
    int result = 0;
    int factor = 1;
    for (unsigned char i = 0; i < 8; i++) {
        unsigned int digit = (bcd >> (i * 4)) & 15;
        if (digit > 9)
            return -1;
        result += digit * factor;
        factor *= 10;
    }
    return result;
}

int ddConvert088bd048(const unsigned char &v)
{
    if (v == 0xff)
        return 1;
    switch (v & 7) {
    case 0:
        return 2;
    case 1:
        return 3;
    case 2:
        return 4;
    case 3:
        return 5;
    case 4:
        return 6;
    case 5:
        return 7;
    case 6:
        return 8;
    }
    return 0;
}

int ddConvert088bd098(const unsigned char &v)
{
    if (v == 0xff)
        return 1;
    switch ((v & 0x18) >> 3) {
    case 0:
        return 2;
    case 1:
        return 3;
    case 2:
        return 4;
    case 3:
        return 5;
    }
    return 0;
}

int ddConvert088bd0dc(char *self)
{
    int r;
    switch (((CDDValue *)(self + 0x238))->get()) {
    case 1:
        r = 2;
        break;
    case 2:
        r = 3;
        break;
    case 3:
        r = 4;
        break;
    case 4:
        r = 5;
        break;
    case 5:
        r = 6;
        break;
    case 6:
        r = 7;
        break;
    case 0xff:
        r = 1;
        break;
    default:
        r = 0;
        break;
    }
    return r;
}

int ddConvert088bd138(char *self)
{
    int r;
    switch (((CDDValue *)(self + 0x2b0))->get()) {
    case 1:
        r = 1;
        break;
    case 2:
        r = 2;
        break;
    case 4:
        r = 3;
        break;
    case 8:
        r = 4;
        break;
    case 16:
        r = 5;
        break;
    case 24:
        r = 6;
        break;
    default:
        r = 0;
        break;
    }
    return r;
}

int ddConvert088bd190(const int &v)
{
    switch (v) {
    case 0:
        return 1;
    case 1:
        return 2;
    }
    return 0;
}

int ddConvert088bd1b0(const unsigned int &v)
{
    switch (v) {
    case 0:
        return 1;
    case 1:
        return 2;
    case 2:
        return 3;
    case 4:
        return 4;
    case 5:
        return 5;
    }
    return 0;
}

int ddConvert088bd3b4(const unsigned char &v)
{
    switch (v) {
    case 6:
        return 1;
    case 32:
        return 2;
    }
    return 0;
}

int ddConvert088bd3d8(unsigned int v)
{
    switch (v) {
    case 1:
        return 1;
    case 2:
        return 2;
    case 3:
        return 3;
    case 4:
        return 4;
    case 5:
        return 5;
    case 6:
        return 6;
    case 16:
        return 7;
    case 17:
        return 8;
    case 18:
        return 9;
    case 19:
        return 10;
    case 20:
        return 11;
    case 21:
        return 12;
    case 22:
        return 13;
    case 23:
        return 14;
    case 24:
        return 15;
    case 25:
        return 16;
    case 26:
        return 17;
    case 27:
        return 18;
    }
    return 0;
}

int ddConvert088bd460(int v)
{
    int r;
    switch (v) {
    case 0:
        r = 1;
        break;
    case 2:
        r = 2;
        break;
    case 48:
        r = 3;
        break;
    case 50:
        r = 4;
        break;
    case 52:
        r = 5;
        break;
    case 56:
        r = 6;
        break;
    case 62:
        r = 7;
        break;
    case 54:
        r = 8;
        break;
    case 220:
        r = 9;
        break;
    case 222:
        r = 10;
        break;
    case 224:
        r = 11;
        break;
    case 226:
        r = 12;
        break;
    case 228:
        r = 13;
        break;
    case 144:
        r = 14;
        break;
    case 148:
        r = 15;
        break;
    default:
        r = 0;
        break;
    }
    return r;
}

extern const char strNotShown[] __asm__("s_096994cc");
extern const char strShown[] __asm__("s_096994d8");
extern const char strUndefined[] __asm__("s_096994e0");
extern const char strList[] __asm__("s_096996bc");
extern const char strStatusLine[] __asm__("s_096996c4");
extern const char strRgi[] __asm__("d_09699438");

const char *ddShownName(int, const int *p) __asm__("FUN_088bd1ec");
const char *ddFrameName(int, const int *p) __asm__("FUN_088bd374");

const char *ddShownName(int, const int *p)
{
    switch (*p) {
    case 1:
        return strNotShown;
    case 2:
        return strShown;
    default:
        return strUndefined;
    }
}

const char *ddFrameName(int, const int *p)
{
    switch (*p) {
    case 1:
        return strStatusLine;
    case 2:
        return strList;
    case 3:
        return strRgi;
    default:
        return strUndefined;
    }
}
