/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhone;

struct GPhoneSrvLine {
    unsigned int used;
    int id;
    char text[0xa1];
    char padA9[0xac - 0xa9];
    unsigned int type;
    char name[0xa1];
    char pad151[0x154 - 0x151];
    int f154;
    int f158;
    int f15c;
    int emergency;
    long f164;
    unsigned int changed;
};

struct GPhoneSrvLineMsg {
    int idx;
    struct GPhoneSrvLine line;
    int more;
};

enum GPhoneBlobType { GPHONE_BLOB_LINE = 6 };
struct GPhoneBlob {
    enum GPhoneBlobType type;
    void *data;
    int len;
};

struct GPhoneSrvCounts {
    unsigned int c0 : 3;
    unsigned int c1 : 1;
    unsigned int c5 : 3;
    unsigned int c4 : 1;
    unsigned int c6 : 3;
    unsigned int c7 : 1;
    unsigned int c2 : 1;
    unsigned int c3 : 1;
    unsigned int c8 : 3;
    unsigned int c9 : 3;
    unsigned int full : 1;
    unsigned int : 11;
};

struct GPhoneSrv {
    struct GPhone *phone;
    int f4;
    unsigned b0 : 1;
    unsigned ready : 1;
    unsigned b2 : 1;
    unsigned b3 : 1;
    unsigned active : 1;
    unsigned audio : 1;
    char padc[0x2c90 - 0xc];
    struct GPhoneSrvLine prev[7];
    struct GPhoneSrvLine lines[7];
    long f4078;
    char pad407c[4];
    int curLine;
    unsigned int lineUsed[7];
    struct GPhoneSrvCounts counts;
    char pad40a4[0x40fc - 0x40a4];
    int f40fc;
};

void *memset(void *d, int c, unsigned int n) __asm__("FUN_08048230");
void *StarRec_PAL_memset(void *d, int c, unsigned int n) __asm__("FUN_08047174");
void *StarRec_PAL_memcpy(void *d, const void *s, unsigned int n) __asm__("FUN_08048e38");
int StarRec_PAL_strncmp(const char *a, const char *b, unsigned int n) __asm__("FUN_08046da0");
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
void GPhoneSrv_NotifyParam(struct GPhoneSrv *s, int type) __asm__("FUN_0815ad10");
int GPhone_SendBlob(struct GPhone *g, struct GPhoneBlob *b) __asm__("FUN_08158db0");

extern const char s_112[] __asm__("d_08350d12+2");
extern const char s_911[] __asm__("d_08350d12+6");

int GPhoneSrv_SyncLines(struct GPhoneSrv *d) __asm__("FUN_0815bbd8");

int GPhoneSrv_SyncLines(struct GPhoneSrv *d)
{
    struct GPhoneBlob b;
    struct GPhoneSrvLineMsg msg;
    unsigned int cnt[10];
    int n;
    unsigned int i;
    int ret;
    unsigned int active;

    memset(&msg, 0, sizeof(msg));
    n = 0;
    active = d->audio;
    memset(cnt, 0, sizeof(cnt));
    ret = 0;
    if (d == 0)
        return -9999;
    for (i = 0; i < 7; i++) {
        struct GPhoneSrvLine *p = &d->prev[i];

        d->lines[i].changed = 0;
        if (d->lines[i].used != p->used) {
            d->lines[i].changed = 1;
            if (d->lines[i].used == 0) {
                StarRec_PAL_memset(d->lines[i].name, 0, 0xa1);
                StarRec_PAL_memset(d->lines[i].text, 0, 0xa1);
                d->lines[i].type = 0;
                d->lines[i].f154 = 0;
                d->lines[i].f158 = 0;
                d->lines[i].f15c = 0;
                d->lines[i].emergency = 0;
                d->lines[i].id = 0;
                if (d->f4078 != 0) {
                    d->lines[i].f164 = d->f4078;
                    d->f4078 = 0;
                }
                if (p->used != 0)
                    d->f40fc = 1;
            } else
                d->lines[i].f164 = 0;
        }
        if (d->lines[i].used > 1)
            active = 1;
        if (StarRec_PAL_strncmp(d->lines[i].text, d->prev[i].text, 0xa0) != 0) {
            d->lines[i].changed |= 2;
            if (StarRec_PAL_strcmp(d->lines[i].text, s_112) == 0 || StarRec_PAL_strcmp(d->lines[i].text, s_911) == 0)
                d->lines[i].emergency = 1;
            else
                d->lines[i].emergency = 0;
        }
        if (d->lines[i].type == 0 && d->lines[i].text[0] != 0) {
            if (d->lines[i].text[0] == '+')
                d->lines[i].type = 0x91;
            else if ((unsigned char)(d->lines[i].text[0] - '0') <= 9)
                d->lines[i].type = 0x81;
            else
                d->lines[i].type = 0x80;
        }
        if (d->lines[i].type != d->prev[i].type)
            d->lines[i].changed |= 4;
        if (StarRec_PAL_strncmp(d->lines[i].name, d->prev[i].name, 0xa0) != 0)
            d->lines[i].changed |= 8;
        if (d->lines[i].f154 != d->prev[i].f154)
            d->lines[i].changed |= 16;
        if (d->lines[i].f158 != d->prev[i].f158)
            d->lines[i].changed |= 32;
        if (d->lines[i].f15c != d->prev[i].f15c)
            d->lines[i].changed |= 64;
        if (d->lines[i].id != d->prev[i].id)
            d->lines[i].changed |= 128;
        cnt[d->lines[i].used]++;
    }
    for (i = 0; i < 7; i++)
        if (d->lines[i].changed != 0)
            n++;
    StarRec_PAL_memcpy(d->prev, d->lines, sizeof(d->lines));
    if (d->active != active) {
        d->active = active;
        GPhoneSrv_NotifyParam(d, 1);
    }
    for (i = 0; n != 0 && i < 7; i++) {
        if (d->prev[i].changed != 0) {
            msg.idx = i;
            msg.more = --n != 0;
            StarRec_PAL_memcpy(&msg.line, &d->prev[i], sizeof(msg.line));
            b.type = GPHONE_BLOB_LINE;
            b.data = &msg;
            b.len = sizeof(msg);
            ret = GPhone_SendBlob(d->phone, &b);
        }
    }
    n = 0;
    if (d->counts.c0 != cnt[0]) {
        d->counts.c0 = cnt[0];
        n++;
        d->counts.full = d->counts.c0 < 7;
    }
    if (d->counts.c1 != cnt[1]) {
        d->counts.c1 = cnt[1];
        n++;
    }
    if (d->counts.c5 != cnt[5]) {
        d->counts.c5 = cnt[5];
        n++;
    }
    if (d->counts.c4 != cnt[4]) {
        d->counts.c4 = cnt[4];
        n++;
    }
    if (d->counts.c6 != cnt[6]) {
        d->counts.c6 = cnt[6];
        n++;
    }
    if (d->counts.c7 != cnt[7]) {
        d->counts.c7 = cnt[7];
        n++;
    }
    if (d->counts.c2 != cnt[2]) {
        d->counts.c2 = cnt[2];
        n++;
    }
    if (d->counts.c3 != cnt[3]) {
        d->counts.c3 = cnt[3];
        n++;
    }
    if (d->counts.c8 != cnt[8]) {
        d->counts.c8 = cnt[8];
        n++;
    }
    if (d->counts.c9 != cnt[9]) {
        d->counts.c9 = cnt[9];
        n++;
    }
    if (n != 0) {
        for (i = 0; i < 10; i++)
            ;
        GPhoneSrv_NotifyParam(d, 2);
    }
    for (i = 0; i < 7; i++) {
        if (d->prev[i].changed != 0) {
            if (d->curLine != i + 1) {
                d->curLine = i + 1;
                GPhoneSrv_NotifyParam(d, 24);
            }
            if (d->prev[i].changed & 1) {
                d->lineUsed[i] = d->prev[i].used;
                GPhoneSrv_NotifyParam(d, 25);
            }
        }
    }
    return ret;
}
