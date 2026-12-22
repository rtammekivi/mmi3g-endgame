/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: memcpy=0x08049910 */
#include "CSGTmcWndCmdProxy.h"

void CSGTmcWndCmdProxy::setRegion(const CSGTmcRegion &region)
{
    CSGTmcWndCmdMessage *message = createMessage(CSGTmcWndCmdMessage::SetRegion);
    message->arguments().m_region = region;
    post(message);
}
