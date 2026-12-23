/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
#include "CHBThread.h"
#include "CHBThreadInfoVector.h"

inline int hasMore(CHBThread *thread, int count)
{
    int result = thread != 0 && count != 0;
    return result;
}

int CHBThreadManager::getInfos(CHBThreadInfo *infos, int count)
{
    int result = 0;
    CHBThread *thread = m_threads;
    while (hasMore(thread, count)) {
        thread->getInfo(*infos);
        result++;
        infos->m_processName = m_processName;
        thread = thread->m_next;
        count--;
        infos++;
    }
    return result;
}

int CHBThreadManager::getInfo(unsigned short id, CHBThreadInfo &info)
{
    int result = 0;
    CHBThread *found = m_main;
    if (found->m_id != id)
        found = 0;
    if (found == 0) {
        CHBThread *next;
        for (CHBThread *thread = m_threads; thread != 0; thread = next) {
            next = thread->m_next;
            if (thread->m_id == id) {
                found = thread;
                next = 0;
            }
        }
    }
    if (found != 0) {
        found->getInfo(info);
        info.m_processName = m_processName;
        result = 1;
    }
    return result;
}
