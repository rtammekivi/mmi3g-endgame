/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN19CGNamingTileDataPtrD1Ev=0x0925a654 */
class CGNamingTileDataPtr {
public:
    ~CGNamingTileDataPtr();

private:
    void *m_data;
};

struct SG2DNamingTile {
    int m_0[4];
    CGNamingTileDataPtr m_data;
    int m_20[12];
};

void destroyNamingTiles(SG2DNamingTile *tiles, int count) __asm__("FUN_09313a78");

void destroyNamingTiles(SG2DNamingTile *tiles, int count)
{
    if (tiles) {
        for (SG2DNamingTile *tile = tiles + count; tiles != tile;)
            (--tile)->~SG2DNamingTile();
    }
}
