/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -Isrc/MMI3GApplication/hb */
#include "../hb/CGHydraContainerServer.h"
#include "gdbCheck.h"

struct SGdbTileContentElement {
    int m_0[12];
};

class CGdbTileBagContent {
public:
    SGdbTileContentElement &getElement(unsigned index) __asm__("FUN_08caabac");

private:
    short m_0[3];
    unsigned short m_numberOfElements;
    int m_8[21];
    unsigned short m_elementOffset;
};

extern const CGTraceInfo elementInfo __asm__("d_0981d284");
extern const char elementCondition[] __asm__("s_0981c650");
extern const char elementText[] __asm__("s_0981c66c");

SGdbTileContentElement &CGdbTileBagContent::getElement(unsigned index)
{
    GDB_CHECK(index < m_numberOfElements, &elementInfo, 81, elementCondition, (elementText));
    return reinterpret_cast<SGdbTileContentElement *>(reinterpret_cast<char *>(this) + m_elementOffset)[index];
}
