/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/nav */
/* asmtree-syms: abs=0x0804cdac */

struct SGuidanceOptions;
struct SVarintTable {
    void *m_entries[16];
};
struct STextIter {
    int m_start;
    int m_end;
    int m_8[5];
};

extern SVarintTable shortTexts __asm__("d_09cb7bd4");
extern SVarintTable longTexts __asm__("d_09cb7c1c");
extern char tableMutex[] __asm__("d_09cb7c14");

SGuidanceOptions *currentOptions() __asm__("FUN_0829ab84");
int isSymbolOutput(SGuidanceOptions *options) __asm__("FUN_0829ad00");
int lockTable(void *mutex) __asm__("FUN_08e88e3c");
int lockTableWait(void *mutex, int timeout) __asm__("FUN_08e88eec");
int unlockTable(void *mutex) __asm__("FUN_08e88ea8");
int findEntry(void *entry, void *buffer, int size, int offset, STextIter *iter) __asm__("FUN_082afc48");
int nextEntry(STextIter *iter) __asm__("FUN_082afdac");
int readText(void **table, void *buffer, int size, int offset, int *length) __asm__("FUN_082b0178");
void setMeters(int target, int meters) __asm__("FUN_082afa08");
extern "C" int abs(int value);

int headingDistance(int first, int second) __asm__("FUN_082afd5c");
int maneuverSymbol(int maneuver) __asm__("FUN_082afef8");
int headingToByte(int degrees) __asm__("FUN_082aff94");
int readVarint(const unsigned char **data, int *length) __asm__("FUN_082afff4");
int readLongText(void *buffer, short size, short offset, int *length, int *value) __asm__("FUN_082b025c");
int readShortText(void *buffer, short size, short offset, int *length) __asm__("FUN_082b02d4");
void setMetersFromYards(int yards) __asm__("FUN_082afa34");
void setMetersFromMiles(int kilometers, int miles) __asm__("FUN_082afa74");

void setMetersFromYards(int yards)
{
    setMeters(yards, (int)(yards * 0.9144 + 0.49));
}

void setMetersFromMiles(int kilometers, int miles)
{
    setMeters(kilometers * 1000, (int)(miles * 1760 * 0.9144 + 0.49));
}

int headingDistance(int first, int second)
{
    if (!isSymbolOutput(currentOptions()))
        return 0;
    unsigned int distance = abs(first - second);
    if (distance > 128)
        distance = 256 - distance;
    return distance;
}

int maneuverSymbol(int maneuver)
{
    if (!isSymbolOutput(currentOptions()))
        return 0;
    switch (maneuver) {
    case 1:
        return 1;
    case 2:
        return 2;
    case 3:
        return 3;
    case 5:
        return 6;
    case 6:
        return 7;
    case 7:
        return 10;
    case 9:
        return 4;
    case 10:
        return 4;
    case 11:
        return 6;
    case 14:
        return 5;
    case 8:
        return 5;
    case 17:
        return 6;
    case 18:
        return 7;
    case 20:
        return 8;
    case 21:
        return 5;
    case 23:
        return 11;
    default:
        return 0;
    }
}

int headingToByte(int degrees)
{
    if (!isSymbolOutput(currentOptions()))
        return 0;
    if (degrees < 0)
        return degrees;
    degrees += 90;
    return (unsigned char)((degrees * 256 + 127) / 360);
}

int readVarint(const unsigned char **data, int *length)
{
    if (!isSymbolOutput(currentOptions()))
        return 0;
    const unsigned char *next = *data;
    int left = *length;
    unsigned int value = 0;
    unsigned int byte;
    if (left > 0) {
        do {
            value <<= 7;
            byte = *next++;
            value |= byte & 0x7f;
            left--;
        } while (left > 0 && ((byte >> 7) & 1));
    }
    *data = next;
    *length = left;
    return value;
}

int readText(void **table, void *buffer, int size, int offset, int *length)
{
    if (!isSymbolOutput(currentOptions()))
        return 0;
    int result = 0;
    size = headingToByte(size);
    offset = headingToByte(offset);
    lockTable(tableMutex);
    lockTableWait(tableMutex, -1);
    int i = 15;
    while (*table) {
        STextIter iter;
        if (findEntry(*table, buffer, size, offset, &iter)) {
            while (!result && nextEntry(&iter)) {
                result = iter.m_start;
                *length = result ? iter.m_end - result : 0;
            }
        }
        table++;
        if (result || --i < 0)
            break;
    }
    unlockTable(tableMutex);
    return result;
}

int readLongText(void *buffer, short size, short offset, int *length, int *value)
{
    if (!isSymbolOutput(currentOptions()))
        return 0;
    const unsigned char *text = (const unsigned char *)readText(longTexts.m_entries, buffer, size, offset, length);
    if (text)
        *value = readVarint(&text, length);
    return (int)text;
}

int readShortText(void *buffer, short size, short offset, int *length)
{
    if (!isSymbolOutput(currentOptions()))
        return 0;
    return readText(shortTexts.m_entries, buffer, size, offset, length);
}
