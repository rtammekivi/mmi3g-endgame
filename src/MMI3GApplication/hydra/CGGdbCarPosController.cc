/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fomit-frame-pointer -fcheck-new -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/hydra */
/* asmtree-syms: memset=0x0804b7cc _ZN21CGGdbCarPosControllerC1EP15CGGdbController=0x08c96c24 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 memcpy=0x08049910 _ZN14CHeapReferenceD1Ev=0x08cc48ec _ZN14CHeapReferenceaSERKS_=0x08cc4914 _ZN21CGGdbCarPosControllerD1Ev=0x08c962c0 _ZN14CHeapReferenceD2Ev=0x08cc48ec */
#include "CGGdbCarPosController.h"

extern "C" void *memset(void *target, int value, size_t size);

extern const CGnTraceContext traceCompleteConversion __asm__("d_0980f938");
extern const CGnTraceContext traceConstruct __asm__("d_0980f944");
extern const char textEmpty[] __asm__("d_0980f5e8");
extern const char textIsTaskRunning[] __asm__("s_0980f654");
extern const char textPositionOutNumber[] __asm__("s_0980f664");
extern const char textPositionOut[] __asm__("s_0980f68c");
extern const char textCanNotInstantiate[] __asm__("s_0980f76c");
extern const char textQueueName[] __asm__("s_0980f8e8");
extern const char textTaskQueueNotNull[] __asm__("s_0980f8fc");
enum { GnChange = 64 };

extern unsigned positionOutCount __asm__("d_09a5a078");

CGGdbCarPosController::CGGdbCarPosController(CGGdbController *gdbController) : m_gdbController(gdbController)
{
    CGnTraceScope trace(&traceConstruct);
    CGTaskQueue::create(CHBString(textQueueName), 1, m_taskQueue);
    if (!m_taskQueue)
        GN_ASSERT(&traceConstruct, GnError, 46, textTaskQueueNotNull, (textCanNotInstantiate));
    m_isTaskRunning = 0;
    m_hasNext = 0;
    m_hasLast = 0;
    m_12 = 0;
    memset(&m_next, 0, sizeof(m_next));
    memset(&m_current, 0, sizeof(m_current));
    memset(&m_last, 0, sizeof(m_last));
    memset(&m_position, 0, sizeof(m_position));
}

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

void CGGdbCarPosController::handleCompleteConversion(const SGMatchedPosition &position)
{
    CGnTraceScope trace(&traceCompleteConversion);
    if (!m_isTaskRunning)
        GN_ASSERT(&traceCompleteConversion, GnError, 224, textIsTaskRunning, (textEmpty));
    m_isTaskRunning = 0;
    if (!m_12) {
        if ((++positionOutCount & 7) == 0)
            GN_TRACE(&traceCompleteConversion, GnInfo,
                     (textPositionOutNumber, position.m_8.m_x, position.m_8.m_y, position.m_16.m_x, position.m_16.m_y,
                      position.m_28.m_x, position.m_28.m_y, (unsigned char)position.m_24, position.m_valid, positionOutCount));
        else
            GN_TRACE(&traceCompleteConversion, GnChange,
                     (textPositionOut, position.m_8.m_x, position.m_8.m_y, position.m_16.m_x, position.m_16.m_y,
                      position.m_28.m_x, position.m_28.m_y, (unsigned char)position.m_24, position.m_valid));
        sendCarPosition(position);
    }
    m_hasLast = 1;
    m_last = m_current;
    m_position = position;
    m_current.m_gdb.release();
    m_last.m_gdb.release();
    if (m_hasNext) {
        GN_DEBUG();
        m_hasNext = 0;
        handleNewRawPos(m_next);
        m_next.m_gdb.release();
    }
}
