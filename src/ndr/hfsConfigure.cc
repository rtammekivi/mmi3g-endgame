/* cflags: -O2 -fno-gcse -frename-registers -fno-regmove -fno-align-jumps -fno-align-functions -fno-strict-aliasing -fno-zero-initialized-in-bss -fno-exceptions -fno-rtti -fno-builtin -fno-rerun-cse-after-loop */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/dispatch.h>
#include <sys/iofunc.h>
#include <sys/resmgr.h>
#include <sys/slog.h>

struct NodeInfo {
    int flags;
    int a;
    int b;
};

class CHfsTree {
public:
    int insert(int id, const char *path, const NodeInfo &info, int type) __asm__("FUN_080849d4");
    void dump() __asm__("FUN_08084a04");
};

void traceLevel(int module, int level) __asm__("FUN_0806eed0");
void traceOut(int module, int kind, const char *fmt, ...) __asm__("FUN_0806ee38");
void registerCommand(const char *name, void (*fn)(), const char *desc) __asm__("FUN_0806d4a4");
void hfsDump() __asm__("FUN_0808451c");
int hfsOpenNameText() __asm__("FUN_08084b8c");
int hfsOpenNameRaw() __asm__("FUN_08084ba8");
int hfsOpenIdText() __asm__("FUN_08084d94");
int hfsOpenIdRaw() __asm__("FUN_08084db0");
int hfsReadName() __asm__("FUN_08085020");
int hfsReadId() __asm__("FUN_0808522c");
int hfsWrite() __asm__("FUN_080854d0");
int hfsWriteDebug() __asm__("FUN_080856ec");
int hfsNotify() __asm__("FUN_08085784");
int hfsUnblock() __asm__("FUN_080858b4");
int hfsCloseOcb() __asm__("FUN_08085944");
extern int hfsDumpEnabled __asm__("d_080a3d0c");
extern CHfsTree hfsTree __asm__("d_080a3d10");
extern resmgr_attr_t hfsAttr __asm__("d_080a3f70");
extern resmgr_connect_funcs_t hfsNameConnect __asm__("d_080a3f4c");
extern resmgr_io_funcs_t hfsNameIo __asm__("d_080a3ee0");
extern resmgr_connect_funcs_t hfsIdConnect __asm__("d_080a3ebc");
extern resmgr_io_funcs_t hfsIdIo __asm__("d_080a3e50");
extern resmgr_connect_funcs_t hfsDebugNameConnect __asm__("d_080a3e2c");
extern resmgr_io_funcs_t hfsDebugNameIo __asm__("d_080a3dc0");
extern resmgr_connect_funcs_t hfsDebugIdConnect __asm__("d_080a3d9c");
extern resmgr_io_funcs_t hfsDebugIdIo __asm__("d_080a3d30");

typedef int (*OpenFn)(resmgr_context_t *, io_open_t *, RESMGR_HANDLE_T *, void *);
typedef int (*ReadFn)(resmgr_context_t *, io_read_t *, RESMGR_OCB_T *);
typedef int (*WriteFn)(resmgr_context_t *, io_write_t *, RESMGR_OCB_T *);
typedef int (*CloseFn)(resmgr_context_t *, void *, RESMGR_OCB_T *);
typedef int (*NotifyFn)(resmgr_context_t *, io_notify_t *, RESMGR_OCB_T *);
typedef int (*UnblockFn)(resmgr_context_t *, io_pulse_t *, RESMGR_OCB_T *);

void parseConfig(dispatch_t *dpp, const char *file) __asm__("FUN_08083dd8");

static inline int isPath(const char *q)
{
    while (((unsigned char)(*q - 'a') < 26 || (unsigned char)(*q - 'A') < 26) != 0) {
        while (((unsigned char)(*q - 'a') < 26 || (unsigned char)(*q - 'A') < 26) != 0 || (unsigned char)(*q - '0') < 10 || *q == '_' || *q == '$')
            q++;
        q += *q == '/';
    }
    return *q == 0;
}

static inline int addId(const char *name, int id, int flags, int a, int type)
{
    if (*name == 0)
        return 0;
    if (!isPath(name))
        return 0;
    if (id <= 1)
        return 0;

    NodeInfo info;
    info.b = a ^ 1;
    info.flags = flags;
    info.a = 0;
    int ok = hfsTree.insert(id, name, info, type);
    if (ok == 0)
        slogf(20001, 3, "hfs configure : Can not add ID %8.8ld %s\n", id, name);
    else
        traceOut(75, 2, "Add ID 0x%8.8lx %s\n", id, name);
    return ok;
}

void parseConfig(dispatch_t *dpp, const char *file)
{
    char line[1000];
    char *p;
    traceLevel(75, 1);
    if (file != 0) {
        FILE *fp = fopen(file, "r");
        if (fp == 0) {
            slogf(20001, 1, "hfs configure : Couldn't open %s for read\n", file);
        } else {
            while (!feof(fp) && fgets(line, 1000, fp) != 0) {
                int type = 9;
                int flags = 0;
                int a = 0;
                p = line;
                while ((*p != 0 && *p != '\n') != 0 && *p != '\r') {
                    if (*p == '\t')
                        *p = ' ';
                    p++;
                }
                if ((*p == '\n' || *p == '\r') != 0)
                    *p = 0;
                p = line;
                while (*p == ' ')
                    p++;
                if ((*p == '#' || *p == 0) != 0)
                    continue;
                int base = 10;
                if (*p == '0') {
                    p++;
                    switch (*p) {
                    case 'X':
                    case 'x':
                        base = 16;
                        p++;
                        break;
                    case 'O':
                    case 'o':
                        p++;
                        base = 8;
                        break;
                    }
                }
                long id = strtol(p, &p, base);
                while (*p == ' ')
                    p++;
                char *name = p;
                while ((*p != 0 && *p != ' ') != 0 && *p != '#')
                    p++;
                if (*p != 0) {
                    *p++ = 0;
                    while (*p == ' ')
                        p++;
                    for (;;) {
                        switch (*p) {
                        case 'B':
                            p++;
                            type = 2;
                            break;
                        case 'C':
                            p++;
                            type = 0;
                            if (*p == 'U') {
                                p++;
                                type = 1;
                            }
                            break;
                        case 'F':
                            p++;
                            type = 7;
                            break;
                        case 'L':
                            p++;
                            type = 5;
                            if (*p == 'U') {
                                p++;
                                type = 6;
                            }
                            break;
                        case 'S':
                            p++;
                            type = 3;
                            if (*p == 'U') {
                                p++;
                                type = 4;
                            }
                            break;
                        case 'A':
                            p++;
                            type = 8;
                            break;
                        case 'x':
                            p++;
                            type = 9;
                            goto typed;
                        }
                        break;
                    }
                typed:
                    while (*p == ' ')
                        p++;
                    unsigned char done = 0;
                    while (!done) {
                        done = 1;
                        switch (*p) {
                        case '+':
                            p++;
                            a = 1;
                            done = 0;
                            break;
                        case 'W':
                            p++;
                            flags = 1;
                            done = 0;
                            break;
                        }
                    }
                    while (*p == ' ')
                        p++;
                    if ((*p != 0 && *p != '#') != 0) {
                        slogf(20001, 3, "hfs configure : Can not add ID %8.8ld %s : unexpected extra data %s\n", id, name, p);
                        continue;
                    }
                }
                if (addId(name, id, flags, a, type) == 0)
                    traceOut(75, 1, "Add Failed ID %8.8ld %s\n", id, name);
            }
            fclose(fp);
            if (hfsDumpEnabled != 0)
                hfsTree.dump();
        }
    }
    memset(&hfsAttr, 0, sizeof(hfsAttr));
    hfsAttr.msg_max_size = 0x4000;
    iofunc_func_init(_RESMGR_CONNECT_NFUNCS, &hfsNameConnect, _RESMGR_IO_NFUNCS, &hfsNameIo);
    hfsNameConnect.open = (OpenFn)hfsOpenNameRaw;
    hfsNameIo.read = (ReadFn)hfsReadName;
    hfsNameIo.write = (WriteFn)hfsWrite;
    hfsNameIo.notify = (NotifyFn)hfsNotify;
    hfsNameIo.close_ocb = (CloseFn)hfsCloseOcb;
    hfsNameIo.unblock = (UnblockFn)hfsUnblock;
    resmgr_attach(dpp, &hfsAttr, "/dev/ndr/name", _FTYPE_ANY, _RESMGR_FLAG_DIR, &hfsNameConnect, &hfsNameIo, (RESMGR_HANDLE_T *)&hfsTree);
    iofunc_func_init(_RESMGR_CONNECT_NFUNCS, &hfsIdConnect, _RESMGR_IO_NFUNCS, &hfsIdIo);
    hfsIdConnect.open = (OpenFn)hfsOpenIdRaw;
    hfsIdIo.read = (ReadFn)hfsReadId;
    hfsIdIo.write = (WriteFn)hfsWrite;
    hfsIdIo.notify = (NotifyFn)hfsNotify;
    hfsIdIo.close_ocb = (CloseFn)hfsCloseOcb;
    hfsIdIo.unblock = (UnblockFn)hfsUnblock;
    resmgr_attach(dpp, &hfsAttr, "/dev/ndr/id", _FTYPE_ANY, _RESMGR_FLAG_DIR, &hfsIdConnect, &hfsIdIo, (RESMGR_HANDLE_T *)&hfsTree);
    iofunc_func_init(_RESMGR_CONNECT_NFUNCS, &hfsDebugNameConnect, _RESMGR_IO_NFUNCS, &hfsDebugNameIo);
    hfsDebugNameConnect.open = (OpenFn)hfsOpenNameText;
    hfsDebugNameIo.read = (ReadFn)hfsReadName;
    hfsDebugNameIo.write = (WriteFn)hfsWriteDebug;
    hfsDebugNameIo.notify = (NotifyFn)hfsNotify;
    hfsDebugNameIo.close_ocb = (CloseFn)hfsCloseOcb;
    hfsDebugNameIo.unblock = (UnblockFn)hfsUnblock;
    resmgr_attach(dpp, &hfsAttr, "/dev/ndr/debug/name", _FTYPE_ANY, _RESMGR_FLAG_DIR, &hfsDebugNameConnect, &hfsDebugNameIo, (RESMGR_HANDLE_T *)&hfsTree);
    iofunc_func_init(_RESMGR_CONNECT_NFUNCS, &hfsDebugIdConnect, _RESMGR_IO_NFUNCS, &hfsDebugIdIo);
    hfsDebugIdConnect.open = (OpenFn)hfsOpenIdText;
    hfsDebugIdIo.read = (ReadFn)hfsReadId;
    hfsDebugIdIo.write = (WriteFn)hfsWriteDebug;
    hfsDebugIdIo.notify = (NotifyFn)hfsNotify;
    hfsDebugIdIo.close_ocb = (CloseFn)hfsCloseOcb;
    hfsDebugIdIo.unblock = (UnblockFn)hfsUnblock;
    resmgr_attach(dpp, &hfsAttr, "/dev/ndr/debug/id", _FTYPE_ANY, _RESMGR_FLAG_DIR, &hfsDebugIdConnect, &hfsDebugIdIo, (RESMGR_HANDLE_T *)&hfsTree);
    registerCommand("hfs-dump", hfsDump, "Dump the HFS name tree");
}
