/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct AC75Ceer {
    unsigned int a;
    unsigned int b;
    unsigned int c;
};

struct AC75Slot {
    int id;
    int code;
    char pad08[0x4c - 0x08];
};

struct AC75Result {
    struct AC75Ceer ceer;
    char pad0c[0x3c - 0x0c];
};

struct AC75Job {
    char pad0[0x20];
};

struct AC75 {
    char pad0[0x18];
    struct GPhoneSrv *srv;
    char pad1c[0x28 - 0x1c];
    struct AC75Slot slot[2];
    struct AC75Result result[2];
    char pad138[0x66c - 0x138];
    struct AC75Job job[2];
    char pad6ac[0x1b80 - 0x6ac];
    struct AC75Ceer cur;
};

void *memset(void *d, int c, unsigned int n) __asm__("FUN_08048230");
unsigned int GPhoneSrv_GetMode(struct GPhoneSrv *d) __asm__("FUN_0815b300");
int GPhoneParse_UInt(char **p, int *status, unsigned int *out, char c) __asm__("FUN_08163a84");
void AC75_SendParam(struct AC75 *d, unsigned int type) __asm__("FUN_081681f0");
int GPhoneSrv_SetParam5(struct GPhoneSrv *s, unsigned int v) __asm__("FUN_0815b08c");
int GPhoneSrv_SelectLine(struct GPhoneSrv *d, unsigned int sel) __asm__("FUN_0815bae8");
int GPhoneJob_GetState(void *j) __asm__("FUN_081673f6");

void AC75_UrcCeer(struct AC75 *d, char **p, int *status, int idx) __asm__("FUN_0816bab8");

void AC75_UrcCeer(struct AC75 *d, char **p, int *status, int idx)
{
    struct AC75Slot *slot = &d->slot[idx];
    struct AC75Ceer *res = &d->result[idx].ceer;
    struct AC75Ceer v;
    unsigned int mode;
    unsigned int r;
    unsigned int reason;

    memset(&v, 0, sizeof v);
    mode = GPhoneSrv_GetMode(d->srv);
    GPhoneParse_UInt(p, status, &v.a, ',');
    GPhoneParse_UInt(p, status, &v.b, ',');
    GPhoneParse_UInt(p, status, &v.c, 0);
    if (*status == 1) {
        if (v.a != d->cur.a || v.b != d->cur.b || v.c != d->cur.c) {
            d->cur = v;
            AC75_SendParam(d, 4);
        }
        r = 0;
        switch (v.a) {
        case 8:
            switch (v.b) {
            case 8: case 55: case 87:
                r = 8;
                break;
            case 16: case 31:
                r = 1;
                break;
            case 22:
                r = 11;
                break;
            case 27:
                r = 6;
                break;
            case 28:
                r = 12;
                break;
            case 6: case 29: case 38: case 41: case 43: case 44: case 47: case 57: case 58: case 63: case 65:
            case 81: case 95: case 96: case 97: case 98: case 99: case 100: case 101: case 102: case 111: case 127:
                r = 7;
                break;
            case 50: case 69: case 70: case 79: case 88:
                r = 13;
                break;
            case 34: case 42:
                r = 3;
                break;
            case 21:
                r = 10;
                break;
            case 3:
                r = 2;
                break;
            case 1:
                r = 5;
                break;
            case 17:
                r = 4;
                break;
            case 18: case 19:
                r = 9;
                break;
            }
            break;
        case 9:
            switch (v.b) {
            case 2:
                r = 13;
                break;
            case 4:
                r = 3;
                break;
            }
            break;
        }
        reason = r;
        GPhoneSrv_SetParam5(d->srv, r);
        __asm__ volatile ("" : : "r" (r));
        if (reason == 4 && (mode >> 12) & 1)
            GPhoneSrv_SelectLine(d->srv, 1);
        if (GPhoneJob_GetState(&d->job[idx]) == 3 && slot->code == 28)
            *res = v;
    }
}
