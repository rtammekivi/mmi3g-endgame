/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN10CGHeapLockC1EP11CGHeapMutex=0x080b8bb8 _ZN10CGHeapLockD1Ev=0x080b8b88 */
#include "../hb/CGHydraContainerServer.h"
#include "CGdbTile.h"

struct SGdbBagSection {
    unsigned short m_0;
    unsigned short m_offset;
    unsigned short m_4;
    unsigned short m_size;
};

extern const CGTraceInfo stringsInfo __asm__("d_0981d2b4");
extern const char indexCondition[] __asm__("s_0981c804");
extern const char indexText[] __asm__("s_0981c810");
extern const CGTraceInfo releaseInfo __asm__("d_0981d29c");
extern const char lockedCondition[] __asm__("s_0981c770");
extern const char releaseText[] __asm__("s_0981c788");

const char *sectionEnd(const SGdbBagSection *section) __asm__("FUN_08caac34");
void indexStrings(CGdbTile *tile, char **index, int count, char *text, int size) __asm__("FUN_08cac924");

int CGdbTileElementBag::state() const
{
    if (m_content.m_isIncomplete || m_content.m_isBroken)
        return 2;
    if (m_content.m_isLoaded)
        return 1;
    return 0;
}

const char *sectionEnd(const SGdbBagSection *section)
{
    if (!section->m_size)
        return 0;
    return reinterpret_cast<const char *>(section) + section->m_offset + section->m_size;
}

void CGdbTileElementBag::addUserLock()
{
    CGHeapLock lock(&gdbHeapMutex);
    m_userLockCounter++;
    setLoaded();
}

void CGdbTileElementBag::releaseUserLock()
{
    CGTraceScope scope(&releaseInfo);
    CGHeapLock lock(&gdbHeapMutex);
    if (m_userLockCounter <= 0)
        CGCHECK(2, &releaseInfo, 167, lockedCondition, (releaseText));
    if (m_userLockCounter > 0) {
        m_userLockCounter--;
        unlock();
    }
}

void CGdbTileElementBag::expandStrings(const CGHeapReference &reference)
{
    CGTraceScope scope(&stringsInfo);
    char **index = m_content.index();
    if (!index) {
        CGCHECK(2, &stringsInfo, 619, indexCondition, (indexText));
    } else if (!m_content.hasIndex() || !m_content.text()) {
        int count = reinterpret_cast<CGdbTile *>(reference.get())->stringSize();
        char *text = reinterpret_cast<char *>(index + count);
        indexStrings(reinterpret_cast<CGdbTile *>(reference.get()), index, count, text, end() - text);
        m_content.setText(text);
    }
}
