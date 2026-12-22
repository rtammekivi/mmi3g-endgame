/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/nav */
#include "rgTrace.h"

struct SNavOptions {
    void trace(const char *name) const __asm__("FUN_0829b2c8");

    char m_count;
    char m_navigation;
    char m_special;
    char m_user;
    char m_dynamic;
    char m_scoutUser;
    unsigned char m_mix;
    char m_bab;
    char m_ferry;
    char m_toll;
    char m_tunnel;
    char m_train;
    char m_vignette;
    char m_unpaved;
    char m_14;
    char m_timeDomain;
};

extern const char s_fastOptions[] __asm__("s_0945cde4");
extern const char s_scoutOptions[] __asm__("s_0945ce18");

void SNavOptions::trace(const char *name) const
{
    rgTrace(&traceInfo, s_fastOptions, name, m_count, m_navigation, m_special, m_user, m_dynamic);
    rgTrace(&traceInfo, s_scoutOptions, name, m_scoutUser, m_mix, m_bab, m_ferry, m_toll, m_tunnel, m_train, m_vignette, m_unpaved, m_timeDomain);
}
