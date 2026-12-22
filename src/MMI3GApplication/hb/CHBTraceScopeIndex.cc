/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _Znaj=0x0807e760 _ZN18CHBTraceScopeIndexC1EPK17CHBTraceScopeList=0x0809b378 */
#include "CHBTraceScopeManager.h"

void *operator new[](unsigned size);

struct CHBTraceScopeCompare {
    int operator()(const CHBTraceScope *scope, const char *name) __asm__("FUN_0809af84");
};

int hbTraceScopeSearch(CHBTraceScope **scopes, int count, const char *const &name, CHBTraceScopeCompare compare) __asm__("FUN_0809b054");

int hbTraceScopeSearch(CHBTraceScope **scopes, int count, const char *const &name, CHBTraceScopeCompare compare)
{
    int first = 0;
    while (count > 0) {
        int half = count / 2;
        int rest = half;
        if (compare(scopes[first + half], name) > 0) {
            rest++;
            count -= rest;
            first += rest;
            rest = count;
        }
        count = rest;
    }
    return first;
}

int CHBTraceScopeIndex::find(const char *name)
{
    int index = hbTraceScopeSearch(m_scopes, m_count, name, CHBTraceScopeCompare());
    if (!matches(index, name))
        index = m_count;
    return index;
}

CHBTraceScopeIndex::CHBTraceScopeIndex(const CHBTraceScopeList *scopes) : m_scopes(0), m_count(scopes->count())
{
    m_scopes = new CHBTraceScope *[m_count];
    for (int i = 0; i < scopes->count(); i++)
        m_scopes[i] = scopes->entry(i);
    sort(0);
}
