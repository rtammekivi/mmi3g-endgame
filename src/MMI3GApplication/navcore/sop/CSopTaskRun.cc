/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-defer-pop */
/* asmtree-syms: __movstrSI12_i4=0x0804d180 _setjmp=0x0804cb0c */
#include "CSopTask.h"

enum { MAX_TRACE_AGE = 99 };

extern int s_restartPoint[] __asm__("d_09d2ab58");
extern unsigned short s_lastDemo __asm__("d_09a5bff8");
extern int s_lastTrace __asm__("d_09a5bffc");
extern char s_isPointReady __asm__("d_09d2aa98");
extern SKdvPoint s_tracedPoint __asm__("d_09d2aaa0");
extern const SKdvPoint noPoint __asm__("d_0943586c");

extern "C" int _setjmp(int *point);
void saveSignals(int *point, int isSaved) __asm__("FUN_0804c578");
void startSensors() __asm__("FUN_08ee71f0");
int writeTrace(CPosTrace *trace, CPosLog *log) __asm__("FUN_08edf028");

void CSopTask::run()
{
    enter();
    saveSignals(s_restartPoint, 1);
    _setjmp(s_restartPoint);
    startSensors();
    m_messages.open();
    for (;;) {
        start(m_isFirst);
        while (checkRestart()) {
            int isIdle = 1;
            if (m_sensors.update()) {
                updateMileage();
                isIdle = 0;
            }
            if (m_demo.isRunning()) {
                unsigned short now = readClock();
                if ((unsigned short)(now - s_lastDemo) >= m_demo.interval() || m_isForced) {
                    m_demo.step();
                    m_messages.sendTour(&m_demo);
                    m_messages.sendTourName(m_demo.m_name);
                    publish();
                    positionChanged();
                    s_lastDemo = now;
                    m_isForced = 0;
                }
            }
            if (isIdle)
                m_messages.wait(5);
        }
        m_output.finish();
        m_isFirst = 0;
    }
}

void CSopTask::tracePosition()
{
    if (!s_isPointReady) {
        s_tracedPoint = noPoint;
        s_isPointReady = 1;
    }
    if (m_debugLevel > 0) {
        const CPosPosition *position = m_demo.isRunning() ? (const CPosPosition *)&m_demo : &m_output;
        int now = readClock();
        if ((!s_tracedPoint.m_x && !s_tracedPoint.m_y) || s_tracedPoint.m_x != position->m_position.m_x
            || s_tracedPoint.m_y != position->m_position.m_y || now - s_lastTrace > MAX_TRACE_AGE) {
            s_tracedPoint = position->m_position;
            s_lastTrace = now;
            writeTrace(&m_trace, &m_log);
        }
    }
}
