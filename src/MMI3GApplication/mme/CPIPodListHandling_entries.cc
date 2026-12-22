/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN12CPFolderPathC1Ev=0x08774414 _ZN12CPFolderPathD1Ev=0x08776d68 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN14SIPodListEntryC1Ev=0x08787e3c _ZN14SIPodListEntryD1Ev=0x08787e5c */
#include "CPIPodListHandling.h"
#include "CPIPodPlayerPresCtrl.h"

void getEntryName(const CHBString &path, CHBString &name) __asm__("FUN_0878f378");
void getEntryFileName(const long long &position, CHBString &name) __asm__("FUN_0878bdc0");

extern const CHBTraceInfo traceEntries __asm__("d_09cf895c");
extern const char msgAborted[] __asm__("s_095f3ab0");
extern const char msgIncompleteMetadata[] __asm__("s_095f3b00");
extern const char msgFailed[] __asm__("s_095f3b60");
extern const char msgGotList[] __asm__("s_095f3ba0");
extern const char msgIncomplete[] __asm__("s_095f3bf0");
extern const char msgEntry[] __asm__("s_095f3c40");
extern const char msgNoMetadata[] __asm__("s_095f3c5c");
extern const char msgWaiting[] __asm__("s_095f3c80");
extern const char msgQueuedAborted[] __asm__("s_095f3cec");
extern const char msgQueued[] __asm__("s_095f3d54");
extern const char msgReady[] __asm__("s_095f3dd4");
extern const char msgUndefined[] __asm__("s_095f3e10");
extern const unsigned listMetadata __asm__("d_095f43dc");
extern const char *filterNames[9] __asm__("d_09a39cec");
extern const char *filterTitles[9] __asm__("d_09a39cc8");

void CPIPodFolderList::onEntries()
{
    CHBTrace trace(&traceEntries);
    switch (m_listState) {
    case LIST_STATE_REQUESTED: {
        m_listState = LIST_STATE_READY;
        bool failed = false;
        if (m_isUninitialized) {
            trace.warning(msgAborted);
            return;
        }
        if (m_isPlaybackList) {
            int result = m_player->listResult();
            if (result == 1) {
                trace.warning(msgIncompleteMetadata, m_entryCount, m_player->entries().count());
                if (m_player->entries().count() <= 0)
                    failed = true;
            } else if (result != 0) {
                trace.error(msgFailed, result);
                failed = true;
            } else {
                if (trace.isEnabled(64))
                    trace.debug(msgGotList, m_firstEntry, m_player->entries().count());
            }
        } else {
            int result = m_explorer->result();
            if (result == 1) {
                trace.warning(msgIncomplete, m_entryCount, m_explorer->entries().count());
                if (m_explorer->entries().count() <= 0)
                    failed = true;
            } else if (result != 0) {
                trace.error(msgFailed, result);
                failed = true;
            } else {
                if (trace.isEnabled(64))
                    trace.debug(msgGotList, m_firstEntry, m_explorer->entries().count());
            }
        }
        if (failed) {
            m_responses->responseError(0x80000000);
            return;
        }
        SIPodListEntry entry;
        int offset = 0;
        int folder = 0;
        int level = 0;
        CHBString name;
        CPFolderPath list;
        int i;
        m_data->mapper().splitEntryID(m_browsePath.last().m_id, folder, offset, level);
        if (m_isPlaybackList) {
            const CPlayerEntryList &entries = m_player->entries();
            if (entries.count() > 0) {
                m_entries.clear();
                for (i = 0; i < entries.count(); i++) {
                    offset = entries[i].m_number - 1;
                    entry.m_entry.m_contentType = 1;
                    entry.m_entry.m_flags = 0;
                    entry.m_entry.m_length = 0;
                    if (entries[i].m_values.size() > 0) {
                        const CHBString &title = entries[i].m_values[0].text;
                        name = title;
                        entry.m_entry.m_id = CPIPodFolderIDMapper::entryID(offset, folder, name.c_str());
                        getEntryFileName((unsigned)offset, entry.m_fileName);
                        entry.m_entry.m_name = name;
                        entry.m_entry.m_title = name;
                        if (trace.isEnabled(64))
                            trace.debug(msgEntry, offset, entry.m_fileName.c_str(), entry.m_entry.m_id,
                                        entry.m_entry.m_name.c_str());
                        m_entries.append(entry);
                        list.append(entry.m_entry);
                    } else {
                        trace.error(msgNoMetadata, offset);
                    }
                }
            }
        } else {
            const CExplorerEntryList &entries = m_explorer->entries();
            if (entries.count() > 0) {
                m_entries.clear();
                for (i = 0; i < entries.count(); i++) {
                    offset = entries[i].m_index;
                    entry.m_entry.m_contentType = entries[i].m_type == 1 ? 1 : 4;
                    entry.m_entry.m_flags = 0;
                    entry.m_entry.m_length = 0;
                    getEntryName(entries[i].m_name, name);
                    entry.m_fileName = name;
                    entry.m_entry.m_id = CPIPodFolderIDMapper::entryID(offset, folder, entry.m_fileName.c_str());
                    for (int j = 0; j < entries[i].m_values.size(); j++) {
                        if (entries[i].m_values[j].type == 1) {
                            name = entries[i].m_values[j].text;
                            break;
                        }
                    }
                    if (entries[i].m_type == 1) {
                        entry.m_entry.m_name = name;
                        entry.m_entry.m_title = name;
                    } else {
                        entry.m_entry.m_name = name;
                        entry.m_entry.m_title = entry.m_fileName;
                        if (level == 1) {
                            for (int k = 0; k < 9; k++) {
                                if (CHBString(filterNames[k]) == entry.m_entry.m_name) {
                                    entry.m_entry.m_name = CHBString(filterTitles[k]);
                                    entry.m_entry.m_flags |= 16;
                                }
                            }
                        } else if (CHBString(filterNames[8]) == entry.m_entry.m_name) {
                            entry.m_entry.m_name = CHBString(filterTitles[8]);
                            entry.m_entry.m_flags |= 16;
                        }
                    }
                    if (trace.isEnabled(64))
                        trace.debug(msgEntry, offset, entry.m_fileName.c_str(), entry.m_entry.m_id,
                                    entry.m_entry.m_name.c_str());
                    m_entries.append(entry);
                    list.append(entry.m_entry);
                }
            }
        }
        m_responses->responsePlaylist((const CPlaylist &)list, m_firstEntry);
        break;
    }
    case LIST_STATE_WAITING:
        trace.info(msgWaiting);
        m_listState = LIST_STATE_READY;
        break;
    case LIST_STATE_QUEUED:
        if (m_isUninitialized) {
            trace.warning(msgQueuedAborted);
            m_listState = LIST_STATE_READY;
        } else {
            trace.error(msgQueued);
            m_listState = LIST_STATE_REQUESTED;
            int session = m_data->m_session;
            m_explorer->requestEntries(this, session, m_firstEntry + 1, m_entryCount, &listMetadata);
        }
        break;
    case LIST_STATE_READY:
        trace.error(msgReady);
        break;
    default:
        trace.error(msgUndefined, m_listState);
        break;
    }
}
