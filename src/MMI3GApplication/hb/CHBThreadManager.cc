/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBMutexD1Ev=0x08081b8c _ZN8CHBMutexC1Ev=0x08081b74 _ZN9CHBThreadD1Ev=0x08083328 _ZN16CHBThreadManagerD1Ev=0x0809613c _ZN7CHBWDogC1EP10CHBChanneliP23CHBThreadWatchdogClientij=0x08096354 _ZdlPv=0x0807e414 */
#include "CHBThread.h"
#include "CHBThreadInfoVector.h"

inline int hasMore(CHBThread *thread, int count)
{
    int result = thread != 0 && count != 0;
    return result;
}

CHBThreadManager::~CHBThreadManager()
{
    m_threads = 0;
    m_processName = 0;
    m_channel = 0;
    m_factory = 0;
    delete m_main;
}

CHBThread **CHBThreadManager::slot(unsigned short id)
{
    CHBThread **slot = &m_threads;
    while (*slot != 0) {
        CHBThread *thread = *slot;
        if (thread->m_id == id)
            break;
        slot = &thread->m_next;
    }
    return slot;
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
