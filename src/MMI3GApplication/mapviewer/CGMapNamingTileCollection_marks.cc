/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _Znaj=0x0807e760 _ZN25CGMapNamingTileCollectionD1Ev=0x092a2d28 _ZN15CGNamingTilePtrD1Ev=0x0925a654 */
void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

extern const char namingTileCollectionFile[] __asm__("s_09a0133c");

class CGNamingTilePtr {
public:
    CGNamingTilePtr();
    ~CGNamingTilePtr();

private:
    void *m_data;
};

struct SGMapNamingTile {
    SGMapNamingTile();
    ~SGMapNamingTile() {}

    int m_0[4];
    unsigned m_first[2];
    unsigned m_last[2];
    unsigned char *m_marks[2];
    int m_40[18];
};

class CGMapNamingTileCollection {
public:
    ~CGMapNamingTileCollection();
    void clear() __asm__("FUN_092a2ce8");
    void allocateMarks(unsigned index, int type, unsigned first, unsigned last) __asm__("FUN_092a2d88");
    void clearMarks(unsigned index, int type) __asm__("FUN_092a2e94");
    void mark(unsigned index, unsigned element, int type, int isMarked) __asm__("FUN_092a2f38");
    int isMarked(unsigned index, unsigned element, int type) const __asm__("FUN_092a2ff0");

private:
    unsigned short m_count;
    CGNamingTilePtr m_data[150];
    int m_604[300];
    SGMapNamingTile m_tiles[150];
};

static inline int isOther(int type, int first, int second)
{
    return type != first & type != second;
}

static inline void setBit(unsigned char *bits, unsigned index, int isSet)
{
    bits += index / 8;
    unsigned char mask = 1 << (index & 7);
    if (isSet)
        *bits |= mask;
    else
        *bits &= ~mask;
}

static inline int testBit(const unsigned char *bits, unsigned index)
{
    unsigned byte = index / 8;
    int mask = 1 << (index & 7);
    return (mask & bits[byte]) != 0;
}

CGMapNamingTileCollection::~CGMapNamingTileCollection()
{
    clear();
}

void CGMapNamingTileCollection::allocateMarks(unsigned index, int type, unsigned first, unsigned last)
{
    if (m_count > index) {
        if (isOther(type, 4, 6) && isOther(type, 12, 11))
            hbAssertFailed(210, namingTileCollectionFile);
        int kind = type != 6;
        if (m_tiles[index].m_marks[kind])
            hbAssertFailed(213, namingTileCollectionFile);
        int size = (last - first + 8) / 8;
        if (size) {
            m_tiles[index].m_marks[kind] = new unsigned char[size];
            if (m_tiles[index].m_marks[kind]) {
                m_tiles[index].m_first[kind] = first;
                m_tiles[index].m_last[kind] = last;
                while (--size >= 0)
                    m_tiles[index].m_marks[kind][size] = 0;
                return;
            }
        }
        m_tiles[index].m_first[kind] = 1;
        m_tiles[index].m_last[kind] = 0;
    }
}

void CGMapNamingTileCollection::clearMarks(unsigned index, int type)
{
    if (m_count > index) {
        if (isOther(type, 4, 6) && isOther(type, 12, 11))
            hbAssertFailed(244, namingTileCollectionFile);
        int kind = type != 6;
        if (m_tiles[index].m_marks[kind]) {
            int count = (m_tiles[index].m_last[kind] - m_tiles[index].m_first[kind] + 8) / 8;
            while (--count >= 0)
                m_tiles[index].m_marks[kind][count] = 0;
        }
    }
}

void CGMapNamingTileCollection::mark(unsigned index, unsigned element, int type, int isMarked)
{
    if (m_count > index) {
        if (isOther(type, 4, 6) && isOther(type, 12, 11))
            hbAssertFailed(270, namingTileCollectionFile);
        int kind = type != 6;
        if (m_tiles[index].m_marks[kind] && element <= m_tiles[index].m_last[kind] && element >= m_tiles[index].m_first[kind]) {
            setBit(m_tiles[index].m_marks[kind], element - m_tiles[index].m_first[kind], isMarked);
        }
    }
}

int CGMapNamingTileCollection::isMarked(unsigned index, unsigned element, int type) const
{
    int result = 1;
    if (index < m_count) {
        if (isOther(type, 4, 6) && isOther(type, 12, 11))
            hbAssertFailed(304, namingTileCollectionFile);
        int kind = type != 6;
        if (m_tiles[index].m_marks[kind] && element <= m_tiles[index].m_last[kind] && element >= m_tiles[index].m_first[kind]) {
            result = testBit(m_tiles[index].m_marks[kind], element - m_tiles[index].m_first[kind]);
        }
    }
    return result;
}
