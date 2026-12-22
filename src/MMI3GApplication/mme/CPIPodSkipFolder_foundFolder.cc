/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN16SSkipFolderLevelC1Ev=0x087b5a34 _ZN16SSkipFolderLevelD1Ev=0x087b5a54 _ZN12CPFolderPathC1Ev=0x08774414 _ZN12CPFolderPathD1Ev=0x08776d68 */
#include "CPIPodSkipFolder.h"

extern const CHBTraceInfo traceFoundFolder __asm__("d_09cf9d44");
extern const CHBString emptyName __asm__("d_09a6b4c0");
extern const char pathSeparator[] __asm__("s_0960d778");
extern const char msgPathEmpty[] __asm__("s_0960d81c");
extern const char msgFileNameEmpty[] __asm__("s_0960d878");
extern const char msgFound[] __asm__("s_0960d8b4");

void CPIPodSkipFolder::foundNextPlayableFolder()
{
    CHBTrace trace(&traceFoundFolder);
    CSkipFolderObserver *observer = m_observer;
    if (observer) {
        m_observer = 0;
        if (m_levels.count() <= 0) {
            trace.error(msgPathEmpty);
            return;
        }
        CPFolderPath path;
        CHBString name(emptyName);
        int sequence = 0;
        for (int i = 0; i < m_levels.count(); i++) {
            SSkipFolderLevel &level = m_levels[i];
            if (!level.m_isKnown) {
                level.m_entry.m_contentType = 4;
                makeEntryID(level.m_entry.m_id, level.m_offset, sequence, level.m_name.c_str());
                level.m_entry.m_flags = 0;
                level.m_entry.m_length = 0;
                if (level.m_entry.m_name.isEmpty())
                    trace.error(msgFileNameEmpty, level.m_name.c_str(), i);
                level.m_entry.m_title = level.m_name;
                level.m_isKnown = 1;
            }
            path.append(level.m_entry);
            name.append(pathSeparator);
            name.append(level.m_entry.m_name);
            sequence = m_sequenceNumbers->sequenceNumber(level.m_entry.m_id);
        }
        int count = m_levels.last().m_childCount;
        if (trace.isEnabled(64))
            trace.debug(msgFound, name.c_str(), count, ((const CPFolderPath &)path).last().m_id);
        if (m_backward)
            observer->onNextPlayableFolder(path, count, count - 1);
        else
            observer->onNextPlayableFolder(path, count, 0);
    }
}
