/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN16CHBMessageStreamC1ERKS_=0x0807d454 _ZN16CHBMessageStreamD1Ev=0x0807d524 _ZN13CHBParaStringC1ERK9CHBStringjiPFS0_PKciEPFiS2_PcicEc=0x08c57028 _ZN13CHBParaStringD1Ev=0x08c57098 _ZN13CHBParaString14readFromStreamEP9CHBStreami=0x08c57460 _ZN10CHBParaTagC1Ei=0x0809cbd0 _ZN10CHBParaTagD1Ev=0x0809cfb4 _ZN10CHBParaTagC1Em=0x0809ce88 _ZN10CMediaFileC1Ev=0x085d4334 _ZN10CMediaFileD1Ev=0x085d435c _ZN14CMediaFileListC1Ev=0x085d43b0 _ZN14CMediaFileListD1Ev=0x085d4908 */
#include "CGAudioManagementFiles.h"
#include "CHBParaString.h"
#include "CHBParaTag.h"

extern const CHBTraceInfo traceFileInfo __asm__("d_09ce199c");
extern const char sEmpty[] __asm__("s_0958df84");
extern const char sParseError[] __asm__("s_0958ee00");
extern const char sInsert[] __asm__("s_0958ee20");
extern const char sParentFolderId[] __asm__("s_0958ee64");
extern const char sFileId[] __asm__("s_0958ee8c");
extern const char sEntryId[] __asm__("s_0958eeac");
extern const char sTitle[] __asm__("s_0958eecc");
extern const char sSeconds[] __asm__("s_0958eee8");
extern const char sMilliseconds[] __asm__("s_0958ef08");
extern const char sFileName[] __asm__("s_0958ef28");
extern const char sTooManyFiles[] __asm__("s_0958ef48");
extern const char sUpdated[] __asm__("s_0958ef94");

enum { NO_FILE = 0xffff, MEDIUM_TYPE_CDDA = 1 };

void CGAudioManagementDevCtrl::handleFileInfo()
{
    CHBTrace trace(&traceFileInfo);
    int type = m_activeMedium != 0 && m_media.count() != 0 ? m_media[m_activeMedium - 1].m_type : 0;
    int hasPlayer = m_player != 0;
    int isOther = type != MEDIUM_TYPE_CDDA;
    if (hasPlayer & isOther) {
        CHBMessageStream stream(m_player->fileInfo()->data().stream());
        int folderId = m_player->fileInfo()->folderId().value() << 16;
        CHBParaString text(CHBString(sEmpty), 255, 0, 0, 0, '?');
        CHBParaTag number(0);
        CHBParaTag time(0UL);
        CMediaFile file;
        int fileId;
        bool failed = false;
        for (;;) {
            bool idFailed = failed || !number.read(&stream, 0);
            fileId = number.currentValue();
            file.m_id = (((unsigned)folderId >> 16) << 16) | fileId;
            bool titleFailed = idFailed || !text.readFromStream(&stream, 0);
            file.m_title = text.getValue();
            bool timeFailed = titleFailed || !time.read(&stream, 0);
            unsigned milliseconds = time.currentLongValue();
            file.m_length = milliseconds / 1000;
            bool nameFailed = timeFailed || !text.readFromStream(&stream, 0);
            failed = nameFailed;
            file.m_name = text.getValue();
            if (nameFailed) {
                trace.error(sParseError);
            } else if (fileId != NO_FILE) {
                trace.info(sInsert);
                if (trace.isEnabled(64))
                    trace.debug(sParentFolderId, (unsigned)folderId >> 16);
                trace.info(sFileId, fileId);
                trace.info(sEntryId, file.m_id);
                if (trace.isEnabled(64))
                    trace.debug(sTitle, file.m_title.c_str());
                trace.info(sSeconds, file.m_length);
                trace.info(sMilliseconds, milliseconds);
                if (trace.isEnabled(64))
                    trace.debug(sFileName, file.m_name.c_str());
                int index = m_files.indexOf(folderId);
                if (index != -1) {
                    CMediaFileList &files = m_files.value(index);
                    int isNew = 1;
                    int position = 0;
                    while (position < files.count() && isNew) {
                        if (file.isSame(files.at(position)))
                            isNew = 0;
                        else
                            position++;
                    }
                    if (isNew) {
                        if (m_countFiles > m_countReceivedFiles) {
                            files.append(file);
                            m_countReceivedFiles++;
                        } else {
                            trace.error(sTooManyFiles, m_countFiles, m_countReceivedFiles + 1);
                        }
                    } else {
                        CMediaFile &known = files.at(position);
                        known.m_name = file.m_name;
                        known.m_length = file.m_length;
                        if (known.m_title.length() == 0)
                            known.m_title = file.m_title;
                        trace.info(sUpdated);
                    }
                } else if (m_countFiles > m_countReceivedFiles) {
                    CMediaFileList files;
                    files.append(file);
                    m_files.insert(folderId, files);
                    m_countReceivedFiles++;
                } else {
                    trace.error(sTooManyFiles, m_countFiles, m_countReceivedFiles + 1);
                }
            }
            if (fileId == NO_FILE || failed || stream.m_size == 0)
                break;
        }
    }
    if (m_countFiles == m_countReceivedFiles)
        allFilesReceived();
}
