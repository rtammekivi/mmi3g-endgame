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

struct a2dp_sink {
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
    char pad58[0x850 - 0x58];
    unsigned char f850;   /* 0x850 */
    char pad851[7];
    int f858;             /* 0x858 */
    struct a2dp_qbuf *q1; /* 0x85c */
    int f860;
    int f864;
    void *sem1a;          /* 0x868 */
    void *sem1b;          /* 0x86c */
    void *mtx1;           /* 0x870 */
    int f874;
    int f878;
    void *sem2a;          /* 0x87c */
    void *sem2b;          /* 0x880 */
    void *mtx2a;          /* 0x884 */
    unsigned short f888;  /* 0x888 */
    unsigned short f88a;
    int f88c;             /* 0x88c */
    int f890;             /* 0x890 */
    struct a2dp_qbuf *q2; /* 0x894 */
    int f898;
    int f89c;
    void *sem2c;          /* 0x8a0 */
    void *sem2d;          /* 0x8a4 */
    void *mtx2b;          /* 0x8a8 */
    int f8ac;
    int f8b0;
    void *sem2e;          /* 0x8b4 */
    void *sem2f;          /* 0x8b8 */
    void *mtx3a;          /* 0x8bc */
    int f8c0;             /* 0x8c0 */
    int f8c4;             /* 0x8c4 */
    struct a2dp_qbuf *q3; /* 0x8c8 */
    int f8cc;
    int f8d0;
    void *sem3a;          /* 0x8d4 */
    void *sem3b;          /* 0x8d8 */
    void *mtx3b;          /* 0x8dc */
    int f8e0;
    int f8e4;
    void *sem3c;          /* 0x8e8 */
    void *sem3d;          /* 0x8ec */
    void *mtx3c;          /* 0x8f0 */
    int f8f4;             /* 0x8f4 */
    int f8f8;             /* 0x8f8 */
    char pad8fc[0x94c - 0x8fc];
    struct a2dp_qbuf b1;  /* 0x94c */
    struct a2dp_qbuf b2;  /* 0x960 */
    struct a2dp_qbuf b3;  /* 0x974 */
    struct a2dp_qbuf b4;  /* 0x988 */
    int f99c;             /* 0x99c */
    unsigned short f9a0;  /* 0x9a0 */
    unsigned short f9a2;  /* 0x9a2 */
};

extern int a2dp_sinkCount __asm__("d_083b7075+3");
extern struct a2dp_sink *a2dp_sinks __asm__("d_083b7075+7");

static void a2dp_sinkReset(struct a2dp_sink *s)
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
    s->f850 = 0;
    s->f888 = 0;
    s->f9a2 = 0;
    s->f9a0 = 0;
    s->f890 = 0;
    s->f88c = 0;
    s->f8c4 = 0;
    s->f8c0 = 0;
    s->f8f8 = 0;
    s->f8f4 = 0;
    s->f858 = 0;
    s->f40 = 0;
    s->f99c = 0;
}

int a2dp_sinkStop(void) __asm__("FUN_08203938");

int a2dp_sinkStop(void)
{
    int i;
    struct a2dp_sink *s;

    if (a2dp_sinks != 0) {
        s = a2dp_sinks;
        for (i = 0; i < a2dp_sinkCount; i++) {
            a2dp_sinkReset(s);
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
        if (a2dp_sinks != 0) {
            StarRec_PAL_MemFree(a2dp_sinks);
            a2dp_sinks = 0;
        }
    }
    return 0;
}
