/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/hydra */
/* asmtree-syms: _ZN14CGTileAccessorC1ERKS_=0x0925a604 _Z10atomic_addPVjj=0x0804992c */
#include "CGCollector.h"

extern const char s_CGTileAccessor_cpp[] __asm__("s_099f765c");

class CGTileAccessor {
public:
    CGTileAccessor(const CGTileAccessor &other);
    CGTileAccessor &operator=(const CGTileAccessor &other) __asm__("FUN_0925a66c");

private:
    enum { FirstValidAddress = 20481 };

    CGTile *m_tile;
};

CGTileAccessor::CGTileAccessor(const CGTileAccessor &other) : m_tile(other.m_tile)
{
    if (!m_tile)
        hbAssertFailed(43, s_CGTileAccessor_cpp);
    m_tile->addExternalReference();
}

CGTileAccessor &CGTileAccessor::operator=(const CGTileAccessor &other)
{
    if (m_tile != other.m_tile) {
        if ((unsigned)m_tile < FirstValidAddress)
            hbAssertFailed(62, s_CGTileAccessor_cpp);
        if ((unsigned)other.m_tile < FirstValidAddress)
            hbAssertFailed(63, s_CGTileAccessor_cpp);
        m_tile->releaseExternal();
        m_tile = other.m_tile;
        m_tile->addExternalReference();
    }
    return *this;
}
