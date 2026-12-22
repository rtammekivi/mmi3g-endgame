/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
struct SPosition {
    int m_x;
    int m_y;
};

struct SVectorItem {
    short m_0;
    char m_2[2];
    short m_heading;
    char m_6[2];
    SPosition m_position;
    char m_10[4];
    int m_id;
    char m_18[40];
    int m_kind;
    char m_44[12];
    int m_flags;
};

struct SVectorRef {
    char m_0[6];
    short m_from;
    short m_to;
    char m_a[194];
    short m_heading;
};

inline int flagsOf(const SVectorItem *item, int mask)
{
    return item->m_flags & mask;
}


extern int s_errorTrace[] __asm__("d_09cb7b74");

extern const char isDagewesenTmpCountMaxtmpvids[] __asm__("s_09468624");

void rgTrace(void *context, const char *format, ...) __asm__("FUN_08e832b0");
int rotateHeading(void *self, short heading, short from, short to) __asm__("FUN_082c8cb8");
int findKey(void *list, unsigned int *key, int (*compare)(), int start) __asm__("FUN_082c90c4");
int compareKeys() __asm__("FUN_082c8ba0");
unsigned int keyCount(void *list) __asm__("FUN_082c8bca");
unsigned int keyCapacity(void *list) __asm__("FUN_082c8bde");
void addKey(void *list, const unsigned int *key) __asm__("FUN_082c8c30");

void averagePosition(void *const self, SPosition *position, const SPosition *other) __asm__("FUN_082c8e68");
void joinPosition(short *const count, SVectorItem *items, SPosition *position, int id) __asm__("FUN_082c8ea0");
int wasVisited(void *const list, unsigned int id, int kind) __asm__("FUN_082c9120");

void averagePosition(void *const self, SPosition *position, const SPosition *other)
{
    position->m_x = (position->m_x + other->m_x) / 2;
    position->m_y = (position->m_y + other->m_y) / 2;
}

void joinPosition(short *const count, SVectorItem *items, SPosition *position, int id)
{
    if (id & 32766) {
        for (short i = 0; i < *count; i++) {
            if (items[i].m_id == id) {
                items[i].m_flags |= 512;
                averagePosition(count, position, &items[i].m_position);
                break;
            }
        }
    }
}

int wasVisited(void *const list, unsigned int id, int kind)
{
    unsigned int key = id | (kind == 1);
    if (findKey(list, &key, compareKeys, 0) != -1)
        return 1;
    if (keyCount(list) >= keyCapacity(list)) {
        rgTrace(s_errorTrace, isDagewesenTmpCountMaxtmpvids);
        return 1;
    }
    addKey(list, &key);
    return 0;
}
