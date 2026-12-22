/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CASWDownloadCtrlDataContainer.h"
#include "CHBTrace.h"

extern const CHBTraceInfo traceState __asm__("d_09ce36d8");
extern const CHBTraceInfo traceCombinedResult __asm__("d_09ce36cc");
extern const char sCase571618[] __asm__("s_095b2a48");
extern const char sCase24111415[] __asm__("s_095b2a60");
extern const char sCase21114[] __asm__("s_095b2a7c");
extern const char sCase92021[] __asm__("s_095b2a8c");
extern const char sCase617[] __asm__("s_095b2aa4");
extern const char sCase31013[] __asm__("s_095b2ab4");
extern const char sInternalError[] __asm__("s_095b2acc");
extern const char sLanguageFailed[] __asm__("s_095b2ae8");

static inline int isEither(int value, int a, int b)
{
    return value == a || value == b;
}

static inline int isNone(int value)
{
    return value == 0 || value == 255;
}

static inline int isAny(int a, int b, int value)
{
    return a == value || b == value;
}

int combinedResult(int a, int b)
{
    CHBTrace trace(&traceCombinedResult);
    if (isNone(a) || isEither(a, 3, 4))
        return b;
    if (isEither(b, 0, 255) || isEither(b, 3, 4))
        return a;
    if (isAny(a, b, 2))
        return 2;
    return 1;
}

int CASWDLUpdateResult::state(unsigned &installed, unsigned &target, unsigned &available, int *detail) const
{
    CHBTrace trace(&traceState);
    int result = 255;
    if (m_isSkipped) {
        installed = 0;
        target = 0;
        available = 0;
        if (detail)
            *detail = 144;
        result = 4;
    } else if (!m_module.isEmpty()) {
        installed = m_installed;
        target = m_target;
        available = m_available;
        if (target != 0 && !m_updated) {
            trace.info(sCase571618, target);
            result = 2;
            if (detail)
                *detail = 2;
        } else if (installed == available && target == 0 && !m_updated) {
            if (m_isCancelled) {
                if (detail)
                    *detail = 146;
            } else {
                if (detail)
                    *detail = 148;
            }
            result = m_isCancelled ? 3 : 0;
        } else if (m_updated && target == 0) {
            if (available != 0) {
                if (detail)
                    *detail = 8;
                trace.info(sCase24111415, available);
                result = 2;
            } else {
                if (detail)
                    *detail = 152;
                trace.info(sCase21114);
                result = 2;
            }
        } else if (target != 0 && target != available && available != 0 && m_updated) {
            if (installed == available) {
                if (detail)
                    *detail = 4;
            } else {
                if (detail)
                    *detail = 6;
            }
            trace.info(sCase92021, target, available);
            result = 2;
        } else if (target != 0 && target == available && m_updated) {
            if (installed != 0) {
                if (m_isCancelled) {
                    if (detail)
                        *detail = 154;
                } else {
                    if (detail)
                        *detail = 156;
                }
                result = m_isCancelled ? 3 : 1;
            } else {
                if (m_isCancelled) {
                    if (detail)
                        *detail = 158;
                } else {
                    if (detail)
                        *detail = 160;
                }
                result = m_isCancelled ? 3 : 1;
            }
        } else if (target != 0 && available == 0 && m_updated) {
            if (detail)
                *detail = 162;
            trace.info(sCase617, target);
            result = 2;
        } else if (installed != available && !m_updated && target == 0) {
            trace.info(sCase31013, installed, available);
            result = 2;
            if (detail)
                *detail = 150;
        } else {
            trace.info(sInternalError, installed, target, available);
            result = 2;
            if (detail)
                *detail = 10;
        }
    }
    if (m_updated && m_available && m_expectedLanguage != m_language) {
        if (detail)
            *detail |= 1;
        trace.info(sLanguageFailed, m_available, m_expectedLanguage, m_language);
        result = 2;
    }
    return result;
}
