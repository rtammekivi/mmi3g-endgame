/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
/* asmtree-syms: _Znaj=0x080550c8 _ZN18CHBTraceScopeIndexC1EPK17CHBTraceScopeList=0x0805fd0c */
#include "CHBTraceScopeManager.h"

struct CHBTraceScopeCompare {
    int operator()(const CHBTraceScope *scope, const char *name) __asm__("FUN_0805f918");
};

int hbTraceScopeSearch(CHBTraceScope **scopes, int count, const char *const &name, CHBTraceScopeCompare compare) __asm__("FUN_0805f9e8");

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

CHBTraceScopeIndex::CHBTraceScopeIndex(const CHBTraceScopeList *scopes) : m_scopes(0), m_count(scopes->count())
{
    m_scopes = new CHBTraceScope *[m_count];
    for (int i = 0; i < scopes->count(); i++)
        m_scopes[i] = scopes->entry(i);
    sort(0);
}
