/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -fcheck-new -Isrc/MMI3GApplication/isdb -Isrc/MMI3GApplication/hydra -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager */
/* asmtree-syms: _ZN18CHeapObjectPointerD2Ev=0x08cc48ec memcpy=0x08049910 _ZN13CGdbRefFinderC1ERK17TGdbRefFinderLinesP11CGdbLineRefiP4CGdbP16CGdbLineRefCache=0x08cb6540 */
#include "CGdbRefFinder.h"
#include "CGdb.h"

CGdbRefFinder::CGdbRefFinder(const TGdbRefFinderLine &line, short level, CGdbLineRef *references, int maximumReferences,
                             CGdb *gdb, CGdbLineRefCache *cache)
    : m_line(line), m_level(level), m_references(references), m_maximumReferences(maximumReferences), m_gdb(gdb),
      m_cache(cache)
{
}

int findGdbReferences(CGdb *gdb, const TGdbRefFinderLine &line, short level, CGdbLineRef *references,
                      int maximumReferences, int loadAndWait, CGdbLineRefCache *cache)
{
    int referenceAmount;
    CGdbRefFinder finder(line, level, references, maximumReferences, gdb, cache);
    int options = CGdbRefFinder::OptionUseCache | CGdbRefFinder::OptionMetaRoute;
    if (loadAndWait)
        options = CGdbRefFinder::OptionUseCache | CGdbRefFinder::OptionMetaRoute | CGdbRefFinder::OptionWaitForData;
    int result = finder.findByTwid(options, referenceAmount, 0);
    if (!level) {
        if (loadAndWait) {
            if (result & 1)
                result = finder.findByCoord(CGdbRefFinder::OptionUseCache, referenceAmount);
        }
    }
    int error = result & CGdbRefFinder::ResultError;
    if (error) {
        if (level > 0) {
            if (error == CGdbRefFinder::ResultLimitReached)
                return 0;
        }
        return -1;
    }
    return referenceAmount;
}

static inline int hasOption(int options, int option) { return options & option; }

int CGdbRefFinder::findByTwid(int options, int &referenceAmount, CGdbMissingBlocks *missingBlocks)
{
    referenceAmount = 0;
    unsigned twid = m_line.m_twid;
    unsigned block = twid >> 16;
    int isMissing;
    if (missingBlocks && missingBlocks->contains(block)) {
        if (!m_level)
            return ResultLimitReached;
        return ResultMissing;
    }
    isMissing = 0;
    CGdbRefTablePointer table = m_gdb->getRefTable(block, hasOption(options, OptionWaitForData) != 0, &isMissing);
    if (!table.isValid()) {
        if (isMissing) {
            if (missingBlocks)
                missingBlocks->add(block);
            return ResultMissing;
        }
        return ResultNotLoaded;
    }
    int amount = table->findReferences(m_level, twid, m_references, m_maximumReferences, missingBlocks);
    if (amount) {
        referenceAmount = amount;
        if (amount > m_maximumReferences)
            return ResultTooMany;
        return 0;
    }
    if (m_level > 0 || !hasOption(options, OptionUseCache)) {
        referenceAmount = 0;
        return ResultLimitReached;
    }
    return findByCoord(options, referenceAmount);
}
