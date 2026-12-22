/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZTV20CTMCTunerEventBroker=0x0940941c _ZN20CTMCTunerEventBrokerC1EP15CTMCTunerFblock=0x081b1518 _ZN16CSNCTMCTunerStubC2Ev=0x081b28b4 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBLoggerC1ERK9CHBStringi=0x08df1834 */
#include "CTMCTunerEventBroker.h"

extern const char loggerName[] __asm__("s_09409468");

CTMCTunerEventBroker::CTMCTunerEventBroker(CTMCTunerFblock *tuner)
    : m_logger(CHBString(loggerName), 116), m_tuner(tuner), m_active(0)
{
}
