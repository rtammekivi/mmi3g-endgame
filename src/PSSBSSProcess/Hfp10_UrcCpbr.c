/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct PbEntry {
    int index;
    char name[0xdc - 4];
};

struct PbArray {
    char pad0[0xc];
    struct PbEntry *entries;
    unsigned int count;
};

struct PbList {
    char pad0[8];
    struct PbArray arr;
};

struct Hfp10 {
    char pad0[0x10];
    int state;
    char pad14[0xa0 - 0x14];
    int charset;
    char pada4[0x250 - 0xa4];
    char job[0x7f8 - 0x250];
    char pb[0x91c - 0x7f8];
    struct PbList *list;
    unsigned short index;
};

int FUN_081a39f8(void *pb, char **line, int *status, int (*cb)(), int a, int b) __asm__("FUN_081a39f8");
int FUN_08046bc4() __asm__("FUN_08046bc4");
int gsm0_To_utf8() __asm__("FUN_08046e9c");
int GPhoneJob_GetState(void *j) __asm__("FUN_081673f6");
unsigned int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");

void Hfp10_UrcCpbr(struct Hfp10 *h, char **line, int *status) __asm__("FUN_081728e0");

void Hfp10_UrcCpbr(struct Hfp10 *h, char **line, int *status)
{
    if (h->charset == 4)
        FUN_081a39f8(h->pb, line, status, FUN_08046bc4, 0, 0);
    else if (h->charset == 11)
        FUN_081a39f8(h->pb, line, status, 0, 0, 0);
    else
        FUN_081a39f8(h->pb, line, status, gsm0_To_utf8, 0, 0);
    if (GPhoneJob_GetState(h->job) == 3 && h->state == 41) {
        struct PbArray *a = &h->list->arr;

        if (h->index != 0 && h->index <= a->count) {
            struct PbEntry *e = &a->entries[h->index - 1];

            if (StarRec_PAL_strlen(e->name) > 2
                && e->name[StarRec_PAL_strlen(e->name) - 2] == '@'
                && e->name[StarRec_PAL_strlen(e->name) - 1] == '@')
                e->name[StarRec_PAL_strlen(e->name) - 2] = 0;
        }
    }
}
