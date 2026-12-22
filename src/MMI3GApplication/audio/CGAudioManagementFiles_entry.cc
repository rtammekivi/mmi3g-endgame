/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 memset=0x0804b7cc strncpy=0x0804b1ac */
#include "CGAudioManagementFiles.h"

extern "C" {
void *memset(void *data, int value, unsigned size);
char *strncpy(char *destination, const char *source, unsigned size);
}

extern const CHBTraceInfo traceFolderEntry __asm__("d_09ce1b70");
extern const char *numberFormat __asm__("d_09a3812c");
extern const char sRequest[] __asm__("s_0958ece0");
extern const char sFolderName[] __asm__("s_0958ed30");
extern const char sTitle[] __asm__("s_0958ed38");
extern const char sExtension[] __asm__("s_0958ec78");
extern const char sEndOfList[] __asm__("s_0958ed40");
extern const char sDeliverFile[] __asm__("s_0958ed54");
extern const char sDeliverFolder[] __asm__("s_0958edb0");

enum { ENTRY_FOLDER = 0, ENTRY_FILE = 1 };

void CGAudioManagementDevCtrl::handlePOSIXGetFolderEntry(const int &entry)
{
    CHBTrace trace(&traceFolderEntry);
    CMediaPathReply reply;
    memset(&reply, 0, sizeof reply);
    int status = REPLY_NOT_FOUND;
    int folderId = ((unsigned)entry >> 16) << 16;
    reply.m_id = END_OF_LIST;
    if (trace.isEnabled(64))
        trace.debug(sRequest, (unsigned)folderId >> 16, entry);
    if (folderId != m_folderId) {
        m_folderId = folderId;
        m_countListedFiles = 0;
        m_nextFile = 0;
        m_nextFolder = 0;
    }
    if (m_nextFolder != END_OF_LIST) {
        int index = m_folders.indexOf(m_folderId);
        if (index != -1) {
            CMediaFolderList &folders = m_folders.value(index);
            if (m_nextFolder < folders.count()) {
                CMediaFolder &folder = folders[m_nextFolder];
                CHBString name;
                name.format(sFolderName, folder.m_name.c_str(), m_nextFolder);
                strncpy(reply.m_path, name.c_str(), 601);
                reply.m_size = (unsigned)name.size() + 1 > 599 ? 600 : name.size() + 1;
                reply.m_type = ENTRY_FOLDER;
                reply.m_id = folder.m_id;
                m_nextFolder++;
                status = REPLY_OK;
            } else {
                if (folders.count() == m_nextFolder)
                    m_nextFolder = END_OF_LIST;
                reply.m_id = END_OF_LIST;
                status = REPLY_OK;
            }
        } else {
            m_nextFolder = END_OF_LIST;
            reply.m_id = END_OF_LIST;
            status = REPLY_OK;
        }
    }
    if (m_nextFolder == END_OF_LIST && m_nextFile != END_OF_LIST) {
        int index = m_files.indexOf(m_folderId);
        if (index != -1) {
            CMediaFileList &files = m_files.value(index);
            if (m_nextFile < files.count()) {
                CMediaFile &file = files[m_nextFile];
                CHBString name;
                if (file.m_name.length() != 0) {
                    name = file.m_name;
                    CHBString number;
                    number.format(numberFormat, m_nextFile);
                    name += number;
                } else if (!file.m_title.isEmpty()) {
                    name = file.m_title;
                    CHBString number;
                    number.format(numberFormat, m_nextFile);
                    name += number;
                } else {
                    name.format(sTitle, file.m_id & 0xffff);
                }
                name += sExtension;
                strncpy(reply.m_path, name.c_str(), 601);
                reply.m_size = (unsigned)name.size() + 1 > 599 ? 600 : name.size() + 1;
                reply.m_type = ENTRY_FILE;
                reply.m_id = file.m_id;
                m_nextFile++;
                status = REPLY_OK;
            } else {
                if ((files.count() ^ m_nextFile) == 0) {
                    m_countListedFiles = m_nextFile;
                    m_nextFile = END_OF_LIST;
                }
                reply.m_id = END_OF_LIST;
                status = REPLY_OK;
            }
        } else {
            m_countListedFiles = 0;
            m_nextFile = END_OF_LIST;
            reply.m_id = END_OF_LIST;
            status = REPLY_OK;
        }
    }
    if (m_nextFolder == END_OF_LIST && m_nextFile == END_OF_LIST) {
        m_nextFile = 0;
        m_nextFolder = 0;
    }
    if ((reply.m_id & 0xffff) == 0) {
        if (trace.isEnabled(64))
            trace.debug(sDeliverFile, (reply.m_id & 0xffff) == END_OF_LIST ? sEndOfList : reply.m_path, reply.m_id,
                        (unsigned)entry >> 16, (unsigned)reply.m_id >> 16, reply.m_id & 0xffff);
    } else {
        if (trace.isEnabled(64))
            trace.debug(sDeliverFolder, (reply.m_id & 0xffff) == END_OF_LIST ? sEndOfList : reply.m_path, reply.m_id,
                        (unsigned)entry >> 16, (unsigned)reply.m_id >> 16);
    }
    m_replies->posixFolderEntry(reply, status);
}
