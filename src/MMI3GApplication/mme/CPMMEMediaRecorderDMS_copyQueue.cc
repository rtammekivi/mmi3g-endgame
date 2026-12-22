/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN12CHBVariant64C1Ev=0x08328cc4 _ZN12CHBVariant64C1Ei=0x08328d14 _ZN12CHBVariant64C1Ej=0x08328d00 _ZN12CHBVariant64C1Ey=0x08328d38 _ZN12CHBVariant64C1Ex=0x08328da4 _ZN12CHBVariant64C1ERK14CHBVariantList=0x08328f10 _ZN12CHBVariant64D1Ev=0x08305d40 _ZN14CHBVariantListD1Ev=0x083288a0 _ZN21CHBVariantListBuilderC1Eii=0x08334270 _ZN21CHBVariantListBuilderD1Ev=0x083341c8 _ZN9CMediaRowC1Ev=0x08f5b518 _ZN9CMediaRowD1Ev=0x08f5b550 */
#include "CPMMEMediaRecorderDMS.h"

extern const CHBTraceInfo traceCopyQueue __asm__("d_09cf978c");
extern const char sCopyQueue[] __asm__("s_096048ec");
extern const char sNoFacade[] __asm__("s_09603e30");
extern const char fmtText[] __asm__("s_09604554");
extern const char sqlInsertRecursive[] __asm__("s_0960491c");
extern const char sqlInsertFolder[] __asm__("s_0960493c");
extern const char sqlInsertTypeRecursive[] __asm__("s_0960495c");
extern const char sqlInsertTypeFolder[] __asm__("s_09604980");
extern const char textAdding[] __asm__("s_096049a8");
extern const char textRemoving[] __asm__("s_096049b0");
extern const char sFolder[] __asm__("s_096049bc");
extern const char sSql[] __asm__("s_09604868");
extern const char sSelectedFolders[] __asm__("s_096049d4");
extern const char sqlInsertSingle[] __asm__("s_09604a08");
extern const char sItem[] __asm__("s_09604a28");
extern const char sPlaylist[] __asm__("s_09604898");
extern const char sUnsupported[] __asm__("s_09604a40");

void CPMMEMediaRecorderDMS::executeCopyQueueEntry(const unsigned long long &entryID, const int &entryType, int isRecursive,
                                            const unsigned &mediaType, int isSelected, const int &kind, int isContent)
{
    CHBTrace trace(&traceCopyQueue);
    trace.info(sCopyQueue);
    int valid = 0;
    m_trackCount = 0;
    if (!m_dmsFacade) {
        trace.error(sNoFacade);
        m_presCtrl->updateFolderEmpty(int(valid));
        return;
    }
    valid = 1;
    CHBString sql;
    if ((entryType == 4 || entryType == 7 || entryType == 8 || entryType == 9 || entryType == 11) != 0) {
        if (kind == 0) {
            if (isRecursive)
                sql.format(fmtText, sqlInsertRecursive);
            else
                sql.format(fmtText, sqlInsertFolder);
        } else {
            if (isRecursive)
                sql.format(fmtText, sqlInsertTypeRecursive);
            else
                sql.format(fmtText, sqlInsertTypeFolder);
        }
        CHBVariantListBuilder builder(3, 1);
        builder.append(CHBVariant64((unsigned)toFlag(isSelected)));
        builder.append(CHBVariant64(entryID));
        builder.append(CHBVariant64(mediaType));
        if (kind != 0)
            builder.append(CHBVariant64(fileTypeOf(kind)));
        CHBVariant64 arguments(builder.list());
        trace.info(sFolder, isSelected ? textAdding : textRemoving, entryID);
        if (trace.isEnabled(64))
            trace.debug(sSql, sql.c_str());
        m_dmsFacade->execute((CMediaDMSListener *)this, sql, 0, &arguments, 1);
        selectFolderTree(entryID, mediaType, isSelected, m_folderKind);
        if (isContent) {
            const CPlaylistEntryList &path = m_presCtrl->folderPath();
            int allSelected = 0;
            int selected = 0;
            if (path.size() == 2) {
                for (; selected < m_folders.size(); selected++) {
                    if (path[1].id == m_folders[selected].id) {
                        m_folders[selected].isSelected = toFlag(isSelected);
                        break;
                    }
                }
                allSelected = 1;
            } else if (path.size() == 1) {
                for (int i = 0; i < m_folders.size(); i++) {
                    if (entryID == m_folders[i].id)
                        m_folders[i].isSelected = toFlag(isSelected);
                    if (m_folders[i].isSelected == 1)
                        selected++;
                }
                trace.info(sSelectedFolders, selected, m_folders.size());
                allSelected = selected == m_folders.size();
            }
            m_presCtrl->updateFolderEmpty(allSelected);
        } else {
            requestParentFolder(entryID, 1);
        }
    } else if ((entryType == 1 || entryType == 2 || entryType == 3 || entryType == 10) != 0) {
        sql.format(fmtText, sqlInsertSingle);
        CHBVariantListBuilder builder(2, 1);
        builder.append(CHBVariant64((unsigned)toFlag(isSelected)));
        builder.append(CHBVariant64(entryID));
        CHBVariant64 arguments(builder.list());
        trace.info(sItem, isSelected ? textAdding : textRemoving, entryID);
        if (trace.isEnabled(64))
            trace.debug(sSql, sql.c_str());
        m_dmsFacade->execute((CMediaDMSListener *)this, sql, 0, &arguments, 1);
        requestParentFolder(entryID, 0);
    } else {
        int empty;
        if (entryType == 5) {
            empty = 0;
            trace.info(sPlaylist);
        } else {
            empty = 0;
            trace.info(sUnsupported);
        }
        m_presCtrl->updateFolderEmpty(int(empty));
    }
}
