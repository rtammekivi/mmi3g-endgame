typedef struct Slot {
    int val;
    int pad;
    char flag;
} Slot;

typedef struct RecA {
    int w[2];
} RecA;

extern int has_rec_a(RecA *p) __asm__("FUN_00017184");
extern Slot *get_rec_a(RecA *p, int idx) __asm__("FUN_00016fdc");

int add_rec_a(RecA *p, int idx, int val) __asm__("FUN_000171bc");

int add_rec_a(RecA *p, int idx, int val)
{
    int rc = -4;

    if (p != 0) {
        Slot *q;

        if (has_rec_a(p) == 0)
            return -6;
        q = get_rec_a(p, idx);
        rc = -1;
        if (q != 0) {
            q->val = val;
            q->flag = 1;
            rc = 0;
        }
    }
    return rc;
}
