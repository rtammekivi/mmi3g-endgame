/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct GPhoneModel {
    int f0;
    int type;
};

struct Hfp15PbEntry {
    int index;
    char number[0xd4 - 4];
    unsigned int type;
    char padd8[0xdc - 0xd8];
};

struct Hfp15PbSub {
    char pad0[0xc];
    struct Hfp15PbEntry *arg;
    unsigned int max;
};

struct Hfp15PbReq {
    int id;
    int code;
    struct Hfp15PbSub sub;
};

struct Hfp15 {
    void *phone;
    struct GPhoneSrv *srv;
    char pad8[0x898 - 0x8];
    char pb[0x8ac - 0x898];
    char job[0x9b0 - 0x8ac];
    unsigned int pbCount;
    char pad9b4[0x9bc - 0x9b4];
    struct Hfp15PbReq *req;
    unsigned short pbIdx;
};

struct GPhoneModel *GPhoneSrv_GetModel(struct GPhoneSrv *d) __asm__("FUN_0815b360");
int FUN_081a39f8(void *pb, char **line, int *status, int (*cb)(), int a, int b) __asm__("FUN_081a39f8");
int GPhoneJob_GetState(void *j) __asm__("FUN_081673f6");
unsigned int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");

void Hfp15_UrcCpbr(struct Hfp15 *h, char **line, int *status) __asm__("FUN_0818cd60");

void Hfp15_UrcCpbr(struct Hfp15 *h, char **line, int *status)
{
    unsigned int len = 0;
    struct Hfp15PbEntry *e;
    struct GPhoneModel *m = GPhoneSrv_GetModel(h->srv);

    FUN_081a39f8(h->pb, line, status, 0, 0, 0);
    if (m->f0 == 4 && m->type == 12 && h->pbCount > 2499)
        h->pbCount = 2500;
    if (GPhoneJob_GetState(h->job) == 3 && h->req->code == 41) {
        struct Hfp15PbSub *sub = &h->req->sub;
        if (h->pbIdx != 0 && h->pbIdx <= sub->max) {
            e = &sub->arg[h->pbIdx - 1];
            len = StarRec_PAL_strlen(e->number);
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
