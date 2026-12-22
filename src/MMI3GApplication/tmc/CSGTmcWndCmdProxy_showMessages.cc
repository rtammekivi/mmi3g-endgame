/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -Isrc/MMI3GApplication/hb */
#include "CSGTmcWndCmdProxy.h"

void CSGTmcWndCmdProxy::showMessages(const CHBString &name, int first, int last)
{
    CSGTmcWndCmdMessage *message = createMessage(CSGTmcWndCmdMessage::ShowMessages);
    CSGTmcWndCmdArguments &arguments = message->arguments();
    arguments.m_name = name;
    arguments.m_first = first;
    arguments.m_last = last;
    post(message);
}
