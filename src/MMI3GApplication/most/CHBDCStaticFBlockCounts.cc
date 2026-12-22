/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo listInfo __asm__("d_09cf6cc8");
extern const char lookText[] __asm__("d_095df7e8");
extern const char countText[] __asm__("d_095df85c");
extern const char notFoundText[] __asm__("d_095df8b4");

struct CFBlockCounts {
    int m_sources;
    int m_4[6];
    int m_sinks;
};

struct CFBlockEntry {
    const char *m_name;
    CFBlockCounts *m_counts;
};

class CFBlockMap {
public:
    int indexOf(const char *const &name) const __asm__("FUN_08748d8c");
    const CFBlockEntry &at(int index) const __asm__("FUN_087487cc");
};

class CHBDCStaticFBlockList {
public:
    bool getNumOfSinksAndSources(const char *name, unsigned char &sinks, unsigned char &sources) __asm__("FUN_08748ed0");

private:
    int m_0[11];
    CFBlockMap m_44;
};

bool CHBDCStaticFBlockList::getNumOfSinksAndSources(const char *name, unsigned char &sinks, unsigned char &sources)
{
    CHBTrace trace(&listInfo);
    trace.info(lookText, name);
    int index = m_44.indexOf(name);
    if (index != -1) {
        sinks = m_44.at(index).m_counts->m_sinks;
        sources = m_44.at(index).m_counts->m_sources;
        trace.info(countText, sinks, sources);
        return true;
    }
    trace.warning(notFoundText, name);
    return false;
}
