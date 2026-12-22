/* cflags: -std=gnu99 -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-strict-aliasing -fno-rerun-cse-after-loop */

typedef struct {
    unsigned m_number : 18;
    unsigned m_direction : 2;
    unsigned m_reserved : 12;
} SXacDirectedLink;

typedef struct {
    unsigned m_low : 12;
    unsigned m_high : 20;
} SXacSplitWord;

typedef struct {
    int m_kind;
    int m_entries[3];
    unsigned m_count;
} SXacEntries;

typedef struct {
    char m_reserved0[0x10];
    unsigned m_flags;
    char m_reserved14[0x34 - 0x14];
    short m_angle;
    char m_direction;
} SXacPassedLink;

extern int g_routeMode __asm__("d_09a32d30");
extern short g_sequence __asm__("d_09a32d40");

int abs(int value);

void xacTurnLink(SXacDirectedLink *link) __asm__("FUN_08286fcc");
void xacSetLow(SXacSplitWord *word, unsigned value) __asm__("FUN_08287014");
int xacIsRouteMode(int kind) __asm__("FUN_08287b20");
int xacGetAnnouncementFlags(int kind) __asm__("FUN_08289c84");
int xacGetEntry(SXacEntries *entries, unsigned index) __asm__("FUN_0828a0a0");
int xacIsAgainstDirection(SXacPassedLink *link) __asm__("FUN_0828afcc");
int xacGetTurnAngle(SXacPassedLink *link, short angle) __asm__("FUN_0828b038");
int xacAbs(int value) __asm__("FUN_0828b0a8");
int xacCompareShorts(const short *left, const short *right) __asm__("FUN_0828b1d4");
short xacNextSequence(void) __asm__("FUN_0828b364");

void xacTurnLink(SXacDirectedLink *link)
{
    switch (link->m_direction) {
    case 1:
        link->m_direction = 2;
        break;
    case 2:
        link->m_direction = 1;
        break;
    }
}

void xacSetLow(SXacSplitWord *word, unsigned value)
{
    word->m_low = value;
}

int xacIsRouteMode(int kind)
{
    switch (kind) {
    case 0:
        return g_routeMode >= 0;
    case 1:
        return g_routeMode > 0;
    }
    return -1;
}

int xacGetAnnouncementFlags(int kind)
{
    switch (kind) {
    case 3:
        return 0x200c;
    case 12:
        return 0x200b;
    case 11:
        return 0x200a;
    case 0:
        return 0x2008;
    case 6:
        return 2;
    case 5:
        return 3;
    default:
        return 0x2000;
    }
}

int xacGetEntry(SXacEntries *entries, const unsigned index)
{
    int entry = 0;
    if (index < entries->m_count)
        entry = entries->m_entries[index];
    return entry;
}

int xacIsAgainstDirection(SXacPassedLink *const link)
{
    int result = 0;
    if ((link->m_flags & 0x18) == 0x18 || ((link->m_flags >> 3) & 3) - link->m_direction == 1)
        result = 1;
    return result;
}

int xacGetTurnAngle(SXacPassedLink *link, short angle)
{
    angle -= link->m_angle;
    if (angle > 180)
        return (short)(angle - 360);
    if (angle < -179)
        return (short)(angle + 360);
    return angle;
}

int xacAbs(int value)
{
    return abs(value);
}

int xacCompareShorts(const short *left, const short *right)
{
    if (*left < *right)
        return -1;
    if (*left == *right)
        return 0;
    return 1;
}

short xacNextSequence(void)
{
    g_sequence++;
    if ((g_sequence & 255) == 0)
        g_sequence++;
    return g_sequence;
}
