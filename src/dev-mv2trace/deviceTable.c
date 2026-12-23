/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-strict-aliasing -fno-rerun-cse-after-loop */

int printf(const char *fmt, ...);
int sprintf(char *s, const char *fmt, ...);
void *malloc(unsigned int size);
void free(void *p);
void *memcpy(void *d, const void *s, unsigned int n);
unsigned int strlen(const char *s);
int strncmp(const char *a, const char *b, unsigned int n);
char *strerror(int e);
int *__get_errno_ptr(void) __attribute__((const));
void iofunc_attr_init(void *attr, int mode, void *dattr, void *info);
int resmgr_attach(void *dpp, void *attr, const char *path, int type, int flags, const void *connect, const void *io,
                  void *handle);
int resmgr_detach(void *dpp, int id, int flags);

typedef struct Attr {
    void *mount;
    char m4[60];
    struct {
        char m0[24];
        int device;
        int id;
    } prj;
} Attr;

extern unsigned char verbose __asm__("d_0805004c");
extern char progname[] __asm__("d_08051a60");
extern unsigned int deviceCount __asm__("d_08051b3c");
extern char **devices __asm__("d_08051b38");
extern Attr **attrs __asm__("d_08051a5c");
extern int resmgrId __asm__("d_08051a7c");
extern void *dispatch __asm__("d_08051b14");
extern char resmgrAttr[] __asm__("d_08051b18");
extern char connectFuncs[] __asm__("d_08051af0");
extern char ioFuncs[] __asm__("d_08051a80");
extern char mountFuncs[] __asm__("d_08050018");

int addDevice(const char *name) __asm__("FUN_08042fa4");

int addDevice(const char *name)
{
    unsigned int i;
    char **names;
    Attr **tmp;
    if (name == 0)
        return 1;
    for (i = 0; i < deviceCount; i++) {
        if (devices[i] != 0 && strncmp(devices[i], name, strlen(name)) == 0) {
            if (verbose)
                printf("%s: Error creating Device %s, Device exists already\n", progname, name);
            return 1;
        }
    }
    deviceCount++;
    names = malloc(deviceCount * 4);
    if (names == 0) {
        if (verbose)
            printf("%s: Error malloc() First New Device [] %s\n", progname, name);
        return 1;
    }
    for (i = 0; i < deviceCount - 1; i++) {
        names[i] = malloc(strlen(devices[i]) + 1);
        if (names[i] == 0) {
            if (verbose)
                printf("%s: Error malloc() First New Device [][] %s\n", progname, name);
            return 1;
        }
    }
    if ((names[deviceCount - 1] = malloc(strlen(name) + 1)) == 0) {
        if (verbose)
            printf("%s: Error malloc() First New Device [][] %s\n", progname, name);
        return 1;
    }
    for (i = 0; i < deviceCount - 1; i++)
        sprintf(names[i], devices[i]);
    sprintf(names[deviceCount - 1], name);
    free(devices);
    devices = names;
    tmp = malloc(deviceCount * 4);
    if (tmp == 0) {
        if (verbose)
            printf("%s: Error malloc() Init TmpAttrs [] \n", progname);
        return 1;
    }
    for (i = 0; i < deviceCount; i++) {
        tmp[i] = malloc(sizeof(Attr));
        if (tmp[i] == 0) {
            if (verbose)
                printf("%s: Error malloc() Init TmpAttrs [][] \n", progname);
            return 1;
        }
    }
    for (i = 0; i < deviceCount - 1; i++)
        memcpy(tmp[i], attrs[i], sizeof(Attr));
    free(attrs);
    attrs = tmp;
    if (verbose > 2)
        printf("%s: attaching extra pathname '%s' (#%d)\n", progname, name, deviceCount - 1);
    iofunc_attr_init(attrs[deviceCount - 1], 0x21b6, 0, 0);
    attrs[deviceCount - 1]->mount = mountFuncs;
    attrs[deviceCount - 1]->prj.device = deviceCount - 1;
    resmgrId = resmgr_attach(dispatch, resmgrAttr, name, 0, 0, connectFuncs, ioFuncs, attrs[deviceCount - 1]);
    if (resmgrId == -1) {
        if (verbose)
            printf("%s: Can't attach pathname '%s'\n", progname, name);
        return 1;
    }
    if (verbose > 2)
        printf("%s: '%s' attached with id %d\n", progname, name, resmgrId);
    attrs[deviceCount - 1]->prj.id = resmgrId;
    return 0;
}

int removeDevice(const char *name) __asm__("FUN_0804329c");

int removeDevice(const char *name)
{
    unsigned int i;
    if (name == 0)
        return 1;
    for (i = 1; i < deviceCount && devices[i] != 0; i++) {
        if (strncmp(devices[i], name, strlen(name)) == 0) {
            if (verbose > 3)
                printf("%s: Device '%s' found for remove (#%d)\n", progname, name, i);
            break;
        }
    }
    if (i >= deviceCount) {
        if (verbose > 1)
            printf("%s: Error, Device '%s' doesn't exist for remove\n", progname, name);
        return 1;
    }
    memcpy(devices[i], "r", 2);
    if (verbose > 2)
        printf("%s: detaching extra pathname '%s' (id=%d)\n", progname, name, i);
    if (resmgr_detach(dispatch, attrs[i]->prj.id, 0) == -1) {
        if (verbose > 1)
            printf("%s: Can't detach pathname '%s': %s (%d)\n", progname, name, strerror(*__get_errno_ptr()),
                   *__get_errno_ptr());
        return 1;
    }
    return 0;
}
