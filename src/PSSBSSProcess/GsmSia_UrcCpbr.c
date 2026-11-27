/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GsmSiaPbEntry {
    int index;
    char number[0xd4 - 4];
    unsigned int type;
    char padd8[0xdc - 0xd8];
};

struct GsmSiaPbSub {
    char pad0[0xc];
    struct GsmSiaPbEntry *arg;
    unsigned int max;
};

struct GsmSiaPbReq {
    int id;
    int code;
    struct GsmSiaPbSub sub;
};

struct GsmSia {
    char pad0[0x94];
    unsigned char flags[0xa68 - 0x94];
    char pb[0xa7c - 0xa68];
    char job[0xb8c - 0xa7c];
    struct GsmSiaPbReq *req;
    unsigned short pbIdx;
};

int GPhoneFlags_TestBit(const unsigned char *f, unsigned int n) __asm__("FUN_08167534");
int FUN_081a39f8(void *pb, char **line, int *status, int (*cb)(), int a, int b) __asm__("FUN_081a39f8");
int FUN_08046bc4() __asm__("FUN_08046bc4");
int FUN_08046e9c() __asm__("FUN_08046e9c");
int GPhoneJob_GetState(void *j) __asm__("FUN_081673f6");
unsigned int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");

void GsmSia_UrcCpbr(struct GsmSia *h, char **line, int *status) __asm__("FUN_0817f13c");

void GsmSia_UrcCpbr(struct GsmSia *h, char **line, int *status)
{
    unsigned int len = 0;
    struct GsmSiaPbEntry *e;

    if (GPhoneFlags_TestBit(h->flags, 25) != 0)
        FUN_081a39f8(h->pb, line, status, FUN_08046bc4, 0, 0);
    else if (GPhoneFlags_TestBit(h->flags, 26) != 0)
        FUN_081a39f8(h->pb, line, status, 0, 0, 0);
    else
        FUN_081a39f8(h->pb, line, status, FUN_08046e9c, 0, 0);
    if (GPhoneJob_GetState(h->job) == 3 && h->req->code == 41) {
        struct GsmSiaPbSub *sub = &h->req->sub;
        if (h->pbIdx != 0 && h->pbIdx <= sub->max) {
            e = &sub->arg[h->pbIdx - 1];
            len = StarRec_PAL_strlen(e->number);
            if (len > 2) {
                if (e->number[len - 2] == '@' && e->number[len - 1] == '@') {
                    e->number[len - 2] = 0;
                    len -= 2;
                }
                if (len > 2 && e->number[len - 2] == '/') {
                    switch ((unsigned char)e->number[len - 1]) {
                    case 'M':
                        e->type = 0xe5;
                        break;
                    case 'F':
                        e->type = 0xa0;
                        break;
                    case 'H':
                        e->type = 0x81;
                        break;
                    case 'O':
                        e->type = 0xe3;
                        break;
                    case 'W':
                        e->type = 0x82;
                        break;
                    default:
                        e->type = 0;
                        break;
                    }
                    e->number[len - 2] = 0;
                }
            }
        }
    }
}
