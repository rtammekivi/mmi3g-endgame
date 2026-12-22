/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-defer-pop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CSWStringC1Ev=0x08609ac0 _ZN9CSWStringC1EPKc=0x08609af8 _ZN9CSWStringD1Ev=0x08609ae0 _ZN14CSWFileRequestC1ERKS_=0x0869b010 _ZN14CSWFileRequestD1Ev=0x086d03bc _ZN14CSWFileRequestC1EiRK9CHBStringii=0x086d0314 _ZN14CSWFileRequestC1Eiiiiii=0x086d0374 _ZTV14CSWFileRequest=0x095c952c */
#include "CASWDLFSFileAccess.h"
#include "CHBTrace.h"

struct CSWFileStatus {
    int m_inode[2];
    int m_size;
    int m_12[15];
};

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
int filePosition(int handle) __asm__("FUN_086e9ffc");
int seekFile(int handle, int offset, int origin) __asm__("FUN_086e9bd0");
int fileStatus(int handle, CSWFileStatus *status) __asm__("FUN_086e80f8");
int createFileThread(const CSWFileRequest &request, const char *name) __asm__("FUN_0869b220");
CSWString currentDirectory() __asm__("FUN_086ec264");

extern int s_lastId __asm__("d_09a38480");
extern const CSWString s_threadName __asm__("d_09ce4848");
extern const CHBTraceInfo s_trace __asm__("d_09ce4854");
extern const char s_invalidHandle[] __asm__("s_095be8fc");
extern const char s_file[] __asm__("s_095be924");
extern const char s_tellFails[] __asm__("s_095be93c");
extern const char s_seekFails[] __asm__("s_095be954");
extern const char s_tellFails2[] __asm__("s_095be96c");
extern const char s_seekFails2[] __asm__("s_095be988");
extern const char s_statFails[] __asm__("s_095be9a4");
extern const char s_sizeDiffers[] __asm__("s_095be9c0");
extern const char s_startOpen[] __asm__("s_095be9e4");
extern const char s_startRead[] __asm__("s_095be9fc");
extern const char s_queueOpen[] __asm__("s_095bea14");
extern const char s_queueRead[] __asm__("s_095bea24");
extern const char s_useQueue[] __asm__("s_095bea34");
extern const char s_queueEmpty[] __asm__("s_095bea4c");
extern const char s_threadStopped[] __asm__("s_095bea5c");
extern const char s_removed[] __asm__("s_095bea84");
extern const char s_notFound[] __asm__("s_095beab0");
extern const char s_slash[] __asm__("s_095bead0");
extern const char s_driveRoot[] __asm__("s_095bead4");

int CASWDLFSFileAccess::nextId()
{
    if (++s_lastId == 0)
        s_lastId = 1;
    return s_lastId;
}

void CASWDLFSFileAccess::setDirectory(const CSWString &directory)
{
    int last = directory.length() - 1;
    if (directory.at(last) == '/')
        m_directory = directory.middle(0, last);
    else
        m_directory = directory;
}

int CASWDLFSFileAccess::fileSize(int handle)
{
    CHBTrace trace(&s_trace);
    if (handle == -1) {
        trace.error(s_invalidHandle);
        return -1;
    }
    int position = filePosition(handle);
    if (position == -1) {
        hbAssertFailed(206, s_file);
        trace.error(s_tellFails);
    }
    if (seekFile(handle, 0, 2) == -1) {
        hbAssertFailed(212, s_file);
        trace.error(s_seekFails);
    }
    int end = filePosition(handle);
    if (end == -1) {
        hbAssertFailed(219, s_file);
        trace.error(s_tellFails2);
    }
    if (seekFile(handle, position, 0) == -1) {
        hbAssertFailed(226, s_file);
        trace.error(s_seekFails2);
    }
    CSWFileStatus status;
    int size = -1;
    if (fileStatus(handle, &status) == -1) {
        hbAssertFailed(234, s_file);
        trace.error(s_statFails);
    } else {
        size = status.m_size;
    }
    if (end != size) {
        hbAssertFailed(242, s_file);
        trace.error(s_sizeDiffers, size, end);
    }
    return size;
}

CSWFileRequest::CSWFileRequest(const CSWFileRequest &other)
    : m_kind(other.m_kind), m_client(other.m_client), m_path(other.m_path), m_handle(other.m_handle),
      m_offset(other.m_offset), m_size(other.m_size), m_buffer(other.m_buffer), m_id(other.m_id), m_36(other.m_36),
      m_40(other.m_40), m_44(other.m_44), m_48(other.m_48), m_52(other.m_52), m_56(other.m_56)
{
}

void CASWDLFSFileAccess::start(const CSWFileRequest &request)
{
    CHBTrace trace(&s_trace);
    if (m_thread->state() == 32767) {
        if (request.m_kind == 1) {
            if (trace.isEnabled(64))
                trace.debug(s_startOpen, request.m_path.c_str());
        } else {
            if (trace.isEnabled(64))
                trace.debug(s_startRead, request.m_path.c_str());
        }
        int thread = createFileThread(request, s_threadName.c_str());
        if (thread == 32767)
            hbAssertFailed(301, s_file);
        m_thread->start(thread, request);
    } else {
        if (request.m_kind == 1) {
            if (trace.isEnabled(64))
                trace.debug(s_queueOpen, request.m_path.c_str());
        } else {
            if (trace.isEnabled(64))
                trace.debug(s_queueRead, request.m_path.c_str());
        }
        m_queue.append(request);
    }
}

void CASWDLFSFileAccess::startNext()
{
    CHBTrace trace(&s_trace);
    int count = m_queue.count();
    if (count > 0) {
        trace.info(s_useQueue);
        CSWFileRequest request(m_queue.at(count - 1));
        m_queue.removeLast();
        start(request);
    } else {
        trace.info(s_queueEmpty);
    }
}

void CASWDLFSFileAccess::cancel(int id)
{
    CHBTrace trace(&s_trace);
    if (m_thread->stop(id)) {
        trace.info(s_threadStopped, id);
        startNext();
        return;
    }
    for (int i = 0; i < m_queue.count(); i++) {
        if (m_queue.at(i).m_id == id) {
            trace.info(s_removed, id);
            m_queue.remove(i, i);
            return;
        }
    }
    trace.info(s_notFound, id);
}

int CASWDLFSFileAccess::read(int handle, int offset, int size, int client, int buffer)
{
    int id = nextId();
    CSWFileRequest request(id, client, handle, offset, size, buffer);
    start(request);
    return id;
}

int CASWDLFSFileAccess::open(int client, const char *name, int reserved, int mode)
{
    int id = nextId();
    CSWString separator;
    if (m_directory.length() && *name != '/')
        separator = CSWString(s_slash);
    CSWString path;
    if (static_cast<unsigned>(m_directory.length()) <= 2 || m_directory.middle(1, 3) != s_driveRoot)
        path = currentDirectory();
    path.append(m_directory + separator + CSWString(name));
    CSWFileRequest request(id, path.str(), client, mode);
    start(request);
    return id;
}
