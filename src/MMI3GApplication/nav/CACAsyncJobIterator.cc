/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN12CJobIteratorC1EP4IJob=0x08227d5c _ZN12CJobIteratorC1ERKS_=0x08227dc8 */
#include "CJobList.h"

CJobIterator CJobList::begin()
{
    return CJobIterator(m_first);
}

CJobIterator CJobList::end()
{
    CJobIterator last(m_last);
    ++last;
    return last;
}

CJobIterator CJobList::erase(CJobIterator position)
{
    if (isEmpty())
        return end();
    if (!position.m_job->m_link.getPrevious()) {
        popFront();
        return begin();
    }
    if (!position.m_job->m_link.getNext()) {
        popBack();
        return end();
    }
    CJobIterator next(position.m_job->m_link.getNext());
    position.m_job->m_link.getNext()->m_link.setPrevious(position.m_job->m_link.getPrevious());
    position.m_job->m_link.getPrevious()->m_link.setNext(position.m_job->m_link.getNext());
    position.m_job->m_link.setNext(0);
    position.m_job->m_link.setPrevious(0);
    if (--m_count == 0) {
        m_last = 0;
        m_first = 0;
    }
    return CJobIterator(next);
}
