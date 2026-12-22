/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringaSERKS_=0x080641d0 _ZN12CHBVariant64C1Ev=0x08328cc4 _ZN12CHBVariant64D1Ev=0x08305d40 _ZN9CMediaRowC1Ev=0x08f5b518 _ZN9CMediaRowD1Ev=0x08f5b550 _ZN14CPlaylistEntryC1Ev=0x09077a40 _ZN14CPlaylistEntryD1Ev=0x087743ec _ZN18CPlaylistEntryListC1Ev=0x08774414 _ZN18CPlaylistEntryListD1Ev=0x08776d68 */
#include "CHBTrace.h"
#include "CPMMEMediaRecorderPresCtrl.h"

extern const CHBTraceInfo traceSelectResult __asm__("d_09cf9548");
extern const char sIndexBelowZero[] __asm__("s_09602ce4");
extern const char sIndexForTracklist[] __asm__("s_09602d80");
extern const char sSelectRequest[] __asm__("s_09602de0");
extern const char sMyId[] __asm__("s_09602dd4");
extern const char sFid[] __asm__("s_09602ddc");
extern const char sPlayable[] __asm__("s_09602e48");
extern const char sProtected[] __asm__("s_09602e64");
extern const char sDelSelect[] __asm__("s_09602e80");
extern const char sEmptyName[] __asm__("s_09602290");
extern const char sMangleEmptyFilename[] __asm__("s_09602ea8");
extern const char sSelectAllDummy[] __asm__("s_09602ed4");
void stripExtension(CHBString &name) __asm__("FUN_0879cec8");
int ftypeFromId(const long long &id) __asm__("FUN_0879ce0c");

void CPMMEMediaRecorderDelete::vcSelectResult(CMediaResultSet *result, SDmsClientView &view)
{
    CHBTrace trace(&traceSelectResult);
    CPlaylistEntryList entries;
    int index = 0;
    int flags = 0;
    if (view.m_164 != 0)
        flags = 16;
    entries.clear();
    unsigned count = result->rowCount();
    if (count != 0) {
        CMediaRow row;
        CHBVariant64 value;
        CHBString name;
        result->row(0, row);
        int first = row.get(4).toInt();
        int offset = row.get(7).toInt();
        index = first + offset;
        if (index < 0) {
            trace.error(sIndexBelowZero);
            index = 0;
        }
        trace.info(sIndexForTracklist, index, first, offset, count, row.get(0).toUInt64());
        for (unsigned i = 0; i < count; i++) {
            CPlaylistEntry entry;
            result->row(i, row);
            value = row.get(0);
            entry.id = value.toUInt64();
            value = row.get(1);
            name = value.toString();
            value = row.get(2);
            entry.displayName = value.toString();
            int contentType = row.get(3).toInt();
            if (contentType > 0)
                stripExtension(name);
            entry.name = name;
            if (trace.isEnabled(64))
                trace.debug(sSelectRequest, i, view.viewId == 1 ? sMyId : sFid, entry.id, view.m_8, contentType,
                            entry.name.c_str());
            if (contentType == -1)
                entry.type = 4;
            else
                entry.type = ftypeFromId((long long)contentType);
            value = row.get(5);
            entry.flags = flags | (value.toInt() == 0 ? 4 : 0);
            if (trace.isEnabled(64))
                trace.debug(sPlayable, value.toInt(), entry.flags);
            value = row.get(6);
            entry.flags |= value.toInt() == 0 ? 0 : 2;
            if (trace.isEnabled(64))
                trace.debug(sProtected, value.toInt(), entry.flags);
            unsigned max = row.get(8).toUInt();
            unsigned min = row.get(9).toUInt();
            if (max != min)
                entry.flags |= 64;
            else if (max == 1)
                entry.flags |= 32;
            if (trace.isEnabled(64))
                trace.debug(sDelSelect, max, max, entry.flags);
            if (contentType == -1) {
                if (entry.name == CHBString(sEmptyName)) {
                    trace.info(sMangleEmptyFilename);
                    entry.name = view.m_60;
                    entry.flags |= 16;
                }
            }
            entry.m_20 = 0;
            entries.append(entry);
        }
        CPlaylistEntry selectAll;
        selectAll.type = 12;
        int selectAllFlags = selectAll.flags;
        if (m_1dc != 0)
            selectAllFlags |= 32;
        selectAll.flags = selectAllFlags;
        entries.append(selectAll);
        trace.info(sSelectAllDummy, selectAll.flags);
    }
    m_listener->onEntryList(entries, index);
}
