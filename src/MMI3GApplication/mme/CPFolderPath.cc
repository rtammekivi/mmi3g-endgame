/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CPMediaPlayerPresCtrlDefaultImpl.h"

CPFolderPathEntry &CPFolderPath::operator[](int i)
{
    if (hbListCheckIndex(this, i, 872))
        return m_data[i];
    return m_default;
}
