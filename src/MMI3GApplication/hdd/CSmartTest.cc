/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

enum { DRIVE_READABLE = 0, DRIVE_BUSY = 1 };
enum { STATUS_PASSED = 0, STATUS_FAILED = 1 };

class CSmartTest {
public:
    void checkDrive() __asm__("FUN_085e4c68");

private:
    int m_file;
    int m_position[2];
    char m_buffer[4];
    int m_state;
    int m_status;
};

extern "C" int readFile(int file, void *data, unsigned size) __asm__("FUN_0804af98");
extern "C" int closeFile(int file) __asm__("FUN_0804d12c");

extern const CHBTraceInfo traceCheckRead __asm__("d_09ce1ee8");
extern const char sNotReadable[] __asm__("s_095948dc");

void CSmartTest::checkDrive()
{
    CHBTrace trace(&traceCheckRead);
    if (m_file < 0)
        return;
    if (m_state == DRIVE_BUSY) {
        if (readFile(m_file, m_buffer, 1) == 1)
            m_state = DRIVE_READABLE;
        else
            m_state = DRIVE_BUSY;
        closeFile(m_file);
    }
    if (m_state) {
        trace.info(sNotReadable);
        m_status = STATUS_FAILED;
    } else {
        m_status = STATUS_PASSED;
    }
    m_state = DRIVE_READABLE;
}
