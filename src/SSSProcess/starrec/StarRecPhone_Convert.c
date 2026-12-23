/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */

extern const char xsampa_longs[] __asm__("s_08179ee0");
extern const char xsampa_vowels[] __asm__("s_08179ec4");
extern const char xsampa_nasals[] __asm__("s_08179ed0");

int Utf8_Next(const char **in, unsigned int *code) __asm__("FUN_081130cc");
int StarRecPhone_Convert(char *to, const char *text, int language) __asm__("FUN_0810063c");

#define XSAMPA_UNKNOWN (-0xffff)

static inline int GetSymbol(unsigned int code)
{
    switch (code) {
    case 0xe6:
        return '{';
    case 0xe7:
        return 'C';
    case 0xf0:
        return 'D';
    case 0xf8:
        return '2';
    case 0x14b:
        return 'N';
    case 0x153:
        return '9';
    case 0x250:
        return '6';
    case 0x251:
        return 'A';
    case 0x252:
        return 'Q';
    case 0x254:
        return 'O';
    case 0x259:
        return '@';
    case 0x25b:
        return 'E';
    case 0x25c:
        return '3';
    case 0x261:
        return 'g';
    case 0x263:
        return 'G';
    case 0x265:
        return 'H';
    case 0x26a:
        return 'I';
    case 0x272:
        return 'J';
    case 0x273:
        return XSAMPA_UNKNOWN;
    case 0x280:
        return 'R';
    case 0x281:
        return 'R';
    case 0x283:
        return 'S';
    case 0x289:
        return '}';
    case 0x28a:
        return 'U';
    case 0x28c:
        return 'V';
    case 0x28e:
        return 'L';
    case 0x28f:
        return 'Y';
    case 0x292:
        return 'Z';
    case 0x294:
        return '?';
    case 0x2a4:
        return 1;
    case 0x2a7:
        return 2;
    case 0x2c8:
        return 0;
    case 0x2cc:
        return 0;
    case 0x2d0:
        return ':';
    case 0x2de:
        return 'r';
    case 0x2ec:
        return '4';
    case 0x303:
        return '~';
    case 0x329:
        return '=';
    case 0x361:
        return 0;
    case 0x3b2:
        return 'B';
    case 0x3b4:
        return 'D';
    case 0x3b5:
        return 'E';
    case 0x3b8:
        return 'T';
    case 0x2040:
        return 0;
    }
    return code;
}

int StarRecPhone_Convert(char *to, const char *text, int language)
{
    struct {
        const char *in;
        unsigned int code;
        char *out;
    } state;
    char next;

    state.in = text;
    state.out = to;
    for (next = *state.in; next != 0; next = *state.in) {
        int symbol;
        int lang;
        int err;
        char *p;
        const char *s;

        if (Utf8_Next(&state.in, &state.code) == 0)
            return 1;
        symbol = GetSymbol(state.code);
        lang = language;
        if (symbol == 0) {
            err = 0;
        } else if (symbol == XSAMPA_UNKNOWN) {
            err = 1;
        } else {
            p = state.out;
            if (symbol == 1) {
                *p++ = 'd';
                *p++ = 'Z';
            } else if (symbol == 2) {
                *p++ = 't';
                *p++ = 'S';
            } else if (symbol == '.') {
                *p++ = '|';
            } else if (symbol == '4') {
                if (p[-1] == 't')
                    p[-1] = symbol;
            } else if (symbol == ':') {
                s = xsampa_longs;
                while (*s != 0) {
                    int c = *s++;

                    if (c == p[-1]) {
                        if (c == 'r') {
                            *p = p[-1];
                            p[-1] = ':';
                        } else {
                            *p = symbol;
                        }
                        p++;
                    }
                }
            } else if (symbol == '=') {
                if ((p[-1] >= 'l' && p[-1] <= 'n') || p[-1] == 'r') {
                    *p = p[-1];
                    p[-1] = symbol;
                    p++;
                }
            } else if (symbol == 'i' || symbol == 'u' || symbol == 'y') {
                if (p[-1] == 'a' || p[-1] == 'O')
                    symbol &= 0xdf;
                *p++ = symbol;
            } else if (symbol == 'r') {
                if (p[-1] == '@') {
                    p[-1] = '6';
                } else if (p[-1] == ')' && p[-2] == '@' && p[-3] == '(') {
                    p -= 3;
                    *p++ = '=';
                    *p++ = symbol;
                } else {
                    *p = symbol;
                    s = xsampa_vowels;
                    while (*s != 0) {
                        if (*s++ == p[-1]) {
                            *p = '6';
                            break;
                        }
                    }
                    p++;
                }
            } else if (symbol == '~') {
                s = xsampa_nasals;
                while (*s != 0) {
                    int c = *s++;

                    if (c == p[-1]) {
                        if (lang == 32 && (c == 'A' || c == 'E' || c == 'O'))
                            p[-1] |= 0x20;
                        *p++ = symbol;
                        break;
                    }
                }
            } else {
                *p++ = symbol;
            }
            state.out = p;
            err = 0;
        }
        if (err > 0)
            return 2;
    }
    *state.out = 0;
    return 0;
}
