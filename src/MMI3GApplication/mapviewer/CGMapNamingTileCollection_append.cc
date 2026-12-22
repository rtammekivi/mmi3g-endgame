/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

extern const char namingTileCollectionFile[] __asm__("s_09a0133c");

class CGNamingTileData;

extern CGNamingTileData emptyNamingTileData __asm__("d_09d838a0");

class CGNamingTileDataPtr {
public:
    CGNamingTileDataPtr &operator=(const CGNamingTileDataPtr &other) __asm__("FUN_0925a66c");
    bool isNull() const { return m_data == 0; }
    int isValid() const
    {
        if (isNull()) {
            hbAssertFailed(527, namingTileCollectionFile);
            return false;
        }
        return m_data != &emptyNamingTileData;
    }

private:
    CGNamingTileData *m_data;
};

struct CGNamingTileExtent {
    int m_0[4];
};

class CGNamingTileBounds {
public:
    CGNamingTileBounds &operator=(const CGNamingTileExtent &extent) __asm__("FUN_080bbd40");

private:
    int m_0[8];
};

struct CGNamingTileId {
    int m_column;
    int m_row;
};

class CGNamingTile {
public:
    int m_level;
    CGNamingTileId m_id;
    int m_scale;
    CGNamingTileDataPtr m_data;
    CGNamingTileExtent m_extent;
    int m_firstName;
    int m_nameCount;
    int m_flags;
    int m_48[4];
    int m_priority;
};

class CGNamingTileEntry {
public:
    int m_0;
    int m_4;
    int m_8;
    int m_flags;
    int m_enabled[2];
    int m_first[2];
    int m_count[2];
    int m_firstName;
    int m_nameCount;
    int m_scale;
    CGNamingTileBounds m_bounds;
    CGNamingTileId m_id;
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
    bool append(const CGNamingTile &tile) __asm__("FUN_092a2984");

private:
    enum {
        MAX_TILES = 150
    };

    unsigned short m_count;
    CGNamingTileDataPtr m_data[MAX_TILES];
    int m_604[MAX_TILES * 2];
    CGNamingTileEntry m_tiles[MAX_TILES];
};

bool CGMapNamingTileCollection::append(const CGNamingTile &tile)
{
    bool added = false;
    if (m_count < MAX_TILES) {
        if (tile.m_data.isValid()) {
            m_data[m_count] = tile.m_data;
            for (int i = 1; i >= 0; i--) {
                m_tiles[m_count].m_enabled[i] = 1;
                m_tiles[m_count].m_first[i] = 0;
                m_tiles[m_count].m_count[i] = 0;
            }
            m_tiles[m_count].m_bounds = tile.m_extent;
            m_tiles[m_count].m_scale = tile.m_scale;
            m_tiles[m_count].m_firstName = tile.m_firstName;
            m_tiles[m_count].m_nameCount = tile.m_nameCount;
            m_tiles[m_count].m_flags = tile.m_flags;
            m_tiles[m_count].m_id = tile.m_id;
            m_tiles[m_count].m_level = tile.m_level;
            m_tiles[m_count].m_offsetX = 0;
            m_tiles[m_count].m_offsetY = 0;
            m_tiles[m_count].m_0 = 0;
            m_tiles[m_count].m_4 = 0;
            m_tiles[m_count].m_8 = 0;
            m_tiles[m_count].m_factor = 1.0f;
            m_tiles[m_count].m_priority = tile.m_priority;
            m_tiles[m_count].m_108 = 0;
            m_tiles[m_count].m_110 = 0;
            m_count++;
            added = true;
        }
    }
    return added;
}
