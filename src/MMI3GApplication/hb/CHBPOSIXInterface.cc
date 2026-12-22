/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb -D__QNX__ -D__QNXNTO__ -D__SH__ -D__LITTLEENDIAN__ -D__unix__ -Iqnx/include -fno-omit-frame-pointer */
/* asmtree-syms: memset=0x0804b7cc _ZN17CHBPOSIXInterfaceC1EPKcjPK17CHBPOSIXFunctionsP14CHBPOSIXDevice=0x08c76c1c dispatch_create=0x0804c1c0 iofunc_func_init=0x0804c834 iofunc_attr_init=0x08049520 resmgr_attach=0x08049948 resmgr_detach=0x0804c0e0 dispatch_context_alloc=0x0804b318 dispatch_context_free=0x0804bc64 dispatch_destroy=0x0804aca4 dispatch_block=0x0804d2b4 dispatch_handler=0x08048d5c iofunc_time_update=0x08048fe0 */
#include "CHBPOSIXDevice.h"

extern "C" void *memset(void *p, int value, unsigned size);
void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
void *hbMalloc(unsigned size) __asm__("FUN_0807e348");
void freeOcb(CHBPOSIXOcb *ocb) __asm__("FUN_08c76b08");
CHBPOSIXOcb *allocateOcb(resmgr_context_t *ctp, CHBPOSIXAttr *attr) __asm__("FUN_08c76b1c");
extern const char sourceFile[] __asm__("s_09806228");

CHBPOSIXOcb *allocateOcb(resmgr_context_t *ctp, CHBPOSIXAttr *attr)
{
    CHBPOSIXOcb *result = 0;
    CHBPOSIXOcb *ocb = (CHBPOSIXOcb *)hbMalloc(sizeof(CHBPOSIXOcb));
    if (ocb) {
        memset(ocb, 0, sizeof(CHBPOSIXOcb));
        if (!attr)
            hbAssertFailed(59, sourceFile);
        else
            ocb->m_handle = attr->m_nextHandle;
        result = ocb;
    }
    return result;
}

void CHBPOSIXInterface::detach()
{
    if (m_id != -1)
        resmgr_detach(m_dispatch, m_id, 0);
    if (m_context)
        dispatch_context_free(m_context);
    if (m_dispatch)
        dispatch_destroy(m_dispatch);
    m_id = -1;
    m_context = 0;
    m_dispatch = 0;
}

CHBPOSIXInterface::CHBPOSIXInterface(const char *path, unsigned mode, const CHBPOSIXFunctions *functions, CHBPOSIXDevice *device)
{
    memset(&m_resmgrAttr, 0, sizeof m_resmgrAttr);
    memset(&m_connectFuncs, 0, sizeof m_connectFuncs);
    memset(&m_ioFuncs, 0, sizeof m_ioFuncs);
    memset(&m_ocbFuncs, 0, sizeof m_ocbFuncs);
    memset(&m_mount, 0, sizeof m_mount);
    m_dispatch = dispatch_create();
    m_context = 0;
    memset(&m_attr, 0, sizeof m_attr);
    m_id = -1;
    memset(&m_resmgrAttr, 0, sizeof m_resmgrAttr);
    memset(&m_attr, 0, sizeof m_attr);
    memset(&m_mount, 0, sizeof m_mount);
    memset(&m_ocbFuncs, 0, sizeof m_ocbFuncs);
    m_mount.funcs = &m_ocbFuncs;
    m_ocbFuncs.nfuncs = _IOFUNC_NFUNCS;
    m_ocbFuncs.ocb_calloc = allocateOcb;
    m_ocbFuncs.ocb_free = freeOcb;
    iofunc_func_init(_RESMGR_CONNECT_NFUNCS, &m_connectFuncs, _RESMGR_IO_NFUNCS, &m_ioFuncs);
    m_connectFuncs.open = functions->open;
    m_ioFuncs.read = functions->read;
    m_ioFuncs.write = functions->write;
    m_ioFuncs.devctl = functions->devctl;
    m_ioFuncs.unblock = functions->unblock;
    m_ioFuncs.close_ocb = functions->close;
    m_ioFuncs.notify = functions->notify;
    m_attr.m_device = device;
    iofunc_attr_init(&m_attr.m_attr, mode | S_IFNAM, 0, 0);
    memset(m_attr.m_notify, 0, sizeof m_attr.m_notify);
    IOFUNC_NOTIFY_INIT(m_attr.m_notify);
    m_attr.m_attr.mount = &m_mount;
    if (m_dispatch) {
        m_id = resmgr_attach(m_dispatch, &m_resmgrAttr, path, _FTYPE_ANY, _RESMGR_FLAG_SELF, &m_connectFuncs, &m_ioFuncs, &m_attr);
        if (m_id != -1) {
            m_context = dispatch_context_alloc(m_dispatch);
            if (m_context)
                return;
        }
    }
    detach();
}

int CHBPOSIXInterface::dispatch()
{
    int result = 0;
    if (m_context) {
        dispatch_context_t *context = dispatch_block(m_context);
        if (context) {
            int status = dispatch_handler(context);
            m_context = context;
            result = status == 0;
        }
    }
    return result;
}

void CHBPOSIXInterface::updateTime(int written, int read)
{
    if (!written) {
        if (!read)
            return;
    }
    if (written)
        m_attr.m_attr.flags |= IOFUNC_ATTR_ATIME;
    if (read)
        m_attr.m_attr.flags |= IOFUNC_ATTR_MTIME | IOFUNC_ATTR_CTIME;
    iofunc_time_update(&m_attr.m_attr);
}
