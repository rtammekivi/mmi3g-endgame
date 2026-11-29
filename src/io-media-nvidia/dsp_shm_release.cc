/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: malloc=0x08045300 free=0x08045e64 memcpy=0x0804524c close=0x08045e10 munmap=0x08045108 sem_wait=0x08045360 name_attach=0x08045ab0 name_detach=0x080450f0 name_open=0x0804542c name_close=0x080458f4 MsgReceive=0x08045b28 MsgReply=0x08045d98 MsgSend=0x08045054 ConnectAttach=0x08045858 ConnectDetach=0x08045594 */
extern "C" {
void *malloc(unsigned int n);
void free(void *p);
void *memcpy(void *d, const void *s, unsigned int n);
int close(int fd);
int munmap(void *p, unsigned int n);
int sem_wait(void *s);
struct name_attach_t {
    int dpp;
    int chid;
    int mntid;
};
name_attach_t *name_attach(void *dpp, const char *path, unsigned flags);
int name_detach(name_attach_t *a, unsigned flags);
int name_open(const char *name, int flags);
int name_close(int coid);
int MsgReceive(int chid, void *msg, int bytes, void *info);
int MsgReply(int rcvid, int status, const void *msg, int bytes);
int MsgSend(int coid, const void *smsg, int sbytes, void *rmsg, int rbytes);
int ConnectAttach(unsigned nd, int pid, int chid, unsigned index, int flags);
int ConnectDetach(int coid);
}

struct IpcMsg {
    int hdr[4];
    int cmd;
    char data[0x400];
};

struct IpcServer {
    int run;
    int chid;
    name_attach_t *attach;
    int x12;
};

struct ShmEntry {
    int fd;
    char *map;
    int ref;
    int x12;
    int x16;
    int x20;
    int *conn;
};

extern int shm_pid __asm__("d_08382148");
extern ShmEntry **shm_tab[] __asm__("d_0838214c");

int ipc_send(int *c, int cmd, void *msg, int len, void *reply, int rlen) __asm__("FUN_08147b00");
int ipc_close(int *c) __asm__("FUN_08147c00");

int shm_release(int a, int b) __asm__("FUN_08147580");
int shm_release(int a, int b)
{
    int err = 0;
    ShmEntry **tab = shm_tab[a];
    __asm__("" : "+r"(tab));
    if (tab) {
        ShmEntry *e = tab[b];
        if (e) {
            if (e->ref) {
                e->ref--;
                if (e->ref)
                    return 0;
            }
            if (e) {
                if (e->map && munmap(e->map, 0x1000))
                    err = 0x80000000;
                if (e) {
                    if (e->fd && close(e->fd))
                        err = 0x80000000;
                    if (e->conn && ipc_close(e->conn))
                        err = 0x80000000;
                    free(e);
                    __asm__("" : "+r"(b));
                    tab[b] = 0;
                }
            }
        }
        __asm__("" : "+r"(b));
        if (tab) {
            unsigned j;
            for (j = 0; j < 15; j++)
                if (tab[b])
                    break;
            if (j == 15) {
                free(tab);
                shm_tab[a] = 0;
            }
        }
    }
    return err;
}
