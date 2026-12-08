/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct PscJob {
    void *list;
    const char *cmd;
    int a;
    int b;
};

struct Psc {
    char pad0[0x1cc];
    char tasks[0x1034 - 0x1cc];
    int mux;
};

struct PscMuxHdr {
    unsigned char sync;
    unsigned char len;
    unsigned char type;
};

void *StarRec_PAL_memcpy(void *d, const void *s, unsigned int n) __asm__("FUN_08048e38");
int GPhoneTask_GetCurrent(void *l, struct PscJob **out) __asm__("FUN_08163820");
int GPhoneTask_Remove(void *l, struct PscJob *job, unsigned int delay) __asm__("FUN_08163518");
int Psc_FrameSend(struct Psc *d, unsigned char *f) __asm__("FUN_08186868");
int Psc_FrameSetType(unsigned char *f, unsigned short v) __asm__("FUN_08186764");
int Psc_FrameSetWord5(unsigned char *f, unsigned short v) __asm__("FUN_081867ac");
int Psc_FrameWrite(struct Psc *d, unsigned char *f) __asm__("FUN_081868d8");
unsigned char Psc_NextSeq(struct Psc *d) __asm__("FUN_08186782");

int Psc_SendMsg(struct Psc *d, unsigned char *f, unsigned short type, unsigned char len, const void *data) __asm__("FUN_08186a24");

int Psc_SendMsg(struct Psc *d, unsigned char *f, unsigned short type, unsigned char len, const void *data)
{
    struct PscJob *job;
    int ret = 0;
    int send = 0;
    unsigned char *p = 0;
    struct PscMuxHdr *h;
    unsigned char *q;

    if (d->mux != 0) {
        p = f;
        h = (struct PscMuxHdr *)f;
        h->sync = 0xaa;
        h->len = len + 2;
        h->type = type;
        if (len)
            StarRec_PAL_memcpy(f + 7, data, len);
        switch (h->type) {
        case 0:
            send = 1;
            break;
        case 2:
            send = 1;
            break;
        case 4:
            send = 1;
            break;
        case 8:
            send = 1;
            break;
        case 0xfe:
            send = 1;
            break;
        default:
            GPhoneTask_GetCurrent(d->tasks, &job);
            if (job) {
                GPhoneTask_Remove(d->tasks, job, 0);
                job->list = 0;
                job->b = 0;
            }
            break;
        }
    } else {
        f[0] = 0xaa;
        f[1] = 1;
        Psc_FrameSetType(f, type);
        q = f + 4;
        *q = Psc_NextSeq(d);
        Psc_FrameSetWord5(f, len);
        if (len)
            StarRec_PAL_memcpy(f + 7, data, len);
        switch (type) {
        case 1:
            send = 1;
            break;
        case 0x110:
            send = 1;
            break;
        case 0x113:
            send = 1;
            break;
        case 0x116:
            send = 1;
            break;
        case 0x120:
            send = 1;
            break;
        case 0x123:
            send = 1;
            break;
        case 0x126:
            send = 1;
            break;
        case 0x132:
            send = 1;
            break;
        case 0x142:
            send = 1;
            break;
        case 0x144:
            send = 1;
            break;
        case 0x148:
            send = 1;
            break;
        case 0x14c:
            send = 1;
            break;
        case 0x150:
            send = 1;
            break;
        case 0x15a:
            send = 1;
            break;
        case 0x170:
            send = 1;
            break;
        case 0x172:
            send = 1;
            break;
        case 0x174:
            send = 1;
            break;
        case 0x176:
            send = 1;
            break;
        case 0x178:
            send = 1;
            break;
        case 0x17a:
            send = 1;
            break;
        case 0x17c:
            send = 1;
            break;
        case 0x17e:
            send = 1;
            break;
        case 0x200:
            send = 1;
            break;
        case 0x202:
            send = 1;
            break;
        case 0x204:
            send = 1;
            break;
        case 0x20a:
            send = 1;
            break;
        case 0x20c:
            send = 1;
            break;
        case 0x20e:
            send = 1;
            break;
        case 0x210:
            send = 1;
            break;
        case 0x212:
            send = 1;
            break;
        case 0x216:
            send = 1;
            break;
        case 0x218:
            send = 1;
            break;
        case 0x21a:
            send = 1;
            break;
        case 0x400:
            send = 1;
            break;
        case 0x401:
            send = 1;
            break;
        case 0x402:
            send = 1;
            break;
        case 0x403:
            send = 1;
            break;
        }
    }
    if (send) {
        if (d->mux)
            ret = Psc_FrameSend(d, p);
        else
            ret = Psc_FrameWrite(d, f);
    }
    return ret;
}
