/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN12CHBVariant64C1Ei=0x08328d14 _ZN12CHBVariant64C1Ej=0x08328d00 _ZN12CHBVariant64C1Ey=0x08328d38 _ZN12CHBVariant64C1Ex=0x08328da4 _ZN12CHBVariant64C1ERK14CHBVariantList=0x08328f10 _ZN12CHBVariant64D1Ev=0x08305d40 _ZN14CHBVariantListD1Ev=0x083288a0 _ZN21CHBVariantListBuilderC1Eii=0x08334270 _ZN21CHBVariantListBuilderD1Ev=0x083341c8 _ZN9CMediaRowC1Ev=0x08f5b518 _ZN9CMediaRowD1Ev=0x08f5b550 */
#include "CPMMEMediaRecorderDMS.h"

extern const CHBTraceInfo traceSelectEntry __asm__("d_09cf97a4");
extern const char sContentFilter[] __asm__("s_09604ad4");
extern const char sFolder[] __asm__("s_09604b00");
extern const char sSelectAll[] __asm__("s_09604b1c");
extern const char sFolderSelected[] __asm__("s_09604b38");
extern const char sFolderAllSelected[] __asm__("s_09604b68");
extern const char sEntrySelected[] __asm__("s_09604ba4");
extern const char sExecuting[] __asm__("s_09604bd4");
extern const char sNonContent[] __asm__("s_09604bfc");
extern const char sqlRootFolder[] __asm__("s_09604608");

const char *entryTypeName(int type) __asm__("FUN_09077b74");

static inline const unsigned long long &folderID(const SRecorderFolder &folder)
{
    return folder.id;
}

static inline const char *typeName(const SRecorderFolder &folder)
{
    return entryTypeName(folder.kind);
}

void CPMMEMediaRecorderDMS::selectEntry(int isContentFilter, const CPlaylistEntryList &levels, const int &source,
                                        const unsigned long long &entryID, const int &entryType, int isRecursive,
                                        const unsigned &mediaType, int isSelected)
{
    CHBTrace trace(&traceSelectEntry);
    if (isContentFilter) {
        trace.info(sContentFilter);
        for (int i = 0; i < m_folders.size(); i++)
            trace.info(sFolder, folderID(m_folders[i]), typeName(m_folders[i]));
        if (levels.size() == 1) {
            if (source == 1) {
                trace.info(sSelectAll);
                for (int i = 0; i < m_folders.size(); i++)
                    m_folders[i].isSelected = toFlag(isSelected);
            } else {
                trace.info(sFolderSelected, entryID, entryTypeName(entryType));
                for (int i = 0; i < m_folders.size(); i++) {
                    if (entryID == m_folders[i].id) {
                        m_folders[i].isSelected = toFlag(isSelected);
                        break;
                    }
                }
            }
        } else if (levels.size() == 2 && source == 1) {
            trace.info(sFolderAllSelected, entryID, entryTypeName(entryType));
            for (int i = 0; i < m_folders.size(); i++) {
                if (entryID == m_folders[i].id) {
                    m_folders[i].isSelected = toFlag(isSelected);
                    break;
                }
            }
        } else {
            trace.info(sEntrySelected, entryID, entryTypeName(entryType));
            m_folderKind = selectionKind(levels[1].type);
            executeCopyQueueEntry(entryID, entryType, isRecursive, mediaType, isSelected, m_folderKind, 0);
            return;
        }
        trace.info(sExecuting);
        CHBVariantListBuilder builder(5, 1);
        builder.append(CHBVariant64(entryType));
        builder.append(CHBVariant64(isRecursive));
        builder.append(CHBVariant64(mediaType));
        builder.append(CHBVariant64(isSelected));
        builder.append(CHBVariant64(mediaType));
        CHBVariant64 arguments(builder.list());
        m_rootFolderQuery = m_dmsFacade->selectQuery((CMediaDMSListener *)this, CHBString(sqlRootFolder), 0, -1, 0, 0,
                                               &arguments, -1);
    } else {
        trace.info(sNonContent);
        m_folderKind = 0;
        executeCopyQueueEntry(entryID, entryType, isRecursive, mediaType, isSelected, m_folderKind, 0);
    }
}
