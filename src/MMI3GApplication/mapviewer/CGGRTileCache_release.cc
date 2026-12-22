/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */

class CGGRTileLock {
public:
    void lock() __asm__("FUN_08d0f5f0");
    void unlock() __asm__("FUN_08d0f6b0");

private:
    int m_lock;
};

struct SGGRTileOwner {
    int m_owner[2];
    CGGRTileLock m_lock;
};

struct SGGRTile {
    SGGRTileOwner *m_owner;
    char m_tile[232];
    int m_cacheEntry;
    char m_state[64];
    int m_key;
};

class CGGRTileCache {
public:
    void release(SGGRTile *tile) __asm__("FUN_092d20c4");

private:
    int hash(int key) __asm__("FUN_092d1da8");
    int find(int hash) __asm__("FUN_092d1dcc");
    void remove(int index, SGGRTile *tile) __asm__("FUN_092d2040");
};

void CGGRTileCache::release(SGGRTile *tile)
{
    int index = find(hash(tile->m_key));
    tile->m_owner->m_lock.lock();
    remove(index, tile);
    tile->m_owner->m_lock.unlock();
    tile->m_cacheEntry = 0;
}
