/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _Znwj=0x0807e738 _ZdlPv=0x0807e414 _ZTV13CRBDiagRunner=0x09a248dc _ZN13CRBDiagRunnerD1Ev=0x093a5b6c _ZN13CRBDiagRunnerD0Ev=0x093a5ae4 _ZN13CRBDiagRunner4sendEPK18CRBDiagQueuedInputP15CDiagParameters=0x093a59c4 _ZN13CRBDiagRunner3runEv=0x093a56c4 _ZN17CRBDiagRunnerBaseD2Ev=0x093a55f4 _ZN12CRBDiagMutexD1Ev=0x080847ec _ZN17CRBDiagInputQueueD1Ev=0x093a566e _ZN16CRBDiagBlockListD1Ev=0x093a5898 _ZN18CRBDiagQueuedInputC1EP15CRBDiagExecInfoRK13CRBDiagTargetP15CDiagParameters=0x093a5d90 _ZN18CRBDiagQueuedInputC1ERKS_=0x093a5de0 */
#include "CRBDiagQueue.h"

int hbCheckFailed(int kind, int line) __asm__("FUN_08c7b6ec");

void CRBDiagInputQueue::append(CRBDiagQueuedInput *input)
{
    if (!input && !hbCheckFailed(1, 190))
        return;
    if (!m_count) {
        m_first = input;
        m_last = input;
    } else {
        m_last->setNext(input);
        m_last = input;
    }
    m_count++;
    if (!m_last->next())
        m_last->next();
    else
        hbCheckFailed(1, 207);
    m_last->setNext((CRBDiagQueuedInput *)-1);
}

CRBDiagRunner::~CRBDiagRunner()
{
    for (unsigned short i = 0; i != m_blocks.count(); i++)
        delete m_blocks.at(i);
}

int CRBDiagRunner::run()
{
    m_mutex.lock();
    while (m_queue.count() > 0) {
        CRBDiagQueuedInput *input = m_queue.removeFirst();
        if (input) {
            m_mutex.unlock();
            if (!input->block()->process(input, this)) {
                m_mutex.lock();
                delete input;
                while (m_queue.count() > 0)
                    delete m_queue.removeFirst();
                m_mutex.unlock();
                return 0;
            }
            m_mutex.lock();
            delete input;
        }
    }
    m_mutex.unlock();
    return 1;
}

void CRBDiagRunner::send(const CRBDiagQueuedInput *input, CDiagParameters *values)
{
    if (!values || (input->values() && input->values()->isOverride())) {
        m_mutex.lock();
        m_queue.append(new CRBDiagQueuedInput(*input));
        m_mutex.unlock();
    } else {
        m_mutex.lock();
        m_queue.append(new CRBDiagQueuedInput(input->execInfo(), *input, values));
        m_mutex.unlock();
    }
}
