/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c __tls=0x0804a908 SyncMutexLock_r=0x0804aeb8 SyncMutexUnlock_r=0x0804a8d0 memset=0x0804b7cc _Znwj=0x0807e738 _ZN16CGTmcTileUseListC1Ei=0x09332f74 _ZN16CGTmcTileUseListD1Ev=0x093329fc _ZN13CGTmcTileListC1Ei=0x09332fb4 _ZN13CGTmcTileListD1Ev=0x09332da0 _ZN18CGTmcEventCodeListC1Ev=0x0806244c _ZN18CGTmcEventCodeListD1Ev=0x080624a4 _ZN19CGTmcEventPointListC1Ev=0x08d12aa8 _ZN19CGTmcEventPointListD1Ev=0x08d12e04 _ZN14CGTmcUpdateJobC1EP13CGTmcRenderer=0x09332934 */
#include "CGTmcRenderer.h"
#include "CHBTrace.h"

extern "C" void *memset(void *to, int value, unsigned size);
void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

extern const CHBTraceInfo traceUpdate __asm__("d_09d8a814");
extern const char s_refresh[] __asm__("s_09a0f5e4");
extern const char s_running[] __asm__("s_09a0f630");
extern const char s_tiles[] __asm__("s_09a0f5ec");
extern const char s_changes[] __asm__("s_09a0f604");
extern const char rendererFile[] __asm__("s_09a0f5ac");

static inline int isValidTile(const CGTmcTileHandle &tile)
{
    if (!tile.m_tile) {
        hbAssertFailed(527, rendererFile);
        return 0;
    }
    return tile.isValid();
}

int CGTmcRenderer::update(CGTmcTileContentList &contents, int isRefresh)
{
    CHBTrace trace(&traceUpdate);
    int hasNewSigns = 0;
    if (m_source) {
        int version = m_source->version();
        bool isChanged = m_version != version;
        if (m_source->isEnabled()) {
            bool tilesAdded = false;
            if (isRefresh == 1) {
                trace.info(s_refresh);
                m_thread.cancel(m_job);
                CGSyncMutexLock lock(&m_roadMutex);
                m_roads.clear();
            }
            if (m_thread.isDone(m_job)) {
                hasNewSigns = m_hasNewSigns;
                CGTmcTileUseList uses(contents.count());
                CGTmcTileList tiles(contents.count());
                for (int i = 0; i < contents.count(); i++) {
                    CGTmcTileContent *content = contents.at(i);
                    if (content) {
                        const CGTmcTileHandle &tile = content->m_tile;
                        if (isValidTile(tile) && !tile.m_tile->m_source->info()->m_isEmpty) {
                            tiles.append(tile);
                            CGTmcTileUse use;
                            memset(&use, 0, sizeof(use));
                            use.m_tile = tile.m_tile->m_source->info()->m_id;
                            use.m_time = tile.m_tile->m_time;
                            uses.append(use);
                            if (m_tileUses.find(use) < 0)
                                tilesAdded = true;
                        }
                    }
                }
                if (trace.isEnabled(64))
                    trace.debug(s_tiles, contents.count());
                m_tiles.swap(tiles);
                swapTiles(uses);
                m_version = version;
                if (isRefresh || isChanged || tilesAdded) {
                    if (trace.isEnabled(64))
                        trace.debug(s_changes, isRefresh, isChanged, tilesAdded);
                    m_job = m_thread.add(new CGTmcUpdateJob(this), 127);
                }
            } else {
                trace.info(s_running);
            }
        } else if (isChanged) {
            m_thread.cancel(m_job);
            m_hasNewSigns = 1;
            hasNewSigns = 1;
        }
    }
    return hasNewSigns;
}
