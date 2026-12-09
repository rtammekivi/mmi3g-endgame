/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct SmsPdu {
    int f0;
    unsigned int f4;
    char pad08[0x34 - 0x08];
    char pdu[0x128 - 0x34];
};

enum GPhoneCode {
    GPHONE_CODE_0
};

struct GPhoneReq {
    int id;
    enum GPhoneCode code;
    int arg;
    int result;
    struct SmsPdu *buf;
    unsigned int max;
    char pad18[0x4c - 0x18];
};

struct AC75Text {
    char *buf;
    unsigned int len;
    char pad08[0x3c - 0x08];
};

struct AC75Count {
    unsigned short n;
    char pad02[0x3c - 0x02];
};

struct AC75 {
    unsigned int open : 1;
    unsigned int wait : 1;
    unsigned int vr : 1;
    unsigned int : 29;
    char f04[0x18 - 0x04];
    void *srv;
    char f1c[0x28 - 0x1c];
    struct GPhoneReq req[2];
    char data[2][0x3c];
    char f138[0x268 - 0x138];
    int ssCode;
    char f26c[0x5dc - 0x26c];
    char slot[2][0x20];
    char f61c[0x66c - 0x61c];
    char job[2][0x20];
    char f6ac[0xbe4 - 0x6ac];
    struct GPhoneReq req5;
    char job5[0xd98 - 0xc30];
    char ind[0x1370 - 0xd98];
    char sms[0x1678 - 0x1370];
};

struct AC75DbgMsg {
    int type;
    char text[0x2dc];
    void *f2e0;
};

typedef void (*AC75LineFn)(struct AC75 *d, char **p, int *status, int ch);

extern const char ac75_urcMap[] __asm__("d_083b288c");
extern const char ac75_urc2Map[] __asm__("d_083b2a64");

void *memset(void *d, int c, unsigned int n) __asm__("FUN_08048230");
char *StarRec_PAL_strncpy(char *d, const char *s, unsigned int n) __asm__("FUN_08048c40");
unsigned int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");
int GPhoneParse_Table(char **p, const char *tab, AC75LineFn *out) __asm__("FUN_081680a8");
int GPhoneParse_Skip(char **p, int *status) __asm__("FUN_08163984");
int GPhoneJob_GetState(void *j) __asm__("FUN_081673f6");
void GPhoneSms_IncCount(void *s) __asm__("FUN_081a7480");
void GPhoneSms_ParseCmtPdu(void *s, char **line, int *status) __asm__("FUN_081a7320");
int GPhoneSrv_SendData(void *d, int type, void *data, int len) __asm__("FUN_0815b2d0");
int SmsPdu_InitString(void *pdu, const char *str, int mt) __asm__("FUN_08159bcc");
int GPhoneInd_AtStart(void *ind) __asm__("FUN_08167850");

int AC75_HandleLine(struct AC75 *d, char *line, int ch) __asm__("FUN_0816e034");

static __inline__ void AC75_Response(struct AC75 *d, int ch, char **cp, int *cs)
{
    struct AC75DbgMsg msg;
    char buf[0x81];
    void *ptr;
    struct GPhoneReq *req = &d->req[ch];
    void *data = d->data[ch];
    struct AC75Count *n;
    struct SmsPdu *pdu;
    unsigned int len;

    memset(&msg, 0, sizeof msg);
    memset(buf, 0, 0x81);
    if (GPhoneJob_GetState(d->job5) == 3 && d->req5.code == 53)
        GPhoneSms_IncCount(d->sms);
    else if (GPhoneJob_GetState(d->job[ch]) != 3)
        GPhoneSms_ParseCmtPdu(d->sms, cp, cs);
    else
        switch (req->code) {
        case 45:
            StarRec_PAL_strncpy(buf, *cp, 0x81);
            GPhoneSrv_SendData(d->srv, 10, (ptr = buf, &ptr), 0x81);
        case 46:
        case 48:
        case 49:
        case 51:
            StarRec_PAL_strncpy(((struct AC75Text *)data)->buf, *cp, ((struct AC75Text *)data)->len);
            len = StarRec_PAL_strlen(*cp);
            ((struct AC75Text *)data)->len = len < ((struct AC75Text *)data)->len ? 0 : len + 1;
            break;
        case 54:
        case 56:
            pdu = req->buf;
            SmsPdu_InitString(pdu->pdu, *cp, pdu->f4 > 1);
            break;
        case 55:
        case 57:
            n = data;
            if (n->n < req->max) {
                pdu = &req->buf[n->n++];
                SmsPdu_InitString(pdu->pdu, *cp, pdu->f4 > 1);
            }
            break;
        case 10:
            if (d->ssCode == 2) {
                StarRec_PAL_strncpy(buf, *cp, 0x81);
                ptr = buf;
                GPhoneSrv_SendData(d->srv, 10, &ptr, 0x81);
            } else {
                msg.type = 0;
                StarRec_PAL_strncpy(msg.text, *cp, 0x2d9);
                msg.f2e0 = (void *)15;
                ptr = &msg;
                GPhoneSrv_SendData(d->srv, 9, &ptr, sizeof msg);
            }
            d->vr = 0;
            break;
        default:
            *cs = 2;
            break;
        }
}

int AC75_HandleLine(struct AC75 *d, char *line, int ch)
{
    char *p;
    AC75LineFn fn;
    int status;

    status = 1;
    p = line;
    if (ch == 1)
        GPhoneParse_Table(&p, ac75_urc2Map, &fn);
    else
        GPhoneParse_Table(&p, ac75_urcMap, &fn);
    if (fn != 0) {
        GPhoneParse_Skip(&p, &status);
        fn(d, &p, &status, ch);
    } else {
        int *ps;
        if (GPhoneJob_GetState(d->slot[ch]) == 3)
            return 0;
        if (GPhoneJob_GetState(d->job[ch]) == 3 && d->req[ch].code == 26)
            return 0;
        AC75_Response(d, ch, &p, ps = &status);
    }
    if (status != 1)
        GPhoneInd_AtStart(d->ind);
    return status == 1 ? 0 : -1;
}
