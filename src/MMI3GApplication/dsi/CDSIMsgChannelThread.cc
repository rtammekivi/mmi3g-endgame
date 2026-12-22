/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -fcheck-new -fno-builtin */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN10CDSIStreamC1Ei=0x08700aec _ZN15CHBMemoryStreamC1Ei=0x0807dc60 _ZN15CHBMemoryStreamD1Ev=0x0807d524 _ZN10CDSIThreadC2Ev=0x08c781e8 _ZN10CDSIThreadD2Ev=0x08c78280 _ZN15CDSIDeviceFuncsC1Ev=0x08701dfc _ZN20CDSIMsgChannelThreadC1ERK20CDSIMsgChannelConfig=0x08701e40 _ZN20CDSIMsgChannelThreadD1Ev=0x087021fc _ZN20CDSIMsgChannelThreadD0Ev=0x087022a4 _ZTV20CDSIMsgChannelThread=0x095d5ec8 __movstrSI12_i4=0x0804d180 _Znwj=0x0807e738 _ZdlPv=0x0807e414 */
#include "CHBTrace.h"
#include "CDSIMsgChannelThread.h"

typedef unsigned size_t;

struct sigevent_t {
    int notify;
    int m_4[3];
};

extern const CHBTraceInfo s_ctor __asm__("d_09cf61e8");
extern const CHBTraceInfo s_execute __asm__("d_09cf61dc");
extern const CHBTraceInfo s_openData __asm__("d_09cf61d0");
extern const CHBTraceInfo s_closeData __asm__("d_09cf61c4");
extern const CHBTraceInfo s_readData __asm__("d_09cf61b8");
extern const CHBTraceInfo s_writeData __asm__("d_09cf61ac");
extern const CHBTraceInfo s_readDbg __asm__("d_09cf61a0");
extern const CHBTraceInfo s_pulseHandler __asm__("d_09cf6188");
extern const CHBTraceInfo s_unblockClient __asm__("d_09cf617c");
extern const char s_noDispatch[] __asm__("s_095d5ee8");
extern const char s_dispatchAllocated[] __asm__("s_095d5f2c");
extern const char s_noStreamPulse[] __asm__("s_095d5f64");
extern const char s_streamPulse[] __asm__("s_095d5fac");
extern const char s_noUnblockPulse[] __asm__("s_095d5fe4");
extern const char s_unblockPulse[] __asm__("s_095d6030");
extern const char s_noConnection[] __asm__("s_095d6078");
extern const char s_connection[] __asm__("s_095d60b4");
extern const char s_dbgDevice[] __asm__("s_095d60f0");
extern const char s_noDevice[] __asm__("s_095d6100");
extern const char s_dataDevice[] __asm__("s_095d6144");
extern const char s_dbgDeviceAttached[] __asm__("s_095d6180");
extern const char s_contextAllocated[] __asm__("s_095d61bc");
extern const char s_noContext[] __asm__("s_095d61f4");
extern const char s_threadName[] __asm__("s_095d6240");
extern const char s_notInitialized[] __asm__("s_095d6254");
extern const char s_file[] __asm__("s_095d6298");
extern const char s_timedOut[] __asm__("s_095d62b4");
extern const char s_blockError[] __asm__("s_095d62cc");
extern const char s_openForWriting[] __asm__("s_095d62ec");
extern const char s_openForReading[] __asm__("s_095d6324");
extern const char s_openingForWriting[] __asm__("s_095d635c");
extern const char s_openingForReading[] __asm__("s_095d6384");
extern const char s_closingForReading[] __asm__("s_095d63ac");
extern const char s_closingForWriting[] __asm__("s_095d63d8");
extern const char s_releasingClient[] __asm__("s_095d6404");
extern const char s_readVerify[] __asm__("s_095d6438");
extern const char s_noXtypes[] __asm__("s_095d6458");
extern const char s_readWriteError[] __asm__("s_095d6478");
extern const char s_reallocFailed[] __asm__("s_095d64b0");
extern const char s_msgReadFailed[] __asm__("s_095d64d8");
extern const char s_creatingStream[] __asm__("s_095d6504");
extern const char s_exception[] __asm__("s_095d6530");
extern const char s_invalidStream[] __asm__("s_095d6548");
extern const char s_statistics[] __asm__("s_095d6570");
extern const char s_readDbgVerify[] __asm__("s_095d65f8");
extern const char s_msgWriteFailed[] __asm__("s_095d6618");
extern const char s_unblocking[] __asm__("s_095d6668");
extern const char s_noPulse[] __asm__("s_095d6640");
extern const char s_pulseWriteError[] __asm__("s_095d66a0");
extern int s_writeBufferSize __asm__("d_09a395b8");
extern int s_lastReadSize __asm__("d_09a395bc");
extern int s_writeMessages __asm__("d_09a395c0");
extern int s_readMessages __asm__("d_09a395c4");

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
int *errnoPtr() __asm__("FUN_0804acc0") __attribute__((const));
int memset(void *dst, int value, size_t size) __asm__("FUN_0804b7cc");
void *malloc(size_t size) __asm__("FUN_0805e5e0");
void *realloc(void *p, size_t size) __asm__("FUN_0805e680");
void free(void *p) __asm__("FUN_0805e7a0");
size_t strlen(const char *s) __asm__("FUN_0804cc08");
int snprintf(char *dst, size_t size, const char *format, ...) __asm__("FUN_080492f0");
void *ocbCalloc(resmgr_context_t *ctp, void *attr) __asm__("FUN_08702f30");
void ocbFree(void *ocb) __asm__("FUN_08702f5c");
dispatch_t *dispatchCreate() __asm__("FUN_0804c1c0");
int dispatchDestroy(dispatch_t *dispatch) __asm__("FUN_0804aca4");
message_context_t *dispatchContextAlloc(dispatch_t *dispatch) __asm__("FUN_0804b318");
message_context_t *dispatchBlock(message_context_t *context) __asm__("FUN_0804d2b4");
int dispatchHandler(message_context_t *context) __asm__("FUN_08048d5c");
int pulseAttach(dispatch_t *dispatch, int flags, int code,
                int (*handler)(message_context_t *ctp, int code, unsigned flags, void *handle), void *handle)
    __asm__("FUN_080495ac");
int pulseDetach(dispatch_t *dispatch, int code, int flags) __asm__("FUN_0804d148");
int messageConnect(dispatch_t *dispatch, int flags) __asm__("FUN_0804a860");
int resmgrAttach(dispatch_t *dispatch, resmgr_attr_t *attr, const char *path, int type, unsigned flags,
                 const resmgr_connect_funcs_t *connect, const resmgr_io_funcs_t *io, void *handle)
    __asm__("FUN_08049948");
int resmgrDetach(dispatch_t *dispatch, int id, unsigned flags) __asm__("FUN_0804c0e0");
int resmgrMsgRead(resmgr_context_t *ctp, void *data, int size, int offset) __asm__("FUN_08049c74");
int resmgrMsgWrite(resmgr_context_t *ctp, const void *data, int size, int offset) __asm__("FUN_0804c6e4");
int iofuncAttrInit(iofunc_attr_t *attr, int mode, iofunc_attr_t *dattr, void *info) __asm__("FUN_08049520");
int iofuncAttrLock(iofunc_attr_t *attr) __asm__("FUN_0804a95c");
int iofuncAttrUnlock(iofunc_attr_t *attr) __asm__("FUN_0804ae64");
int iofuncOpenDefault(resmgr_context_t *ctp, io_open_t *msg, iofunc_attr_t *attr, void *extra) __asm__("FUN_0804a684");
int iofuncCloseDupDefault(resmgr_context_t *ctp, void *msg, void *ocb) __asm__("FUN_0804b628");
int iofuncReadVerify(resmgr_context_t *ctp, io_read_t *msg, void *ocb, int *nonblock) __asm__("FUN_0804ba34");
int iofuncWriteVerify(resmgr_context_t *ctp, io_read_t *msg, void *ocb, int *nonblock) __asm__("FUN_0804bf20");
int msgError(int rcvid, int error) __asm__("FUN_0804a7b8");
int msgReply(int rcvid, int status, const void *data, int size) __asm__("FUN_0804cf6c");
int msgWrite(int rcvid, const void *data, int size, int offset) __asm__("FUN_08049830");
int timerTimeout(int clock, int flags, const sigevent_t *event, const long long *timeout, long long *left)
    __asm__("FUN_0804d0bc");

CDSIMsgChannelThread::CDSIMsgChannelThread(const CDSIMsgChannelConfig &config) : m_pulseCode(-1), m_initialized(0)
{
    CHBTrace trace(&s_ctor);
    m_config = config;
    m_started = 0;
    m_dispatch = dispatchCreate();
    if (!m_dispatch) {
        trace.error(s_noDispatch);
        return;
    }
    trace.info(s_dispatchAllocated);
    int code = pulseAttach(m_dispatch, 2, 0, pulseHandler, &m_dataAttr);
    if (code == -1) {
        trace.error(s_noStreamPulse, *errnoPtr());
        return;
    }
    m_pulseCode = code;
    trace.info(s_streamPulse, code);
    m_config.m_queue->setPulseCode(code);
    if (pulseAttach(m_dispatch, 0, -32, pulseHandler, &m_dataAttr) == -1)
        trace.error(s_noUnblockPulse);
    else
        trace.info(s_unblockPulse);
    int coid = messageConnect(m_dispatch, 0x200);
    if (coid == -1) {
        trace.error(s_noConnection, *errnoPtr());
        return;
    }
    m_config.m_queue->setConnection(coid);
    trace.info(s_connection, coid);
    memset(&m_resmgrAttr, 0, sizeof(m_resmgrAttr));
    m_resmgrAttr.npartsMax = 1;
    m_resmgrAttr.msgMaxSize = 4096;
    memset(&m_mount, 0, sizeof(m_mount));
    memset(&m_funcs, 0, sizeof(m_funcs));
    m_mount.funcs = &m_funcs;
    m_funcs.nfuncs = 5;
    m_funcs.ocbCalloc = ocbCalloc;
    m_funcs.ocbFree = ocbFree;
    m_dataAttr.m_name = m_config.m_queue->deviceName();
    m_dataAttr.m_queue = m_config.m_queue;
    m_dataAttr.m_bufferSize = m_config.m_bufferSize;
    m_dataAttr.m_buffer = (char *)malloc(m_config.m_bufferSize);
    m_dataAttr.m_rcvid = -1;
    m_dataAttr.m_ocb = 0;
    m_dbgAttr.m_name = s_dbgDevice;
    m_dbgAttr.m_data = &m_dataAttr;
    iofuncAttrInit(&m_dataAttr.attr, 0x51b6, 0, 0);
    iofuncAttrInit(&m_dbgAttr.attr, 0x51b6, 0, 0);
    m_dataAttr.attr.mount = &m_mount;
    m_dbgAttr.attr.mount = &m_mount;
    m_data.m_connect.open = openData;
    m_data.m_io.closeDup = closeData;
    m_data.m_io.read = readData;
    m_data.m_io.write = writeData;
    m_data.m_id = resmgrAttach(m_dispatch, &m_resmgrAttr, m_dataAttr.m_name, 0, 0, &m_data.m_connect, &m_data.m_io,
                               &m_dataAttr);
    if (m_data.m_id == -1) {
        trace.error(s_noDevice, m_dataAttr.m_name, *errnoPtr());
        return;
    }
    trace.info(s_dataDevice, m_dataAttr.m_name, m_data.m_id);
    m_dbg.m_io.read = readDbg;
    m_dbg.m_io.write = writeDbg;
    m_dbg.m_id = resmgrAttach(m_dispatch, &m_resmgrAttr, m_dbgAttr.m_name, 0, 0, &m_dbg.m_connect, &m_dbg.m_io,
                              &m_dbgAttr);
    if (m_dbg.m_id == -1) {
        trace.error(s_noDevice, m_dbgAttr.m_name, *errnoPtr());
        return;
    }
    trace.info(s_dbgDeviceAttached, m_dbgAttr.m_name, m_dbg.m_id);
    m_context = dispatchContextAlloc(m_dispatch);
    if (m_context) {
        m_initialized = 1;
        trace.info(s_contextAllocated);
    } else {
        trace.error(s_noContext, *errnoPtr());
    }
}

CDSIMsgChannelThread::~CDSIMsgChannelThread()
{
    if (m_dispatch) {
        if (m_pulseCode != -1)
            pulseDetach(m_dispatch, m_pulseCode, 0);
        if (m_data.m_id != -1) {
            resmgrDetach(m_dispatch, m_data.m_id, 0);
            m_data.m_id = -1;
        }
        if (m_dbg.m_id != -1) {
            resmgrDetach(m_dispatch, m_dbg.m_id, 0);
            m_dbg.m_id = -1;
        }
        dispatchDestroy(m_dispatch);
        m_dispatch = 0;
    }
    if (m_dataAttr.m_buffer) {
        free(m_dataAttr.m_buffer);
        m_dataAttr.m_buffer = 0;
    }
}

int CDSIMsgChannelThread::execute()
{
    CHBTrace trace(&s_execute);
    if (!m_started) {
        g_dsiError.registerThread(s_threadName);
        m_started = 1;
    }
    if (!m_initialized) {
        trace.error(s_notInitialized);
        return 100;
    }
    sigevent_t event;
    event.notify = 5;
    long long timeout = (long long)m_config.m_timeout * 1000000;
    if (timerTimeout(2, 32, &event, &timeout, 0) == -1) {
        hbAssertFailed(293, s_file);
        return 1000;
    }
    message_context_t *context = dispatchBlock(m_context);
    if (!context) {
        int error = *errnoPtr();
        if (error == 260) {
            trace.warning(s_timedOut);
            return 0;
        }
        trace.error(s_blockError, error);
        return 1000;
    }
    m_context = context;
    dispatchHandler(context);
    return 0;
}

int CDSIMsgChannelThread::openData(resmgr_context_t *ctp, io_open_t *msg, CDSIDataAttr *attr, void *extra)
{
    CHBTrace trace(&s_openData);
    int status = -1;
    int reading = msg->ioflag & 1;
    int writing = msg->ioflag >> 1 & 1;
    iofuncAttrLock(&attr->attr);
    if (writing && attr->attr.wcount) {
        trace.info(s_openForWriting, attr->m_name);
        status = 16;
    }
    if (reading && attr->attr.rcount) {
        trace.info(s_openForReading, attr->m_name);
        status = 16;
    }
    if (status != 16) {
        if (writing)
            trace.info(s_openingForWriting, attr->m_name);
        if (reading)
            trace.info(s_openingForReading, attr->m_name);
        status = iofuncOpenDefault(ctp, msg, &attr->attr, extra);
    }
    iofuncAttrUnlock(&attr->attr);
    return status;
}

int CDSIMsgChannelThread::closeData(resmgr_context_t *ctp, void *msg, CDSIOcb *ocb)
{
    CHBTrace trace(&s_closeData);
    CDSIDataAttr *attr = ocb->attr;
    int reading = ocb->ioflag & 1;
    int writing = ocb->ioflag >> 1 & 1;
    if (reading && attr->attr.rcount)
        trace.info(s_closingForReading, attr->m_name);
    if (writing && attr->attr.wcount)
        trace.info(s_closingForWriting, attr->m_name);
    int status = iofuncCloseDupDefault(ctp, msg, ocb);
    if (attr->attr.count == 1) {
        if (attr->m_rcvid > 0) {
            trace.info(s_releasingClient, attr->m_rcvid);
            msgError(attr->m_rcvid, 4);
            attr->m_rcvid = -1;
        }
        if (attr->m_ocb)
            attr->m_ocb = 0;
        attr->m_queue->clear();
    }
    return status;
}

int CDSIMsgChannelThread::readData(resmgr_context_t *ctp, io_read_t *msg, CDSIOcb *ocb)
{
    CHBTrace trace(&s_readData);
    int status = -1;
    int nonblock = -1;
    status = iofuncReadVerify(ctp, msg, ocb, &nonblock);
    if (status) {
        trace.warning(s_readVerify, status);
        return status;
    }
    if (msg->xtype & 1) {
        trace.warning(s_noXtypes);
        return 89;
    }
    CHBMemoryStream *buffer;
    CDSIDataAttr *attr = ocb->attr;
    if (!ocb->m_buffer) {
        CDSIStream *stream = attr->m_queue->get();
        if (!stream) {
            attr->m_rcvid = ctp->rcvid;
            attr->m_ocb = ocb;
            return 0x80000000;
        }
        buffer = new CHBMemoryStream(4096);
        stream->prepare();
        stream->write(buffer);
        ocb->m_buffer = buffer;
        ocb->offset = 0;
        delete stream;
    } else {
        buffer = ocb->m_buffer;
    }
    int size = buffer->size();
    int left = size - (int)ocb->offset;
    int n = resmgrMsgWrite(ctp, buffer->data() + (int)ocb->offset, left, 0);
    if (n == -1) {
        trace.error(s_readWriteError, *errnoPtr(), ctp->rcvid);
        return *errnoPtr();
    }
    s_lastReadSize = msg->nbytes;
    ctp->status = n;
    ocb->offset += n;
    if (ocb->offset >= size) {
        s_readMessages++;
        ocb->m_buffer = 0;
        delete buffer;
        ocb->offset = 0;
    }
    if (n > 0)
        ocb->attr->attr.flags |= 2;
    return 0;
}

int CDSIMsgChannelThread::writeData(resmgr_context_t *ctp, io_read_t *msg, CDSIOcb *ocb)
{
    CHBTrace trace(&s_writeData);
    int status = iofuncWriteVerify(ctp, msg, ocb, 0);
    if (status)
        return status;
    if ((msg->xtype & 0xff) != 0)
        return 89;
    CDSIDataAttr *attr = ocb->attr;
    int nbytes = msg->nbytes;
    if (attr->m_bufferSize < nbytes) {
        int size = nbytes >= attr->m_bufferSize * 2 ? nbytes : attr->m_bufferSize * 2;
        char *buffer = (char *)realloc(attr->m_buffer, size);
        if (buffer) {
            attr->m_bufferSize = size;
            attr->m_buffer = buffer;
        } else {
            trace.error(s_reallocFailed, size);
            return 12;
        }
    }
    int n = resmgrMsgRead(ctp, attr->m_buffer, msg->nbytes, sizeof(io_read_t));
    if (n == -1) {
        trace.error(s_msgReadFailed, *errnoPtr());
        return *errnoPtr();
    }
    s_writeBufferSize = attr->m_bufferSize;
    ctp->status = n;
    s_writeMessages++;
    msgReply(ctp->rcvid, 0, 0, 0);
    trace.info(s_creatingStream, n);
    CDSIStream *stream = new CDSIStream(n);
    CHBMemoryStream buffer(4096);
    CHBIOStream *io = &buffer;
    io->write(attr->m_buffer, attr->m_bufferSize);
    buffer.rewind();
    stream->reset();
    bool done = false;
    while (!done && g_dsiError.get() == -1)
        done = stream->read(&buffer);
    if (!done)
        g_dsiError.set(4);
    if (g_dsiError.get() != -1) {
        delete stream;
        if (trace.isEnabled(64))
            trace.debug(s_exception, g_dsiError.get());
        g_dsiError.clear();
        return 0x80000000;
    }
    int rejected = 1;
    if (stream->isInvalid())
        trace.error(s_invalidStream, stream->toString(false).c_str());
    else
        rejected = attr->m_queue->put(stream);
    if (rejected == 1)
        delete stream;
    if (msg->nbytes > 0)
        ocb->attr->attr.flags |= 2;
    return 0x80000000;
}

int CDSIMsgChannelThread::readDbg(resmgr_context_t *ctp, io_read_t *msg, CDSIOcb *dataOcb)
{
    CHBTrace trace(&s_readDbg);
    CDSIDbgOcb *ocb = (CDSIDbgOcb *)dataOcb;
    int size = strlen(s_statistics) * 2;
    int status = iofuncReadVerify(ctp, msg, ocb, 0);
    if (status) {
        trace.warning(s_readDbgVerify, status);
        return status;
    }
    if (msg->xtype & 1)
        return 89;
    if (!ocb->m_text) {
        CDSIDataAttr *attr = ocb->attr->m_data;
        ocb->m_text = (char *)malloc(size);
        if (!ocb->m_text) {
            msgError(ctp->rcvid, 12);
            return 0x80000000;
        }
        memset(ocb->m_text, 0, size);
        snprintf(ocb->m_text, size, s_statistics, attr->attr.count, attr->attr.rcount, attr->attr.wcount, s_readMessages,
                 s_writeMessages, s_lastReadSize, s_writeBufferSize, attr->m_rcvid, attr->m_queue->size());
        ocb->offset = 0;
    }
    int length = strlen(ocb->m_text);
    if (length - ocb->offset <= 0) {
        free(ocb->m_text);
        ocb->m_text = 0;
        msgReply(ctp->rcvid, 0, 0, 0);
        return 0x80000000;
    }
    status = msgWrite(ctp->rcvid, ocb->m_text + (int)ocb->offset, length - (int)ocb->offset, ocb->offset);
    if (status < 0) {
        trace.error(s_msgWriteFailed, *errnoPtr());
        msgReply(ctp->rcvid, 0, 0, 0);
        return 0x80000000;
    }
    ocb->offset += status;
    msgReply(ctp->rcvid, status, 0, 0);
    return 0x80000000;
}

inline void CDSIMsgChannelThread::unblockClient(pulse_t *msg, CDSIDataAttr *attr)
{
    CHBTrace trace(&s_unblockClient);
    if (msg->value != -1) {
        trace.info(s_unblocking, msg->value);
        if (msg->value == attr->m_rcvid)
            attr->m_rcvid = -1;
        msgError(msg->value, 4);
    }
}

int CDSIMsgChannelThread::pulseHandler(message_context_t *ctp, int code, unsigned, void *handle)
{
    CHBTrace trace(&s_pulseHandler);
    int n = -1;
    CDSIDataAttr *attr = (CDSIDataAttr *)handle;
    if (ctp->rcvid != 0) {
        trace.info(s_noPulse);
        return 0;
    }
    if (code == -32) {
        unblockClient(ctp->msg, attr);
        return 0;
    }
    if (attr->m_rcvid == -1)
        return 0;
    CDSIStream *stream = attr->m_queue->get();
    if (!stream)
        return 0;
    int rcvid = attr->m_rcvid;
    CDSIOcb *ocb = attr->m_ocb;
    attr->m_rcvid = -1;
    CHBMemoryStream *buffer = new CHBMemoryStream(4096);
    stream->prepare();
    stream->write(buffer);
    ocb->m_buffer = buffer;
    ocb->offset = 0;
    delete stream;
    int size = buffer->size();
    n = msgWrite(rcvid, buffer->data(), size, 0);
    if (n == -1) {
        trace.error(s_pulseWriteError, *errnoPtr(), rcvid);
        msgError(rcvid, *errnoPtr());
        return 0;
    }
    msgReply(rcvid, n, 0, 0);
    if (n >= size) {
        ocb->m_buffer = 0;
        delete buffer;
        ocb->offset = 0;
        s_readMessages++;
    } else {
        ocb->offset += n;
    }
    if (n > 0)
        ocb->attr->attr.flags |= 2;
    return 0;
}
