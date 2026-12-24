/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 memset=0x0804b7cc strncpy=0x0804b1ac */
#include "CGAudioManagementFiles.h"

extern "C" {
void *memset(void *data, int value, unsigned size);
char *strncpy(char *destination, const char *source, unsigned size);
}

extern const CHBTraceInfo tracePosixPath __asm__("d_09ce1b64");
extern const char *const numberFormat __asm__("d_09a3812c");
extern const char sRequestFile[] __asm__("s_0958ec2c");
extern const char sExtension[] __asm__("s_0958ec78");
extern const char sRequestFolder[] __asm__("s_0958ec80");
extern const char sNotFound[] __asm__("s_0958e934");
extern const char sResult[] __asm__("s_0958ecc4");

void CGAudioManagementDevCtrl::handlePOSIXGetPath(const int &id)
{
    CHBTrace trace(&tracePosixPath);
    CMediaPathReply reply;
    memset(&reply, 0, sizeof reply);
    int status = REPLY_NOT_FOUND;
    reply.m_id = id;
    int folderId = ((unsigned)id >> 16) << 16;
    if ((id & 0xffff) != 0) {
        if (trace.isEnabled(64))
            trace.debug(sRequestFile, folderId & 0xffff, reply.m_id & 0xffff, reply.m_id);
        int index = m_files.indexOf(folderId);
        if (index != -1) {
            CMediaFileList &files = m_files.value(index);
            for (int i = 0; i < files.count(); i++) {
                if (reply.m_id == files[i].m_id) {
                    CHBString path = getPath(folderId);
                    path += files[i].m_name;
                    CHBString number;
                    number.format(numberFormat, i);
                    path += number;
                    path += sExtension;
                    reply.m_size = (unsigned)path.size() + 1 > 599 ? 600 : path.size() + 1;
                    strncpy(reply.m_path, path.c_str(), 601);
                    status = REPLY_OK;
                    break;
                }
            }
        }
    } else {
        trace.info(sRequestFolder, folderId, id);
        CHBString path = getPath(folderId);
        if (path.length() != 0) {
            reply.m_size = (unsigned)path.size() + 1 > 599 ? 600 : path.size() + 1;
            strncpy(reply.m_path, path.c_str(), 601);
            status = REPLY_OK;
        }
    }
    if (status == REPLY_NOT_FOUND) {
        trace.warning(sNotFound);
        reply.m_size = 0;
        reply.m_type = -1;
    } else {
        trace.info(sResult, reply.m_id, reply.m_path);
    }
    m_replies->posixPath(reply, status);
}
