/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-builtin -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/dev-irc/hb */
/* asmtree-syms: _ZN19CGIrcSLogFilterBaseC2Eiiii=0x0806196c _ZN19CGIrcSLogFilterBase7acceptsEiii=0x08061a70 _ZTV19CGIrcSLogFilterBase=0x08071914 */
extern const char ircSourceFile[] __asm__("s_08071968");

#include "CGIrcSLogFilterBase.h"
#include "irc.h"

CGIrcSLogFilterBase::CGIrcSLogFilterBase(int major, int minor, int minSeverity, int maxSeverity)
    : m_major(major), m_minor(minor), m_minSeverity(minSeverity), m_maxSeverity(maxSeverity)
{
    if (ircTraceLevel > 3)
        ircTrace("Filter created Major %d Minor %d, Severity range %d - %d\n", major, minor, minSeverity, maxSeverity);
}

void CGIrcSLogFilterBase::readHeader(const int *event, CGIrcLogEntryHeader &header)
{
    if (!event)
        hbAssertFailed(86, ircSourceFile);
    int seconds = event[2];
    int milliseconds = event[0] >> 4 & 1023;
    header.time = seconds * 100 + milliseconds / 10;
    header.source = ircSource;
}

int CGIrcSLogFilterBase::accepts(int major, int minor, int severity)
{
    int accepted = 0;
    if ((m_major == -1 || major == m_major) && (m_minor == -1 || minor == m_minor) &&
        (m_minSeverity == -1 || (severity >= m_minSeverity && severity <= m_maxSeverity)))
        accepted = 1;
    return accepted;
}
