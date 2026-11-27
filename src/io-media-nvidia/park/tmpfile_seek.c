/* asmtree-cflags: -gcc=2.95 -O2 */
/* asmtree-syms: __get_errno_ptr=0x08045684 lseek=0x08045414 write=0x08045534 strcmp=0x08045a50 */
struct tmp_obj {
    int fd;
    int hdr_fd;
    int pos;
    int pad[4];
    int wait;
    int notify;
    int user;
    char flags;
};

struct tmp_chan {
    char pad[0x408];
    int a;
    int b;
    int c;
    int d;
    int e;
    char pad2[0x448 - 0x41c];
    int f;
};

struct tmp_opt {
    const char *name;
    const char *desc;
    int off;
    void *type;
    int flags;
};

extern struct tmp_opt tmp_opts[] __asm__("d_082a37a8");

int *__get_errno_ptr(void);
int lseek(int fd, int off, int whence);
int write(int fd, const void *buf, int n);
int strcmp(const char *a, const char *b);
void FUN_0808d5a0(int fd);
int FUN_0808d760(struct tmp_obj *o, char *buf, int n, unsigned min);

long long FUN_0808d9a0(struct tmp_obj *o, long long off, int whence)
{
    long long r;

    if (whence == 2 && !(o->flags & 5)) {
        *__get_errno_ptr() = 16;
        return -1;
    }
    r = lseek(o->fd, off, whence);
    if (r >= 0)
        o->pos = r;
    return r;
}
