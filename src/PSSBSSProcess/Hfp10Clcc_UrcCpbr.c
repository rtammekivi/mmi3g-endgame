/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct Hfp10ClccPbEntry {
    int index;
    char number[0xd4 - 4];
    unsigned int type;
    char padd8[0xdc - 0xd8];
};

struct Hfp10ClccPbSub {
    char pad0[0xc];
    struct Hfp10ClccPbEntry *arg;
    unsigned int max;
};

struct Hfp10ClccPbReq {
    int id;
    int code;
    struct Hfp10ClccPbSub sub;
};

struct Hfp10Clcc {
    char pad0[0x98];
    int charset;
    char pad9c[0xa28 - 0x9c];
    char pb[0xa3c - 0xa28];
    char job[0xb4c - 0xa3c];
    struct Hfp10ClccPbReq *req;
    unsigned short pbIdx;
};

int FUN_081a39f8(void *pb, char **line, int *status, int (*cb)(), int a, int b) __asm__("FUN_081a39f8");
int FUN_08046bc4() __asm__("FUN_08046bc4");
int FUN_08046e9c() __asm__("FUN_08046e9c");
int GPhoneJob_GetState(void *j) __asm__("FUN_081673f6");
unsigned int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");

void Hfp10Clcc_UrcCpbr(struct Hfp10Clcc *h, char **line, int *status) __asm__("FUN_08198304");

void Hfp10Clcc_UrcCpbr(struct Hfp10Clcc *h, char **line, int *status)
{
    unsigned int len = 0;
    struct Hfp10ClccPbEntry *e;
    char *p = *line;

    if (h->charset == 4)
        FUN_081a39f8(h->pb, line, status, FUN_08046bc4, 0, 0);
    else if (h->charset == 11)
        FUN_081a39f8(h->pb, line, status, 0, 0, 0);
    else {
        FUN_081a39f8(h->pb, &p, status, FUN_08046e9c, 0, 0);
        if (GPhoneJob_GetState(h->job) == 3 && h->req->code == 41) {
            e = &h->req->sub.arg[h->pbIdx - 1];
            if (e->number[0] == 0 && *status == 1) {
                h->pbIdx--;
                FUN_081a39f8(h->pb, line, status, 0, 0, 0);
            }
        }
    }
    if (GPhoneJob_GetState(h->job) == 3 && h->req->code == 41) {
        struct Hfp10ClccPbSub *sub = &h->req->sub;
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
                    if (e->type != 0)
                        e->number[len - 2] = 0;
                }
            }
        }
    }
}
