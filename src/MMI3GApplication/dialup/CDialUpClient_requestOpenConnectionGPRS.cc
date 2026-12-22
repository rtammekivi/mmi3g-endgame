/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
#include "CDialupPresCtrl.h"

int CDialUpClient::requestOpenConnectionGPRS(const CHBString &accessPoint, const CHBString &userName,
                                             const CHBString &passWord, const CConnectionOptions &options)
{
    if (m_proxy)
        return m_proxy->requestOpenConnectionGPRS(this, accessPoint, userName, passWord, options);
    hbAssertFailed(280, fileName);
    return 0;
}
