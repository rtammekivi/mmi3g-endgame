/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fcheck-new */
/* asmtree-syms: _Znwj=0x080550a0 _ZN18CHBTraceScopeIndexC1EPK17CHBTraceScopeList=0x0805fd0c _ZN18CHBTraceScopeIndexD1Ev=0x0805faa0 */
#include "CHBTraceScopeManager.h"

extern "C" unsigned strlen(const char *text);

extern CHBTraceScopeIndex *s_traceScopeIndex __asm__("d_0807faf0");

CHBTraceScopeIndex *hbTraceScopeIndex(const CHBTraceScopeList *scopes)
{
    if (s_traceScopeIndex == 0) {
        s_traceScopeIndex = new CHBTraceScopeIndex(scopes);
    } else if (scopes->count() != s_traceScopeIndex->m_count) {
        delete s_traceScopeIndex;
        s_traceScopeIndex = new CHBTraceScopeIndex(scopes);
    }
    return s_traceScopeIndex;
}

int CHBTraceScopeList::setLevels(const char *name, unsigned char text, unsigned char binary)
{
    int found = 0;
    int count = m_count;
    if (count > 0) {
        unsigned length = strlen(name);
        if (length == 0 || *name == '*') {
            found = 1;
            for (int i = 0; i < count; i++) {
                at(i)->setLevels(text, binary);
            }
        } else {
            CHBTraceScopeIndex *index = hbTraceScopeIndex(this);
            int i = index->find(name);
            if (i >= 0 && i < index->m_count) {
                found = 1;
                do {
                    index->at(i)->setLevels(text, binary);
                    i++;
                } while (index->matches(i, name));
            }
        }
    }
    return found;
}

int CHBTraceScopeList::setLevels(const char *name, unsigned char text, unsigned char binary, unsigned char mode)
{
    int found = 0;
    int count = m_count;
    if (count > 0) {
        unsigned length = strlen(name);
        if (length == 0 || *name == '*') {
            found = 1;
            for (int i = 0; i < count; i++) {
                at(i)->setLevels(text, binary, mode);
            }
        } else {
            CHBTraceScopeIndex *index = hbTraceScopeIndex(this);
            int i = index->find(name);
            if (i >= 0 && i < index->m_count) {
                found = 1;
                do {
                    index->at(i)->setLevels(text, binary, mode);
                    i++;
                } while (index->matches(i, name));
            }
        }
    }
    return found;
}

void CHBTraceScopeList::setBinaryLevel(unsigned first, unsigned last, unsigned char level)
{
    for (unsigned i = first; i <= last; i++)
        scope(i)->m_binary = level;
    m_saved = 0;
}
