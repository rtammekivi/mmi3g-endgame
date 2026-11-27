/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct AppleIphonePbEntry {
    int index;
    char number[0xd4 - 4];
    unsigned int type;
    char padd8[0xdc - 0xd8];
};

struct AppleIphonePbSub {
    char pad0[0xc];
    struct AppleIphonePbEntry *arg;
    unsigned int max;
};

struct AppleIphonePbReq {
    int id;
    int code;
    struct AppleIphonePbSub sub;
};

struct AppleIphone {
    char pad0[0x98];
    int charset;
    char pad9c[0xa24 - 0x9c];
    char pb[0xa38 - 0xa24];
    char job[0xb48 - 0xa38];
    struct AppleIphonePbReq *req;
    unsigned short pbIdx;
};

int FUN_081a39f8(void *pb, char **line, int *status, int (*cb)(), int a, int b) __asm__("FUN_081a39f8");
int FUN_08046bc4() __asm__("FUN_08046bc4");
int CSet_UTF8hex_To_UTF8() __asm__("CSet_UTF8hex_To_UTF8");
int FUN_08046e9c() __asm__("FUN_08046e9c");
int GPhoneJob_GetState(void *j) __asm__("FUN_081673f6");
unsigned int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");

void AppleIphone_UrcCpbr(struct AppleIphone *h, char **line, int *status) __asm__("FUN_0819ddbc");

void AppleIphone_UrcCpbr(struct AppleIphone *h, char **line, int *status)
{
    unsigned int len = 0;
    struct AppleIphonePbEntry *e;

    if (h->charset == 4)
        FUN_081a39f8(h->pb, line, status, FUN_08046bc4, 0, 0);
    else if (h->charset == 11)
        FUN_081a39f8(h->pb, line, status, CSet_UTF8hex_To_UTF8, 0, 0);
    else
        FUN_081a39f8(h->pb, line, status, FUN_08046e9c, 0, 0);
    if (GPhoneJob_GetState(h->job) == 3 && h->req->code == 41) {
        struct AppleIphonePbSub *sub = &h->req->sub;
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
