/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: socket=0x08045b88 close=0x08045e10 htonl=0x08045798 htons=0x08045c30 bind=0x08045120 connect=0x080459fc __get_errno_ptr=0x08045684 getpeername=0x08045a80 ntohs=0x080459a8 ntohl=0x080455b8 getsockname=0x08045258 listen=0x08045ce4 setsockopt=0x0804518c */
extern "C" {
int socket(int domain, int type, int protocol);
int close(int fd);
unsigned htonl(unsigned x);
unsigned short htons(unsigned short x);
unsigned ntohl(unsigned x);
unsigned short ntohs(unsigned short x);
int bind(int fd, const void *sa, int len);
int connect(int fd, const void *sa, int len);
int getpeername(int fd, void *sa, int *len);
int getsockname(int fd, void *sa, int *len);
int listen(int fd, int backlog);
int setsockopt(int fd, int level, int name, const void *v, int len);
int *__get_errno_ptr(void);
}

struct SockAddrIn {
    unsigned char len;
    unsigned char family;
    unsigned short port;
    unsigned addr;
    char zero[8];
};

struct NvSocket {
    void *vptr;
    int refs;
    int fd;
    SockAddrIn sa;
};

struct Linger {
    int onoff;
    int linger;
};

int nv_socket_set_linger(NvSocket *s, unsigned short on, unsigned short t) __asm__("FUN_0816e1a0");
int nv_socket_set_linger(NvSocket *s, unsigned short on, unsigned short t)
{
    int fd = s->fd;
    Linger l;
    l.linger = t;
    l.onoff = on;
    return setsockopt(fd, 0xffff, 0x80, &l, 8) ? 0x8000000a : 0;
}
