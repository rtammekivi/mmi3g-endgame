typedef struct SlotB {
    int val;
    int pad;
    char flag;
} SlotB;

typedef struct RecB {
    int w[2];
} RecB;

extern int has_rec_b(RecB *p) __asm__("FUN_00017588");
extern SlotB *get_rec_b(RecB *p, int idx) __asm__("FUN_000170a4");

int add_rec_b(RecB *p, int idx, int val) __asm__("FUN_00017804");

int add_rec_b(RecB *p, int idx, int val)
{
    int rc = -4;

    if (p != 0) {
        SlotB *q;

        if (has_rec_b(p) == 0)
            return -6;
        q = get_rec_b(p, idx);
        rc = -1;
        if (q != 0) {
            q->val = val;
            q->flag = 1;
            rc = 0;
        }
    }
    return rc;
}
