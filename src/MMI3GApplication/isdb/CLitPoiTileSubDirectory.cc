/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -fcheck-new -Isrc/MMI3GApplication/isdb -Isrc/MMI3GApplication/hydra -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager */
/* asmtree-syms: _ZN11CHeapObjectC2EhP22CHeapObjectBasePointer=0x080b6a3c _ZN11CHeapObjectD2Ev=0x080b6b00 _ZN22CHeapObjectBasePointerC1Ev=0x080b8be0 _ZN22CHeapObjectBasePointerD1Ev=0x080b8bec _ZN18CLitPoiTilePointerC1Ev=0x08cdeea8 _ZN18CLitPoiTilePointerC1ER22CHeapObjectBasePointer=0x08cdeeb0 _ZN23CLitPoiTileSubDirectoryC1EP22CHeapObjectBasePointer=0x08cdf408 _ZN23CLitPoiTileSubDirectoryD1Ev=0x08cdf454 _ZN23CLitPoiTileSubDirectoryD0Ev=0x08cdf49c _ZTV23CLitPoiTileSubDirectory=0x09828608 */
#include "CLitPoiTileSubDirectory.h"
#include "CGnTrace.h"

extern const CGnTraceContext traceSetTile __asm__("d_098286f4");
extern const char s_indexInSubDirSizeOfLitTileSubDirectory[] __asm__("s_098286ac");
extern const char s_text[] __asm__("s_098286d8");

CLitPoiTileSubDirectory::CLitPoiTileSubDirectory(CHeapObjectBasePointer *selfReference) : CHeapObject(18, selfReference)
{
    m_lowestTile = SizeOfLitTileSubDirectory;
}

CLitPoiTileSubDirectory::~CLitPoiTileSubDirectory()
{
}

CLitPoiTilePointer CLitPoiTileSubDirectory::getTile(unsigned short index)
{
    if (index < SizeOfLitTileSubDirectory)
        return CLitPoiTilePointer(m_tiles[index]);
    return CLitPoiTilePointer();
}

void CLitPoiTileSubDirectory::setTile(int index, const CLitPoiTilePointer &tile)
{
    CGnTraceScope trace(&traceSetTile);
    if ((unsigned)index < SizeOfLitTileSubDirectory) {
        m_tiles[index].assign(tile.getTile());
        if (m_lowestTile > index)
            m_lowestTile = index;
    } else {
        GN_ASSERT(&traceSetTile, GnError, 69, s_indexInSubDirSizeOfLitTileSubDirectory, (s_text));
    }
}

void CLitPoiTileSubDirectory::move(CHeapObject *target)
{
    if (target) {
        for (int index = 0; index < SizeOfLitTileSubDirectory; index++) {
            const CHeapObjectBasePointer &entry = m_tiles[index];
            CHeapObject *object = entry.m_object;
            if (object)
                object->setSelfReference(&((CLitPoiTileSubDirectory *)target)->m_tiles[index]);
        }
    } else {
        for (int index = 0; index < SizeOfLitTileSubDirectory; index++)
            m_tiles[index].destroy();
    }
    CHeapObject::move(target);
}
