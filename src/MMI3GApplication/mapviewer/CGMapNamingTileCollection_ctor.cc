/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN25CGMapNamingTileCollectionC1Ev=0x092a2820 _ZN15CGNamingTilePtrC1Ev=0x0925a5d0 _ZN15CGNamingTilePtrD1Ev=0x0925a654 _ZN13CGMapNameRectC1Ev=0x080bbd60 _ZdaPv=0x0807e79c __fpscr_values=0x09a61230 */
class CGNamingTilePtr {
public:
    CGNamingTilePtr();
    ~CGNamingTilePtr();
    CGNamingTilePtr &operator=(const CGNamingTilePtr &other) __asm__("FUN_0925a66c");

private:
    void *m_data;
};

class CGMapNameRect {
public:
    CGMapNameRect();
    CGMapNameRect &operator=(const CGMapNameRect &other) __asm__("FUN_080bbd40");

private:
    int m_0[4];
};

struct SGMapNamePair {
    SGMapNamePair() : m_first(0), m_second(0) {}
    SGMapNamePair &operator=(const SGMapNamePair &other)
    {
        m_first = other.m_first;
        m_second = other.m_second;
        return *this;
    }

    int m_first;
    int m_second;
};

struct SGMapNamingTile {
    int m_0;
    int m_4;
    int m_8;
    int m_flags;
    int m_enabled[2];
    unsigned m_first[2];
    unsigned char *m_marks[2];
    int m_firstName;
    int m_nameCount;
    int m_scale;
    CGMapNameRect m_bounds;
    int m_68;
    int m_72;
    int m_76;
    int m_80;
    unsigned long long m_id;
    int m_level;
    short m_offsetX;
    short m_offsetY;
    float m_factor;
    int m_priority;
    short m_108;
    short m_110;
};

class CGMapNamingTileCollection {
public:
    CGMapNamingTileCollection();
    ~CGMapNamingTileCollection();
    void remove(unsigned index) __asm__("FUN_092a2b84");

private:
    enum {
        MAX_TILES = 150
    };

    unsigned short m_count;
    CGNamingTilePtr m_data[MAX_TILES];
    SGMapNamePair m_604[MAX_TILES];
    SGMapNamingTile m_tiles[MAX_TILES];
};

CGMapNamingTileCollection::CGMapNamingTileCollection() : m_count(0)
{
    for (int i = MAX_TILES - 1; i >= 0; i--) {
        m_data[i] = CGNamingTilePtr();
        for (int j = 1; j >= 0; j--) {
            m_tiles[i].m_enabled[j] = 1;
            m_tiles[i].m_first[j] = 0;
            m_tiles[i].m_marks[j] = 0;
        }
        m_tiles[i].m_firstName = 0;
        m_tiles[i].m_nameCount = 0;
        m_tiles[i].m_scale = 4;
        m_tiles[i].m_0 = 0;
        m_tiles[i].m_flags = 0;
        m_tiles[i].m_4 = 0;
        m_tiles[i].m_8 = 0;
        m_tiles[i].m_offsetX = 0;
        m_tiles[i].m_offsetY = 0;
        m_tiles[i].m_72 = 0;
        m_tiles[i].m_68 = 0;
        m_tiles[i].m_factor = 1.0f;
        m_tiles[i].m_priority = 256;
        m_tiles[i].m_id = 0;
        m_tiles[i].m_level = 0;
        m_tiles[i].m_108 = 0;
        m_tiles[i].m_110 = 0;
        m_604[i] = SGMapNamePair();
    }
}

void CGMapNamingTileCollection::remove(unsigned index)
{
    if (m_count > index) {
        for (int i = 1; i >= 0; i--) {
            delete[] m_tiles[index].m_marks[i];
            m_tiles[index].m_marks[i] = 0;
        }
        m_count--;
        if (m_count) {
            m_data[index] = m_data[m_count];
            m_tiles[(unsigned short)index] = m_tiles[m_count];
        }
        m_tiles[m_count].m_id = 0;
        m_tiles[m_count].m_level = 0;
    }
}
