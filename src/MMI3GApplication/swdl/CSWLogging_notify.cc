/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CASWDownloadCtrlDataContainer.h"

void CSWLogging::notify(int id, const CSWString &text)
{
    swdlContainer()->notifier()->notify(id, 0, text, 0);
}
