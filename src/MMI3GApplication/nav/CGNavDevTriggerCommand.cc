/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-optimize-sibling-calls -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
#include "CGNavDevCtrl.h"
#include "CGNavDevRequests.h"

int CGNavDevTriggerCommand::setText(const CHBString &text)
{
    int isChanged = m_text.setValueString(text);
    if (!m_fields.isMarked(2) && isChanged)
        m_fields.mark(2);
    return isChanged;
}
