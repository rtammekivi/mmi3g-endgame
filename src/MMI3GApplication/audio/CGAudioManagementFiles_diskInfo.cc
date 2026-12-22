/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN10CMediaFileC1Ev=0x085d4334 _ZN10CMediaFileD1Ev=0x085d435c _ZN14CMediaFileListC1Ev=0x085d43b0 _ZN14CMediaFileListD1Ev=0x085d4908 */
#include "CGAudioManagementFiles.h"

extern const CHBTraceInfo traceDiskInfo __asm__("d_09ce1a20");
extern const char sTitle[] __asm__("s_0958efb4");
extern const char sNewTrack[] __asm__("s_0958efc0");
extern const char sUpdated[] __asm__("s_0958ef94");
extern const char sAllReceived[] __asm__("s_0958f014");
extern const char sIgnored[] __asm__("s_0958f070");

enum { MEDIUM_TYPE_CDDA = 1 };

void CGAudioManagementDevCtrl::handleDiskInfo()
{
    CHBTrace trace(&traceDiskInfo);
    if (m_player != 0) {
        if (m_activeMedium != 0 && m_media.count() != 0 && m_media[m_activeMedium - 1].m_type == MEDIUM_TYPE_CDDA) {
            CMediaFile file;
            int index = m_files.indexOf(ROOT_FOLDER);
            if (index != -1) {
                CMediaFileList &files = m_files.value(index);
                int count = m_player->diskInfo()->countTracks();
                for (int i = 0; i < count; i++) {
                    file.m_title = m_player->diskInfo()->title(i);
                    file.m_name = m_player->diskInfo()->name(i);
                    file.m_id = (unsigned short)m_player->diskInfo()->fileId(i) | ROOT_FOLDER;
                    file.m_length = m_player->diskInfo()->length(i);
                    if (file.m_name.length() == 0)
                        file.m_name.format(sTitle, i + 1);
                    if (trace.isEnabled(64))
                        trace.debug(sNewTrack, 1, file.m_id & 0xffff, file.m_id, file.m_title.c_str(), file.m_name.c_str(), file.m_length);
                    int isNew = 1;
                    int position = 0;
                    while (position < files.count() && isNew) {
                        if (file.isSame(files.at(position)))
                            isNew = 0;
                        else
                            position++;
                    }
                    if (isNew) {
                        files.append(file);
                        m_countReceivedFiles++;
                    } else {
                        CMediaFile &known = files.at(i);
                        known.m_name = file.m_name;
                        known.m_length = file.m_length;
                        if (known.m_title.length() == 0)
                            known.m_title = file.m_title;
                        trace.info(sUpdated);
                    }
                }
            } else {
                CMediaFileList files;
                int count = m_player->diskInfo()->countTracks();
                for (int i = 0; i < count; i++) {
                    file.m_title = m_player->diskInfo()->title(i);
                    file.m_name = m_player->diskInfo()->name(i);
                    file.m_id = (unsigned short)m_player->diskInfo()->fileId(i) | ROOT_FOLDER;
                    file.m_length = m_player->diskInfo()->length(i);
                    if (file.m_name.length() == 0)
                        file.m_name.format(sTitle, i + 1);
                    if (trace.isEnabled(64))
                        trace.debug(sNewTrack, 1, file.m_id & 0xffff, file.m_id, file.m_title.c_str(), file.m_name.c_str(), file.m_length);
                    files.append(file);
                    m_countReceivedFiles++;
                }
                m_files.insert(ROOT_FOLDER, files);
            }
            trace.info(sAllReceived);
            m_countFiles = m_countReceivedFiles;
        } else {
            trace.info(sIgnored);
        }
    }
    if (m_countFiles == m_countReceivedFiles)
        allFilesReceived();
}
