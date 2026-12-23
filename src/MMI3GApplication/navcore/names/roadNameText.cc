/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-defer-pop */
/* asmtree-syms: strncpy=0x0804b1ac strchr=0x0804ce00 */
struct SRoadName {
    int m_unknown0;
    unsigned m_level : 16;
    unsigned m_kind : 3;
    unsigned m_isSelected : 1;
    unsigned m_unused : 12;
};

struct SRoadNameTable {
    SRoadName **m_names;
    int m_unknown4;
    unsigned m_count;
};

enum { ID_COUNT = 233 };
enum { NO_HEADING = 0, HEADING_EAST = 1, HEADING_NORTH = 2, HEADING_WEST = 3, HEADING_SOUTH = 4 };

extern const unsigned char s_characterTypes[] __asm__("d_098758f5");
extern const signed char s_bitCounts[] __asm__("d_098a2f18");

extern "C" char *strncpy(char *to, const char *from, unsigned size);
extern "C" char *strchr(const char *text, int character);

int isKnownId(int id) __asm__("FUN_08edb8a0");
unsigned short roadFlags(int id) __asm__("FUN_08edb928");
unsigned short parseNumber(const char *text, int mode, int *length) __asm__("FUN_08edb5e0");
unsigned tableSize(int kind, unsigned count) __asm__("FUN_08edb474");
int countBits(const unsigned char *data, unsigned size, unsigned limit) __asm__("FUN_08edb590");
char *copyText(char *to, const char *from, int size) __asm__("FUN_08edb6a0");
char *appendText(char *to, const char *from, int size) __asm__("FUN_08edb6e4");
void clearSelection(SRoadNameTable *table, unsigned level) __asm__("FUN_08edb860");
int isReadable(int id) __asm__("FUN_08edb8b8");
int hasRoadFlags(int id, unsigned flags) __asm__("FUN_08edbf30");
int headingOf(const char *text) __asm__("FUN_08edbffc");
int headingIndex(int kind) __asm__("FUN_08edce74");

static inline int hasBits(int value, int bits)
{
    return value & bits;
}

static inline int areBoth(int first, int second)
{
    return first & second;
}

unsigned tableSize(int kind, unsigned count)
{
    switch (kind) {
    case 1:
    case 2:
    case 3:
    case 4:
        if (count > 20)
            count = 20;
        break;
    case 5:
        if (count > 18)
            count = 18;
        break;
    }
    return count;
}

int countBits(const unsigned char *data, unsigned size, unsigned limit)
{
    const unsigned char *end = data + size;
    const signed char *bitCounts = s_bitCounts;
    unsigned count = 0;
    while (areBoth(data < end, count < limit)) {
        unsigned value = *data++;
        count += bitCounts[value & 15];
        count += bitCounts[value >> 4];
    }
    return count;
}

char *copyText(char *to, const char *from, int size)
{
    if (areBoth(to != 0, size != 0)) {
        if (from) {
            strncpy(to, from, size);
            to[size - 1] = 0;
        } else {
            *to = 0;
        }
    }
    return to;
}

char *appendText(char *to, const char *from, int size)
{
    if (areBoth(to != 0, size != 0)) {
        char *end = to;
        while (*end) {
            if (--size == 0)
                return to;
            end++;
        }
        copyText(end, from, size);
    }
    return to;
}

void clearSelection(SRoadNameTable *table, unsigned level)
{
    for (unsigned i = 0; i < table->m_count; i++) {
        SRoadName *name = table->m_names[i];
        if (name->m_level >= level)
            name->m_isSelected = 0;
    }
}

int isReadable(int id)
{
    int result = 0;
    if (isKnownId(id) && areBoth((unsigned)(id - 1) > 1, id != 3))
        result = 1;
    return result;
}

int hasRoadFlags(int id, unsigned flags)
{
    return (roadFlags(id) & flags) != 0;
}

static inline int headingFrom(char letter)
{
    switch (letter) {
    case 'E':
        return HEADING_EAST;
    case 'N':
        return HEADING_NORTH;
    case 'W':
        return HEADING_WEST;
    case 'S':
        return HEADING_SOUTH;
    }
    return NO_HEADING;
}

int headingOf(const char *text)
{
    int heading = NO_HEADING;
    const char *name;
    for (;; text = name) {
        const char *found = strchr(text, ';');
        if (!found)
            break;
        name = found + 1;
        if (*name != 'D')
            continue;
        const char *value = name + 1;
        if (*value != '=')
            continue;
        value++;
        heading = headingFrom(*value);
    }
    return heading;
}

int headingIndex(int kind)
{
    switch (kind) {
    case 26:
        return 1;
    case 25:
        return 2;
    case 38:
        return 3;
    case 39:
        return 4;
    }
    return 0;
}

unsigned short parseNumber(const char *text, int mode, int *length)
{
    int count = 0;
    unsigned short number = 0;
    int hasDigits = 0;
    if (length)
        *length = count;
    while (*text == ' ') {
        text++;
        count++;
    }
    while (*text) {
        unsigned short digit = *text - '0';
        if (digit > 9) {
            if (length)
                *length = count;
            if (!hasDigits)
                return 0;
            if (mode > 1)
                return number;
            if (hasBits(s_characterTypes[(unsigned char)*text], 3) || hasBits(s_characterTypes[(unsigned char)*text] >> 3, 1) || *text == ';' || (mode && *text == '-'))
                break;
            return 0;
        }
        text++;
        hasDigits = 1;
        count++;
        number = number * 10 + digit;
    }
    return number;
}
