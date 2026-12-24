/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
/* asmtree-syms: sscanf=0x0804b4d8 */
extern "C" int sscanf(const char *text, const char *format, ...);

extern const char g_numberFormat[] __asm__("d_09a1e524");

enum {
    DETAIL_TYPE = 0x1,
    DETAIL_ROUTE = 0x2,
    DETAIL_PLACE = 0x4,
    DETAIL_FLAG = 0x8,
    DETAIL_WAY = 0x10,
    DETAIL_NUMBER = 0x20,
    DETAIL_MARK = 0x40,
    DETAIL_TIME = 0x80,
    DETAIL_PHONE = 0x100,
    DETAIL_AREA = 0x200,
    DETAIL_NAME = 0x400,
    DETAIL_POSITION = 0x800,
    DETAIL_ADDRESS = 0x2000,
    DETAIL_PAIR = 0x4000
};

static inline int isWordCharacter(int character)
{
    return character && character != ' ';
}

unsigned parseDetailFlags(const char *text) __asm__("FUN_0938af90");

unsigned parseDetailFlags(const char *text)
{
    unsigned flags = 0;
    if (text) {
        while (*text) {
            while (*text == ' ')
                text++;
            if (*text) {
                int kind;
                if (sscanf(text, g_numberFormat, &kind) == 1) {
                    switch (kind) {
                    case 0x7b:
                        flags |= DETAIL_ROUTE;
                        break;
                    case 0x103:
                        flags |= DETAIL_PLACE;
                        break;
                    case 0x7c:
                        flags |= DETAIL_TYPE;
                        break;
                    case 0x7f:
                        flags |= DETAIL_NAME;
                        break;
                    case 0x500:
                        flags |= DETAIL_FLAG;
                        break;
                    case 0x107:
                        flags |= DETAIL_WAY;
                        break;
                    case 0x117:
                        flags |= DETAIL_NUMBER;
                        break;
                    case 0x106:
                        flags |= DETAIL_MARK;
                        break;
                    case 0x11a:
                        flags |= DETAIL_PHONE;
                        break;
                    case 0x208:
                        flags |= DETAIL_ADDRESS;
                        break;
                    case 0x209:
                        flags |= DETAIL_PAIR;
                        break;
                    case 0x11b:
                        flags |= DETAIL_TIME;
                        break;
                    case 0x204:
                        flags |= DETAIL_AREA;
                        break;
                    case 2:
                    case 3:
                        flags |= DETAIL_POSITION;
                        break;
                    }
                }
                while (isWordCharacter(*text))
                    text++;
            }
        }
    }
    return flags;
}
