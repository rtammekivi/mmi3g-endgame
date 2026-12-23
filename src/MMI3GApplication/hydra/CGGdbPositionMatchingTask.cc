/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fomit-frame-pointer -fcheck-new -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/hydra */
/* asmtree-syms: memcpy=0x08049910 memset=0x0804b7cc _ZN6CGTaskC2Ev=0x080b3c50 _ZN6CGTaskD2Ev=0x080b3c60 _Znwj=0x0807e738 _ZdlPv=0x0807e414 _ZN14CHeapReferenceC1ERKS_=0x08cc4888 _ZN14CHeapReferenceD1Ev=0x08cc48ec _ZTV25CGGdbPositionMatchingTask=0x0980f19c _ZN25CGGdbPositionMatchingTaskC1EP21CGGdbCarPosControllerRK23SGCarPositionConversion=0x08c960b8 _ZN25CGGdbPositionMatchingTaskD1Ev=0x08c95e74 _ZN25CGGdbPositionMatchingTaskD0Ev=0x08c95ea0 _ZN14CHeapReferenceD2Ev=0x08cc48ec _ZN14CHeapReferenceC2ERKS_=0x08cc4888 */
#include "CGGdbCarPosController.h"
#include "CGGdbController.h"

extern const CGnTraceContext traceExecute __asm__("d_0980f418");
extern const CGnTraceContext traceComplete __asm__("d_0980f424");
extern const int matchingOptions __asm__("d_09d0af6c");
extern const char textGdbNotNull[] __asm__("s_0980f26c");
extern const char textEmpty[] __asm__("d_0980f288");
extern const char textMatched[] __asm__("s_0980f28c");
extern const char textMatchFailed[] __asm__("s_0980f2b4");

bool matchPosition(CHeapObject *gdb, const SGCarMovement &movement, short layer, int *x, int *y, short *direction,
                   int a, int b, const int *options, SGPoint *vector) __asm__("FUN_08cb337c");

CGGdbPositionMatchingTask::~CGGdbPositionMatchingTask()
{
    CGnTraceNull trace;
}

bool CGGdbPositionMatchingTask::execute()
{
    CGnTraceScope trace(&traceExecute);
    if (!m_conversion.m_gdb.get()) {
        GN_ASSERT(&traceExecute, GnError, 141, textGdbNotNull, (textEmpty));
        return true;
    }
    int x = m_conversion.m_position.m_x;
    int y = m_conversion.m_position.m_y;
    short direction = m_conversion.m_direction;
    bool ok = matchPosition(m_conversion.m_gdb.get(), m_conversion.m_movement, m_conversion.m_defaultLayerIndex, &x, &y,
                            &direction, 0, 1, &matchingOptions, &m_position.m_16);
    if (!ok) {
        if (!(m_conversion.m_defaultLayerIndex > 0))
            GN_ASSERT(&traceExecute, GnError, 168, textMatched, (textMatchFailed));
    } else {
        m_position.m_8.set(x, y);
    }
    if (m_conversion.m_routeLayerIndex == m_conversion.m_defaultLayerIndex) {
        m_position.m_28 = m_position.m_8;
        m_position.m_36 = m_position.m_16;
    } else {
        x = m_conversion.m_position.m_x;
        y = m_conversion.m_position.m_y;
        direction = m_conversion.m_direction;
        if (matchPosition(m_conversion.m_gdb.get(), m_conversion.m_movement, m_conversion.m_routeLayerIndex, &x, &y,
                          &direction, 0, 1, &matchingOptions, &m_position.m_36)) {
            m_position.m_28.set(x, y);
        }
    }
    return true;
}

void CGGdbPositionMatchingTask::complete()
{
    CGnTraceScope trace(&traceComplete);
    if (m_conversion.m_token == 0)
        m_controller->handleCompleteConversion(m_position);
    else
        m_controller->m_gdbController->m_server->responseMatchedPosition(m_conversion.m_token, m_position);
}

CGGdbPositionMatchingTask::CGGdbPositionMatchingTask(CGGdbCarPosController *controller,
                                                     const SGCarPositionConversion &conversion)
    : m_controller(controller), m_conversion(conversion)
{
    CGnTraceNull trace;
    memset(&m_position, 0, sizeof(m_position));
}

static inline int getHeading(const SGCarMovement &movement)
{
    if (movement.m_isAbsolute == 1)
        return movement.m_heading | 1;
    return movement.m_heading;
}

CGGdbPositionMatchingTask *CGGdbPositionMatchingTask::create(CGGdbCarPosController *controller,
                                                             const SGCarPositionConversion &conversion)
{
    CGnTraceNull trace;
    CGGdbPositionMatchingTask *task = new CGGdbPositionMatchingTask(controller, conversion);
    if (task) {
        task->m_position.m_valid = conversion.m_direction;
        task->m_position.m_4 = conversion.m_76;
        task->m_position.m_8 = conversion.m_position;
        task->m_position.m_16.clear();
        task->m_position.m_24 = conversion.m_80;
        task->m_position.m_28 = conversion.m_position;
        task->m_position.m_36.clear();
        task->m_position.m_routeKey = conversion.m_routeKey;
        task->m_position.m_64 = conversion.m_32;
        task->m_position.m_68 = conversion.m_60;
        task->m_position.m_72 = getHeading(conversion.m_movement);
        task->m_position.m_76 = conversion.m_position;
    }
    return task;
}
