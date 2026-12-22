/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 _ZTV25CPersistencySysCtrlConfig=0x09548774 _ZN25CPersistencySysCtrlConfigC1Ev=0x08513ab4 */
#include "CPersistencyRegistration.h"

extern const CHBTraceInfo tiConfig __asm__("d_09cdf474");
extern const char sFiles[] __asm__("s_09548790");
extern const char sNormalFiles[] __asm__("s_095487b0");
extern const char sEarlyFiles[] __asm__("s_095487d8");
extern const char sCtor[] __asm__("s_09548800");

CPersistencySysCtrlConfig::CPersistencySysCtrlConfig()
    : m_numberOfProfiles(5), m_fileLocation(sFiles), m_normalFileLocation(sNormalFiles),
      m_earlyFileLocation(sEarlyFiles), m_profileSetByClient(0), m_generalStoreDelay(1000), m_profileStoreDelay(1000),
      m_retries(2), m_priority(50), m_maxJobs(2), m_exportLocation(sNormalFiles), m_44(0)
{
    CHBTrace trace(&tiConfig);
    trace.info(sCtor);
}
