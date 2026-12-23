/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN10CGTmcEventC1Ev=0x093499d4 _ZN18CGTmcEventCodeListD1Ev=0x080624a4 _ZN22CGTmcEventLocationListD1Ev=0x093499ac _ZN19CGTmcEventPointListD1Ev=0x08d12e04 _ZN15CGTmcEventEntryC1ERKjRKP14CGTmcEventItem=0x0934a578 _ZN15CGTmcEventEntryD1Ev=0x0934a58e __movstrSI12_i4=0x0804d180 _Znwj=0x0807e738 _ZdlPv=0x0807e414 _ZN16CGTmcTileUseListC1Ev=0x09332988 _ZN16CGTmcTileUseListD1Ev=0x093329fc _ZN10CGTmcEventC2Ev=0x093499d4 _ZN15CGTmcEventLinksC1Ev=0x0934c718 _ZN15CGTmcEventLinksD1Ev=0x0934c6c4 _ZN14CGTmcEventLinkC1ERK18CGTmcEventLocationRKj=0x0934a4f0 _ZN14CGTmcEventLinkD1Ev=0x0934a518 */
#include "CGTmcData.h"
#include "CHBTrace.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

extern const CHBTraceInfo traceCheckForChanges __asm__("d_09d8ad7c");
extern const CHBTraceInfo traceAddMessage __asm__("d_09d8acf8");
extern const char tmcDataSource[] __asm__("s_09a137d0");
extern const char s_checkForChanges[] __asm__("s_09a13dd8");
extern const char s_alreadyInList[] __asm__("s_09a13c1c");
extern const char s_tooManyMessages[] __asm__("s_09a13c50");
extern const char s_addMessage[] __asm__("s_09a13c80");

void CGTmcData::checkForChanges(const CGTmcChangeList &changes)
{
    CHBTrace trace(&traceCheckForChanges);
    trace.info(s_checkForChanges, changes.count());
    for (int i = 0; i < changes.count(); i++) {
        CGTmcEvent event;
        switch (changes.at(i).m_kind) {
        case 0: {
            const CGTmcChange &change = changes.at(i);
            retrieveMessage(change, event);
            addMessage(event);
            break;
        }
        case 2: {
            const CGTmcChange &change = changes.at(i);
            retrieveMessage(change, event);
            updateMessage(event);
            break;
        }
        case 1:
            deleteMessage(changes.at(i).m_id);
            break;
        }
    }
}

void CGTmcData::addMessage(const CGTmcEvent &event)
{
    CHBTrace trace(&traceAddMessage);
    CGTmcEventLinks links;
    if (m_events.count() < 2000) {
        CGTmcEventItem *item = new CGTmcEventItem;
        *static_cast<CGTmcEvent *>(item) = event;
        item->calculateBoundingRect();
        int isInserted = m_events.insert(event.m_id, item);
        if (!isInserted) {
            trace.warning(s_alreadyInList, event.m_id);
            deleteMessage(event.m_id);
            isInserted = m_events.insert(event.m_id, item);
            if (!isInserted) {
                hbAssertFailed(1345, tmcDataSource);
                delete item;
                return;
            }
        }
        for (int i = 0; i < event.m_locations.count(); i++)
            links.insert(CGTmcEventLink(event.m_locations.at(i), event.m_id));
    } else {
        trace.warning(s_tooManyMessages);
    }
    for (int i = 0; i < links.count(); i++)
        m_links.insert(CGTmcEventLink(links.at(i).m_location, event.m_id));
    trace.info(s_addMessage, event.m_id, event.m_locations.count(), links.count());
}
