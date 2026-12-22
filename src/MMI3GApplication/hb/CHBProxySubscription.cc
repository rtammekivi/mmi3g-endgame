/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
#include "CHBProxyBase.h"

bool hbIsGreater(const CHBProxySubscription &a, const CHBProxySubscription &b)
{
    if ((int)a.m_id != (int)b.m_id)
        return (int)a.m_id > (int)b.m_id;
    if (a.m_sequence != -1 && b.m_sequence != -1) {
        if (a.m_sequence != b.m_sequence)
            return a.m_sequence > b.m_sequence;
        return a.m_listener > b.m_listener;
    }
    return false;
}
