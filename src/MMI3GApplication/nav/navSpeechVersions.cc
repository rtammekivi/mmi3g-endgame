/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
extern const char emptyText[] __asm__("s_0946acd0");
extern const char deutsch[] __asm__("s_0946ad1c");
extern const char n3[] __asm__("s_0946ad24");
extern const char n1[] __asm__("s_0946ad28");
extern const char n0[] __asm__("s_0946ad2c");
extern const char n0133[] __asm__("s_0946ad30");
extern const char n20051025[] __asm__("s_0946ad38");
extern const char emptyText2[] __asm__("s_0946c3d4");
extern const char englischUsa[] __asm__("s_0946c3d8");
extern const char n32[] __asm__("s_0946c3e8");
extern const char n12[] __asm__("s_0946c3ec");
extern const char n02[] __asm__("s_0946c3f0");
extern const char n0014[] __asm__("s_0946c3f4");
extern const char n200510252[] __asm__("s_0946c3fc");

const char *germanVersion(int kind, int variant) __asm__("FUN_082d3754");
const char *americanVersion(int kind, int variant) __asm__("FUN_082d5284");

const char *germanVersion(int kind, int variant)
{
    if (kind == 0) {
        switch (variant) {
        case 1:
        valid:
            return (const char *)1;
        case 2:
            goto valid;
        }
    }
    const char *text = emptyText;
    switch (kind) {
    case 1:
        text = deutsch;
        break;
    case 2:
        text = n3;
        break;
    case 3:
        text = n1;
        break;
    case 4:
        text = n0;
        break;
    case 5:
        text = n0;
        break;
    case 6:
        text = n0133;
        break;
    case 7:
        text = n20051025;
        break;
    }
    return text;
}

const char *americanVersion(int kind, int variant)
{
    if (kind == 0) {
        switch (variant) {
        case 1:
        valid:
            return (const char *)1;
        case 2:
            goto valid;
        }
    }
    const char *text = emptyText2;
    switch (kind) {
    case 1:
        text = englischUsa;
        break;
    case 2:
        text = n32;
        break;
    case 3:
        text = n12;
        break;
    case 4:
        text = n02;
        break;
    case 5:
        text = n02;
        break;
    case 6:
        text = n0014;
        break;
    case 7:
        text = n200510252;
        break;
    }
    return text;
}
