/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-builtin */
/* asmtree-syms: strlen=0x0804cc08 strncasecmp=0x0804c2bc strtol=0x0804a400 atoi=0x0804c9d8 */
extern "C" unsigned int strlen(const char *text);
extern "C" int strncasecmp(const char *left, const char *right, unsigned int size);
extern "C" long strtol(const char *text, char **end, int base);
extern "C" int atoi(const char *text);

extern const short *_Ctype __asm__("d_09a610f0");
extern char s_testText[160] __asm__("d_09cd1608");
extern int s_testNumber __asm__("d_09a32f7c");

extern const char par[] __asm__("s_0947b04c");
extern const char zfParLdLdLd[] __asm__("s_0947b054");
extern const char zfParLdLd[] __asm__("s_0947b06c");
extern const char zfVersionS[] __asm__("s_0947b07c");
extern const char all[] __asm__("s_0947b09c");
extern const char ld[] __asm__("s_0947b0a4");

int formatText(char *to, unsigned int size, const char *format, ...) __asm__("FUN_08e85840");
int printText(char *to, const char *format, ...) __asm__("FUN_08e85900");
int copyText(char *to, const char *from, unsigned int size) __asm__("FUN_08edb6a0");
void *routeState() __asm__("FUN_0829ab84");
int setParameter(void *state, int index, int value) __asm__("FUN_0829ac70");
int parameterAt(void *state, int index) __asm__("FUN_0829aca4");
const char *versionText() __asm__("FUN_082e69b8");
void playAll() __asm__("FUN_082d2d50");
int playSpeech(int kind, const char *text) __asm__("FUN_082d2fd0");
void finishSpeech() __asm__("FUN_082d31e0");
void speakTwice(int count) __asm__("FUN_082eed58");

const char *runParameterCommand(const char *text) __asm__("FUN_082e647c");
const char *runSpeechCommand(const char *text, int key) __asm__("FUN_082e65f4");
const char *runNumberCommand(const char *text, int key) __asm__("FUN_082e66ec");

static inline int hasType(int c, int mask)
{
    return _Ctype[(unsigned char)c] & mask;
}
const char *runParameterCommand(const char *text)
{
    if (text) {
        if (strlen(text) > 2 && strncasecmp(text + 2, par, 4) == 0) {
            const char *second = 0;
            text += 6;
            const char *first = text;
            if (*first) {
                for (; *text; text++) {
                    if (*text == '.')
                        second = text + 1;
                }
                if (*first) {
                    int index = strtol(first, 0, 10);
                    if (second && *second) {
                        int value = strtol(second, 0, 10);
                        if (index == 6) {
                            switch (value) {
                            default:
                                value = 1;
                                break;
                            case 1:
                                value = 2;
                                break;
                            case 2:
                                value = 3;
                                break;
                            }
                        }
                        int old = setParameter(routeState(), index, value);
                        int current = parameterAt(routeState(), index);
                        formatText(s_testText, 160, zfParLdLdLd, index, old, current);
                    } else {
                        int current = parameterAt(routeState(), index);
                        formatText(s_testText, 160, zfParLdLd, index, current);
                    }
                    return s_testText;
                }
            }
        }
        formatText(s_testText, 160, zfVersionS, versionText());
        return s_testText;
    }
    return 0;
}
const char *runSpeechCommand(const char *text, int key)
{
    if (text) {
        while (*text) {
            if (hasType(*text, 324) || hasType(*text, 8))
                break;
            text++;
        }
        while ((_Ctype[(unsigned char)*text] & 324) || *text == '.')
            text++;
        copyText(s_testText, text, 160);
    } else if (!hasType(key, 32)) {
        return 0;
    }
    for (unsigned int i = 0; i <= 159; i++) {
        if (s_testText[i] == '.')
            s_testText[i] = ' ';
    }
    const char *result;
    if (!*s_testText) {
        playAll();
        result = all;
    } else {
        playSpeech(0, s_testText);
        result = s_testText;
    }
    finishSpeech();
    return result;
}
const char *runNumberCommand(const char *text, int key)
{
    if (text) {
        while (*text) {
            if (hasType(*text, 324) || hasType(*text, 8) || hasType(*text, 32))
                break;
            text++;
        }
        while (hasType(*text, 324) || hasType(*text, 8))
            text++;
        s_testNumber = atoi(text);
        key = '4';
    }
    if (*s_testText)
        s_testNumber = atoi(s_testText);
    switch (key) {
    case '1':
        s_testNumber += 20;
        break;
    case '2':
        s_testNumber += 5;
        break;
    case '3':
        s_testNumber++;
        break;
    case '5':
        s_testNumber--;
        break;
    case '6':
        s_testNumber -= 5;
        break;
    case '7':
        s_testNumber -= 20;
        break;
    case '4':
        break;
    default:
        return 0;
    }
    while (s_testNumber < 0)
        s_testNumber += 1000;
    while (s_testNumber > 999)
        s_testNumber -= 1000;
    if (hasType(key, 32)) {
        speakTwice(s_testNumber);
        finishSpeech();
        printText(s_testText, ld, s_testNumber);
        return s_testText;
    }
    return 0;
}
