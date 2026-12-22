/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN16CHBMessageStreamC1ERKS_=0x0807d454 _ZN16CHBMessageStreamD1Ev=0x0807d524 _ZN13CHBParaStringC1ERK9CHBStringjiPFS0_PKciEPFiS2_PcicEc=0x08c57028 _ZN13CHBParaStringD1Ev=0x08c57098 _ZN13CHBParaString14readFromStreamEP9CHBStreami=0x08c57460 _ZN10CHBParaTagC1Ei=0x0809cbd0 _ZN10CHBParaTagD1Ev=0x0809cfb4 _ZN12CMediaFolderC1Ev=0x085d43d0 _ZN16CMediaFolderListC1Ev=0x085d43e8 _ZN16CMediaFolderListD1Ev=0x085d4898 */
#include "CGAudioManagementFiles.h"
#include "CHBParaString.h"
#include "CHBParaTag.h"

extern const CHBTraceInfo traceFolderInfo __asm__("d_09ce19a8");
extern const char sEmpty[] __asm__("s_0958df84");
extern const char sParseError[] __asm__("s_0958f0bc");
extern const char sInsert[] __asm__("s_0958f0d8");
extern const char sFolderName[] __asm__("s_0958f108");
extern const char sFolderId[] __asm__("s_0958f124");
extern const char sCountFiles[] __asm__("s_0958f14c");
extern const char sCountPlayLists[] __asm__("s_0958f170");
extern const char sParentFolderId[] __asm__("s_0958f194");
extern const char sExpectedFiles[] __asm__("s_0958f1b4");

enum { NO_FOLDER = 0xffff0000 };

void CGAudioManagementDevCtrl::handleFolderInfo()
{
    CHBTrace trace(&traceFolderInfo);
    if (m_countFiles < 0)
        m_countFiles = 0;
    if (m_player != 0) {
        bool failed = false;
        CHBMessageStream stream(m_player->folderInfo()->data().stream());
        CHBParaString text(CHBString(sEmpty), 30, 0, 0, 0, '?');
        CHBParaTag number(0);
        CMediaFolder folder;
        int parentId = NO_FOLDER;
        for (;;) {
            bool nameFailed = failed || !text.readFromStream(&stream, 0);
            folder.m_name = text.getValue();
            bool idFailed = nameFailed || !number.read(&stream, 0);
            folder.m_id = number.currentValue() << 16;
            bool filesFailed = idFailed || !number.read(&stream, 0);
            folder.m_countFiles = number.currentValue();
            bool listsFailed = filesFailed || !number.read(&stream, 0);
            int countPlayLists = number.currentValue();
            bool parentFailed = listsFailed || !number.read(&stream, 0);
            failed = parentFailed;
            parentId = number.currentValue() << 16;
            if (parentFailed) {
                trace.error(sParseError);
            } else if (folder.m_id != NO_FOLDER) {
                trace.info(sInsert);
                if (trace.isEnabled(64))
                    trace.debug(sFolderName, folder.m_name.c_str());
                if (trace.isEnabled(64))
                    trace.debug(sFolderId, (unsigned)folder.m_id >> 16, folder.m_id);
                trace.info(sCountFiles, folder.m_countFiles);
                trace.info(sCountPlayLists, countPlayLists);
                trace.info(sParentFolderId, parentId);
                int index = m_folders.indexOf(parentId);
                if (index != -1) {
                    CMediaFolderList &folders = m_folders.value(index);
                    int isNew = 1;
                    for (int i = 0; i < folders.count() && isNew; i++)
                        isNew = folder.m_id == folders.at(i).m_id ? 0 : isNew;
                    if (isNew) {
                        folders.append(folder);
                        m_countFiles += folder.m_countFiles;
                    }
                } else {
                    CMediaFolderList folders;
                    folders.append(folder);
                    m_folders.insert(parentId, folders);
                    m_countFiles += folder.m_countFiles;
                }
            }
            if (folder.m_id == NO_FOLDER || failed || stream.m_size == 0)
                break;
        }
    }
    trace.info(sExpectedFiles, m_countFiles);
}
