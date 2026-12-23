/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c __udivdi3_i4=0x0804c428 */
#define MAPNAME_FILE "s_099fddbc"
#include "CGMapNameCollection.h"
#include "CGMapStatistics.h"

extern const CHBTraceInfo traceInitTile __asm__("d_09d859f4");
extern const CHBTraceInfo traceNextStepSetTiles __asm__("d_09d859dc");
extern const char s_099fddd4[] __asm__("s_099fddd4");
extern const char s_099fdde0[] __asm__("s_099fdde0");
extern const char s_099fddf4[] __asm__("s_099fddf4");
extern const char s_099fde2c[] __asm__("s_099fde2c");
extern const char s_099fde40[] __asm__("s_099fde40");

void CGMapNameCollection::initTile(CGMapNameContext *view, unsigned short index)
{
    CHBTrace trace(&traceInitTile);
    if (trace.isEnabled(8))
        mapTestTimers.start(s_099fddd4, mapNameFile, s_099fddd4, 2788, 1);
    trace.info(s_099fdde0, (int)m_tiles->m_tiles[index].m_id);
    unsigned &endName = m_tiles->m_tiles[index].m_endName;
    endName = m_tiles->geometry(index)->nameCount();
    m_tiles->m_tiles[index].m_nextName = 0;
    m_tiles->allocateMarks(index, 4, m_tiles->geometry(index)->firstElement(1), m_tiles->geometry(index)->lastElement(1));
    if (m_tiles->isPoiTile(index)) {
        if (!m_tiles->endName(index))
            m_tiles->allocateMarks(index, 6, 1, 0);
        else
            m_tiles->allocateMarks(index, 6, m_tiles->geometry(index)->firstElement(1), m_tiles->geometry(index)->lastElement(1));
    }
    m_tiles->loaded(index) = 1;
    if (trace.isEnabled(8))
        trace.info(s_099fddf4, mapTestTimers.stopMilliseconds(s_099fddd4) / 1000.0);
}

int CGMapNameCollection::nextStepSetTiles(CGMapNameContext *view, short *loadedCount, short *removedCount)
{
    CHBTrace trace(&traceNextStepSetTiles);
    if (trace.isEnabled(8))
        mapTestTimers.start(s_099fde2c, mapNameFile, s_099fde2c, 2844, 1);
    int isChanged = 0;
    *loadedCount = 0;
    *removedCount = 0;
    int i;
    for (i = m_tiles->count() - 1; i >= 0; i--) {
        if (m_tiles->isRemoved(i)) {
            if (m_tiles->isPoi(i))
                hbAssertFailed(2857, mapNameFile);
            isChanged = 1;
            m_tiles->remove((unsigned short)i);
            ++*removedCount;
            break;
        }
    }
    if (!isChanged) {
        for (i = 0; i < (int)m_tiles->count(); i++) {
            if (!m_tiles->isLoaded(i) && m_tiles->isPending(i)) {
                isChanged = 1;
                initTile(view, (unsigned short)i);
                ++*loadedCount;
                break;
            }
        }
    }
    if (trace.isEnabled(8))
        trace.info(s_099fde40, mapTestTimers.stopMilliseconds(s_099fde2c) / 1000.0);
    return isChanged;
}
