/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */

void StarRec_PAL_MemFree(void *p) __asm__("FUN_08047b30");
int StarRec_PAL_MutexDeInit(void **m) __asm__("FUN_08046924");
int StarRec_PAL_SemaDeInit(void **s) __asm__("FUN_080480a8");

struct a2dp_qbuf {
    int f00;
    int f04;
    int f08;
    void *data;
    unsigned short len;
    unsigned short max;
};

struct a2dp_src {
    void *f00;            /* 0x000 */
    int f04;
    int f08;
    void *f0c;            /* 0x00c */
    int f10;
    int f14;
    int n1;               /* 0x018 */
    int f1c;
    int n2;               /* 0x020 */
    char pad24[0x40 - 0x24];
    int f40;              /* 0x040 */
    int f44;              /* 0x044 */
    int f48;              /* 0x048 */
    int f4c;              /* 0x04c */
    int f50;              /* 0x050 */
    int f54;              /* 0x054 */
    char pad58[0xc0c - 0x58];
    unsigned char fc0c;   /* 0xc0c */
    char padc0d[7];
    int fc14;             /* 0xc14 */
    struct a2dp_qbuf *q1; /* 0xc18 */
    int fc1c;
    int fc20;
    void *sem1a;          /* 0xc24 */
    void *sem1b;          /* 0xc28 */
    void *mtx1;           /* 0xc2c */
    int fc30;
    int fc34;
    void *sem2a;          /* 0xc38 */
    void *sem2b;          /* 0xc3c */
    void *mtx2a;          /* 0xc40 */
    int fc44;             /* 0xc44 */
    int fc48;             /* 0xc48 */
    struct a2dp_qbuf *q2; /* 0xc4c */
    int fc50;
    int fc54;
    void *sem2c;          /* 0xc58 */
    void *sem2d;          /* 0xc5c */
    void *mtx2b;          /* 0xc60 */
    int fc64;
    int fc68;
    void *sem2e;          /* 0xc6c */
    void *sem2f;          /* 0xc70 */
    void *mtx3a;          /* 0xc74 */
    unsigned short fc78;  /* 0xc78 */
    unsigned short fc7a;
    int fc7c;             /* 0xc7c */
    int fc80;             /* 0xc80 */
    struct a2dp_qbuf *q3; /* 0xc84 */
    int fc88;
    int fc8c;
    void *sem3a;          /* 0xc90 */
    void *sem3b;          /* 0xc94 */
    void *mtx3b;          /* 0xc98 */
    int fc9c;
    int fca0;
    void *sem3c;          /* 0xca4 */
    void *sem3d;          /* 0xca8 */
    void *mtx3c;          /* 0xcac */
    int fcb0;             /* 0xcb0 */
    int fcb4;             /* 0xcb4 */
    char padcb8[0xd08 - 0xcb8];
    struct a2dp_qbuf b1;  /* 0xd08 */
    struct a2dp_qbuf b2;  /* 0xd1c */
    struct a2dp_qbuf b3;  /* 0xd30 */
    struct a2dp_qbuf b4;  /* 0xd44 */
    int fd58;             /* 0xd58 */
    unsigned short fd5c;  /* 0xd5c */
    unsigned short fd5e;  /* 0xd5e */
    unsigned short fd60;  /* 0xd60 */
    unsigned short pad_d62;
};

extern int a2dp_srcCount __asm__("d_083b7075+11");
extern struct a2dp_src *a2dp_srcs __asm__("d_083b7075+15");

static void a2dp_srcReset(struct a2dp_src *s)
{
    unsigned short i;

    if (s == 0)
        return;

    for (i = 0; i < s->n1; i++) {
        if (s->q1[i].data != 0) {
            StarRec_PAL_MemFree(s->q1[i].data);
            s->q1[i].data = 0;
        }
        s->q1[i].len = 0;
    }
    for (i = 0; i < s->n2; i++) {
        if (s->q2[i].data != 0) {
            StarRec_PAL_MemFree(s->q2[i].data);
            s->q2[i].data = 0;
        }
        s->q2[i].len = 0;
    }
    for (i = 0; i < s->n2; i++) {
        if (s->q3[i].data != 0) {
            StarRec_PAL_MemFree(s->q3[i].data);
            s->q3[i].data = 0;
        }
        s->q3[i].len = 0;
    }

    if (s->mtx1 == 0) StarRec_PAL_MutexDeInit(&s->mtx1);
    if (s->mtx2a == 0) StarRec_PAL_MutexDeInit(&s->mtx2a);
    if (s->mtx2b == 0) StarRec_PAL_MutexDeInit(&s->mtx2b);
    if (s->mtx3a == 0) StarRec_PAL_MutexDeInit(&s->mtx3a);
    if (s->mtx3b == 0) StarRec_PAL_MutexDeInit(&s->mtx3b);
    if (s->mtx3c == 0) StarRec_PAL_MutexDeInit(&s->mtx3c);

    if (s->sem1a == 0) StarRec_PAL_SemaDeInit(&s->sem1a);
    if (s->sem1b == 0) StarRec_PAL_SemaDeInit(&s->sem1b);
    if (s->sem2a == 0) StarRec_PAL_SemaDeInit(&s->sem2a);
    if (s->sem2b == 0) StarRec_PAL_SemaDeInit(&s->sem2b);
    if (s->sem2c == 0) StarRec_PAL_SemaDeInit(&s->sem2c);
    if (s->sem2d == 0) StarRec_PAL_SemaDeInit(&s->sem2d);
    if (s->sem2e == 0) StarRec_PAL_SemaDeInit(&s->sem2e);
    if (s->sem2f == 0) StarRec_PAL_SemaDeInit(&s->sem2f);
    if (s->sem3a == 0) StarRec_PAL_SemaDeInit(&s->sem3a);
    if (s->sem3b == 0) StarRec_PAL_SemaDeInit(&s->sem3b);
    if (s->sem3c == 0) StarRec_PAL_SemaDeInit(&s->sem3c);
    if (s->sem3d == 0) StarRec_PAL_SemaDeInit(&s->sem3d);

    s->mtx2b = 0;
    s->mtx3a = 0;
    s->mtx1 = 0;
    s->mtx2a = 0;
    s->mtx3b = 0;
    s->mtx3c = 0;
    s->sem1a = 0;
    s->sem1b = 0;
    s->sem2a = 0;
    s->sem2b = 0;
    s->sem2c = 0;
    s->sem2d = 0;
    s->sem2e = 0;
    s->sem2f = 0;
    s->sem3a = 0;
    s->sem3b = 0;
    s->sem3c = 0;
    s->sem3d = 0;
    s->f4c = 0;
    s->f50 = 0;
    s->f54 = 0;
    s->f44 = 0;
    s->f48 = 0;
    s->fc0c = 0;
    s->fc78 = 0;
    s->fd5e = 0;
    s->fd5c = 0;
    s->fc48 = 0;
    s->fc44 = 0;
    s->fc80 = 0;
    s->fc7c = 0;
    s->fcb4 = 0;
    s->fcb0 = 0;
    s->fd60 = 0;
    s->fc14 = 0;
    s->f40 = 0;
    s->fd58 = 0;
}

int a2dp_srcStop(void) __asm__("FUN_08203d18");

int a2dp_srcStop(void)
{
    int i;
    struct a2dp_src *s;

    if (a2dp_srcs != 0) {
        s = a2dp_srcs;
        for (i = 0; i < a2dp_srcCount; i++) {
            a2dp_srcReset(s);
            if (s->b1.data != 0) {
                StarRec_PAL_MemFree(s->b1.data);
                s->b1.data = 0;
                s->b1.max = 0;
            }
            if (s->b2.data != 0) {
                StarRec_PAL_MemFree(s->b2.data);
                s->b2.data = 0;
                s->b2.max = 0;
            }
            if (s->b3.data != 0) {
                StarRec_PAL_MemFree(s->b3.data);
                s->b3.data = 0;
                s->b3.max = 0;
            }
            if (s->b4.data != 0) {
                StarRec_PAL_MemFree(s->b4.data);
                s->b4.data = 0;
                s->b4.max = 0;
            }
            if (s->q3 != 0) {
                StarRec_PAL_MemFree(s->q3);
                s->q3 = 0;
            }
            if (s->q2 != 0) {
                StarRec_PAL_MemFree(s->q2);
                s->q2 = 0;
            }
            if (s->q1 != 0) {
                StarRec_PAL_MemFree(s->q1);
                s->q1 = 0;
            }
            if (s->f0c != 0) {
                StarRec_PAL_MemFree(s->f0c);
                s->f0c = 0;
            }
            if (s->f00 != 0) {
                StarRec_PAL_MemFree(s->f00);
                s->f00 = 0;
            }
            s++;
        }
        if (a2dp_srcs != 0) {
            StarRec_PAL_MemFree(a2dp_srcs);
            a2dp_srcs = 0;
        }
    }
    return 0;
}
