/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-defer-pop */
/* asmtree-syms: strncpy=0x0804b1ac memcpy=0x08049910 */
struct SRtlSection {
    unsigned m_twid;
    int m_start;
    int m_end;
    unsigned m_flags;
};

enum { SECTION_LAST_BIT = 29, TRACE_MODULE = 8 };
enum { TEXT_START = 1, TEXT_LENGTH = 2, TEXT_GAP = 4 };
enum { TEXT_START_BIT = 0, TEXT_LENGTH_BIT = 1, TEXT_GAP_BIT = 2 };
enum { UNIT_KILOMETERS = 1, UNIT_YARDS = 2, UNIT_FEET = 3 };

extern SRtlSection s_sections[] __asm__("d_09d297d8");
extern char s_languages[] __asm__("d_09d297d0");
extern const char s_miles[] __asm__("s_098a04e0");
extern const char s_mileTenths[] __asm__("s_098a04e8");
extern const char s_threeQuarterMiles[] __asm__("s_098a04f4");
extern const char s_halfMile[] __asm__("s_098a04fc");
extern const char s_threeEighthMiles[] __asm__("s_098a0504");
extern const char s_quarterMile[] __asm__("s_098a050c");
extern const char s_eighthMile[] __asm__("s_098a0514");
extern const char s_feet[] __asm__("s_098a051c");
extern const char s_yards[] __asm__("s_098a0524");
extern const char s_kilometers[] __asm__("s_098a052c");
extern const char s_meters[] __asm__("s_098a0534");
extern const char s_kilometerTenths[] __asm__("s_098a053c");

extern "C" char *strncpy(char *to, const char *from, unsigned size);
int traceLevel(int module) __asm__("FUN_08e854cc");
int printText(char *text, int size, const char *format, ...) __asm__("FUN_08e85840");
int getSectionName(unsigned twid, const void *way, const void *languages, char *name, int size, const char *separator,
    int isTraced) __asm__("FUN_08ed210c");
int readSection(int index, int *length, unsigned short *flags) __asm__("FUN_08ed2cb0");
int getSectionTexts(int index, char *name, int nameKind, int nameSize, char *text, int textSize, int unit,
    const char *separator, const char *startText, const char *gapText, const char *defaultName)
    __asm__("FUN_08ed2d3c");

static inline int isEither(int first, int second)
{
    return first | second;
}

static inline int areBoth(int first, int second)
{
    return first & second;
}

static inline int hasBit(unsigned flags, int bit)
{
    return flags >> bit & 1;
}

static inline void copyText(char *to, const char *from, int size)
{
    strncpy(to, from, size);
    to[size - 1] = 0;
}

static inline void printMiles(char *text, int size, int length)
{
    printText(text, size, s_miles, (unsigned)(length * 163 + 0x1ffec) >> 18);
}

static inline void printMileTenths(char *text, int size, int length)
{
    int tenths = (unsigned)(length * 407 + 32560) >> 16;
    if (tenths < 10)
        tenths = 10;
    if (tenths > 99)
        tenths = 99;
    printText(text, size, s_mileTenths, tenths / 10, tenths % 10);
}

static inline void printRounded(char *text, int size, const char *format, int value)
{
    if (value > 94) {
        printText(text, size, format, (value + 50) / 100 * 100);
    } else {
        if (value < 10)
            value = 10;
        printText(text, size, format, (value + 5) / 10 * 10);
    }
}

static inline void printLength(char *text, int size, int length, int unit)
{
    if (isEither(text == 0, size == 0))
        return;
    *text = 0;
    switch (unit) {
    case UNIT_FEET:
        if (length > 15999)
            printMiles(text, size, length);
        else if (length > 1407)
            printMileTenths(text, size, length);
        else if (length > 1005)
            printText(text, size, s_threeQuarterMiles);
        else if (length > 703)
            printText(text, size, s_halfMile);
        else if (length > 502)
            printText(text, size, s_threeEighthMiles);
        else if (length > 301)
            printText(text, size, s_quarterMile);
        else if (length > 100)
            printText(text, size, s_eighthMile);
        else
            printRounded(text, size, s_feet, (unsigned)(length * 105) >> 5);
        break;
    case UNIT_YARDS:
        if (length > 15999)
            printMiles(text, size, length);
        else if (length > 1407)
            printMileTenths(text, size, length);
        else
            printRounded(text, size, s_yards, (unsigned)(length * 35) >> 5);
        break;
    case UNIT_KILOMETERS:
        if (length > 9949) {
            printText(text, size, s_kilometers, (unsigned)(length * 131 + 0xff59) >> 17);
        } else if (length > 94) {
            int tenths = (unsigned)(length * 82 + 4018) >> 13;
            if (tenths < 10) {
                printText(text, size, s_meters, tenths * 100);
            } else {
                if (tenths > 99)
                    tenths = 99;
                printText(text, size, s_kilometerTenths, tenths / 10, tenths % 10);
            }
        } else {
            if (length < 10)
                length = 10;
            printText(text, size, s_meters, (length + 5) / 10 * 10);
        }
        break;
    }
}

static inline int readSectionName(int index, char *name, int size, const char *separator)
{
    if (isEither(name == 0, size == 0))
        return -1;
    *name = 0;
    SRtlSection section = s_sections[index];
    if (!section.m_twid && hasBit(section.m_flags, SECTION_LAST_BIT))
        return -1;
    return getSectionName(section.m_twid, 0, s_languages, name, size, separator, traceLevel(TRACE_MODULE) != 0);
}

int getSectionTexts(int index, char *name, int nameKind, int nameSize, char *text, int textSize, int unit,
    const char *separator, const char *startText, const char *gapText, const char *defaultName)
{
    if (name)
        *name = 0;
    if (text)
        *text = 0;
    unsigned short flags;
    int error = readSectionName(index, name, nameSize, separator);
    int length;
    int result;
    if ((short)error) {
        if (areBoth(defaultName != 0, name != 0))
            copyText(name, defaultName, nameSize);
        result = -1;
    } else {
        result = 0;
    }
    readSection(index, &length, &flags);
    if (!startText)
        flags &= ~TEXT_START;
    if (!gapText)
        flags &= ~TEXT_GAP;
    if (flags & (TEXT_START | TEXT_GAP))
        flags &= ~TEXT_LENGTH;
    if (text) {
        if (startText && hasBit(flags, TEXT_START_BIT))
            copyText(text, startText, textSize);
        if (gapText && hasBit(flags, TEXT_GAP_BIT))
            copyText(text, gapText, textSize);
        if (hasBit(flags, TEXT_LENGTH_BIT))
            printLength(text, textSize, length, unit);
    }
    if (areBoth(name != 0, gapText != 0) && hasBit(flags, TEXT_GAP_BIT)) {
        copyText(name, gapText, nameSize);
        if (text)
            *text = 0;
        result = 0;
    }
    return result;
}
