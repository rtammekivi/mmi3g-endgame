/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -nopad */
struct RcssSwDl {
    void *rc;
    int mode;
    unsigned int state;
    void *mutex;
    void *shutdownSema;
    void *processSema;
    char queue[0xf0 - 0x18];
    int inited;
    int padf4;
    void *owner;
    int (*process)(struct RcssSwDl *s, char *data, int len);
    int retries;
    char pad104[0x184 - 0x104];
    char name[12];
    void (*onReceive)(void);
    int (*send)(void *owner, const char *data, int len);
    char xmodem[0x1b0 - 0x198];
};

int StarRec_PAL_SemaSignal(void *sema) __asm__("FUN_08047e24");
void *StarRec_PAL_memset(void *d, int c, unsigned int n) __asm__("FUN_08047174");
char *StarRec_PAL_strncpy(char *d, const char *s, unsigned int n) __asm__("FUN_08048c40");
int MsgQ_Put(void *q, const void *msg) __asm__("FUN_08159514");
int bths_process(struct RcssSwDl *s, char *data, int len) __asm__("FUN_08101844");
void bths_onReceive(void) __asm__("FUN_08101ae0");
int xmodem_init(void *x, struct RcssSwDl *s) __asm__("FUN_08101b98");
int bths_putc(struct RcssSwDl *s, char c) __asm__("FUN_08101018");
int bths_dld_init(struct RcssSwDl *s, void *owner, int (*send)(void *, const char *, int)) __asm__("FUN_08101050");
int bths_dld_deinit(struct RcssSwDl *s) __asm__("FUN_081010d4");
void bths_setName(struct RcssSwDl *s, const char *name) __asm__("FUN_081010ec");
int bths_send(struct RcssSwDl *s, const char *data, int len) __asm__("FUN_08101124");

int bths_putc(struct RcssSwDl *s, char c)
{
    if (MsgQ_Put(s->queue, &c) != 0)
        return 0;
    StarRec_PAL_SemaSignal(s->processSema);
    return 1;
}

int bths_dld_init(struct RcssSwDl *s, void *owner, int (*send)(void *, const char *, int))
{
    if (s->inited != 0)
        return 4;
    StarRec_PAL_memset(&s->inited, 0, 0xa8);
    s->process = bths_process;
    s->owner = owner;
    s->send = send;
    s->retries = 10;
    s->onReceive = bths_onReceive;
    xmodem_init(s->xmodem, s);
    s->inited = 1;
    return 0;
}

int bths_dld_deinit(struct RcssSwDl *s)
{
    s->inited = 0;
    return 0;
}

void bths_setName(struct RcssSwDl *s, const char *name)
{
    StarRec_PAL_memset(s->name, 0, 10);
    StarRec_PAL_strncpy(s->name, name, 9);
}

int bths_send(struct RcssSwDl *s, const char *data, int len)
{
    if (s->send(s->owner, data, len) != 0)
        return 6;
    return 0;
}
