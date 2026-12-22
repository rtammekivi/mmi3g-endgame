/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZTV20CSDARSTmcEventBroker=0x0940a444 _ZN20CSDARSTmcEventBrokerC1EP17CSDARSTunerFblock=0x081b70fc _ZN12CSNCSDTPStubC2Ev=0x08e4b104 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBLoggerC1ERK9CHBStringi=0x08df1834 */
#include "CSDARSTmcEventBroker.h"

extern const char loggerName[] __asm__("s_0940a4b4");

CSDARSTmcEventBroker::CSDARSTmcEventBroker(CSDARSTunerFblock *tuner)
    : m_logger(CHBString(loggerName), 116), m_tuner(tuner), m_active(0), m_view(-1), m_184(0), m_sinkHandle(2209), m_tag(1),
      m_lastSinkHandle(0)
{
}
