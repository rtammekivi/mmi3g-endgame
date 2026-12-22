/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-regmove -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN21CLILocationDescriptorC1EPK21SLILocationDescriptor=0x08e59b6c _ZN21CLILocationDescriptorD1Ev=0x08e59bf8 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CSNCNavLocationInputImpl.h"

extern const CHBTraceInfo traceBestMatchPlus __asm__("d_09a763dc");

void CSNCNavLocationInputImpl::readLI_TryBestMatchPlus(const SNavCoreMessage *message, const CHBMessageAddress &client)
{
    CHBTrace trace(&traceBestMatchPlus);
    const SLIBestMatchPlusResult *result = (const SLIBestMatchPlusResult *)message;
    const SLIBestMatchPlus &match = result->m_match;
    int mode = match.m_mode;
    int limit = match.m_limit;
    int radius = match.m_radius;
    int count = match.m_count;
    const SLILocationDescriptor &descriptor = match.m_location;
    unsigned char isExact = match.m_isExact;
    CLILocationDescriptor location(&descriptor);
    tryBestMatchPlusResult(client, mode, limit, radius, count, isExact, location);
}
