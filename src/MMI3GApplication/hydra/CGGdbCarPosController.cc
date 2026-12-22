/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fomit-frame-pointer -fcheck-new -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/hydra */
/* asmtree-syms: memcpy=0x08049910 _ZN14CHeapReferenceD1Ev=0x08cc48ec _ZN14CHeapReferenceaSERKS_=0x08cc4914 _ZN21CGGdbCarPosControllerD1Ev=0x08c962c0 */
#include "CGGdbCarPosController.h"

CGGdbCarPosController::~CGGdbCarPosController()
{
    CGnTraceNull trace;
    if (m_taskQueue) {
        m_taskQueue->destroy();
        m_taskQueue = 0;
    }
    m_current.m_gdb.release();
    m_next.m_gdb.release();
    m_last.m_gdb.release();
}

void CGGdbCarPosController::repeatLastRouteConversion()
{
    CGnTraceNull trace;
    if (m_hasNext == 0) {
        if (m_isTaskRunning) {
            m_next = m_current;
            m_hasNext = 1;
        } else if (m_hasLast) {
            handleNewRawPos(m_last);
        }
    }
}
