/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-defer-pop */
#include "dbmDatabase.h"
#include "dbmTrace.h"

enum { ALL_BLOCKS = 1, BLOCK_RANGE = 2 };

extern const char s_noIterator[] __asm__("s_0989cdd0");
extern const char s_illegalKind[] __asm__("s_0989ce5c");

void initBlockIterator(SBlockIterator *iterator, int kind, SMemoryBlock *first, SMemoryBlock *last)
{
    if (!iterator) {
        dbmTrace(&traceNavError, s_noIterator, -1, 68);
        return;
    }
    iterator->m_kind = kind;
    iterator->m_index = -1;
    iterator->m_unknown4 = 0;
    iterator->m_unknown6 = 0;
    iterator->m_unknown8 = 0;
    iterator->m_current = 0;
    iterator->m_last = 0;
    switch (kind) {
    case ALL_BLOCKS:
        iterator->m_kind = kind;
        break;
    case BLOCK_RANGE:
        iterator->m_kind = kind;
        iterator->m_first = first;
        iterator->m_current = first;
        iterator->m_last = last;
        break;
    default:
        dbmTrace(&traceNavError, s_illegalKind, -1, 91, kind);
        break;
    }
}
