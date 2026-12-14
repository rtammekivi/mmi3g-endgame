/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c strcmp=0x0804bcd4 */
#include "CHBTrace.h"

extern "C" int strcmp(const char *a, const char *b);

extern const CHBTraceInfo traceAmpLC __asm__("d_09cd91a4");
extern const char msgSinkNameNull[] __asm__("s_09497570");
extern const char msgSinkName[] __asm__("s_094975a0");
extern const char nameDspHigh[] __asm__("s_094975d8");
extern const char nameRuBasic[] __asm__("s_094975e4");
extern const char nameRuStd[] __asm__("s_094975f0");
extern const char nameBoD3[] __asm__("s_094975f8");
extern const char nameB8Lear[] __asm__("s_09497600");
extern const char nameBoQ7[] __asm__("s_09497608");
extern const char nameBoQ5[] __asm__("s_09497610");
extern const char msgSinkNotConfigured[] __asm__("s_09497618");
extern const char msgFBlockType[] __asm__("s_09497668");
extern const char msgFBlockTypeUnknown[] __asm__("s_0949769c");

class CAmpLC {
public:
    void StatusSinkName(const char *name) __asm__("FUN_0836dfd8");
    void StatusFBlockType(int type) __asm__("FUN_0836e12c");

private:
    int instId() __asm__("FUN_0836f54c");
    void sendMovingLensesStateGet() __asm__("FUN_083835b4");
    void initializeAmplifier() __asm__("FUN_08383604");

    char m_pad[72];
    int m_amplifierType;
    int m_amplifierKnown;
};

void CAmpLC::StatusSinkName(const char *name)
{
    CHBTrace t(&traceAmpLC);
    if (!name) {
        t.error(msgSinkNameNull);
        return;
    }
    t.info(msgSinkName, name);
    if (!strcmp(nameDspHigh, name)) {
        m_amplifierType = 0;
    } else if (!strcmp(nameRuBasic, name)) {
        m_amplifierType = 1;
    } else if (!strcmp(nameRuStd, name)) {
        m_amplifierType = 2;
    } else if (!strcmp(nameBoD3, name)) {
        m_amplifierType = 3;
    } else if (!strcmp(nameB8Lear, name)) {
        m_amplifierType = 4;
    } else if (!strcmp(nameBoQ7, name)) {
        m_amplifierType = 5;
    } else if (!strcmp(nameBoQ5, name)) {
        m_amplifierType = 6;
    } else {
        t.warning(msgSinkNotConfigured, instId(), name);
        return;
    }
    m_amplifierKnown = 1;
    initializeAmplifier();
}

void CAmpLC::StatusFBlockType(int type)
{
    CHBTrace t(&traceAmpLC);
    t.info(msgFBlockType, type);
    switch (type) {
    case 34:
        m_amplifierType = 1;
        break;
    case 35:
        m_amplifierType = 2;
        break;
    case 48:
        m_amplifierType = 3;
        break;
    case 49:
        m_amplifierType = 4;
        break;
    case 50:
        m_amplifierType = 0;
        break;
    case 51:
        m_amplifierType = 6;
        break;
    case 52:
        m_amplifierType = 5;
        break;
    default:
        t.warning(msgFBlockTypeUnknown, type);
        return;
    }
    m_amplifierKnown = 1;
    if (m_amplifierType == 3)
        sendMovingLensesStateGet();
    initializeAmplifier();
}
