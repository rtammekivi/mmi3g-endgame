/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/nav */
#include "CNavTelegram.h"

int CNavTelegram::finish()
{
    if (!m_stream.finish())
        return 0;
    return 1;
}
