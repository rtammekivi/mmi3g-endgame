/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneCpin {
    char pad00[0x0c];
    char at[0x48 - 0x0c];
    char pad48[0x4c - 0x48];
    int b;
};

extern const char s_ATCPIN[] __asm__("s_0835a734");

int GPhoneAtReq_Set(void *at, int queue, int a, int b, const char *cmd) __asm__("FUN_08167ca0");

void GPhoneCpin_Query(struct GPhoneCpin *c, int queue, int a, int b) __asm__("FUN_081a3048");

void GPhoneCpin_Query(struct GPhoneCpin *c, int queue, int a, int b)
{
    c->b = b;
    ({ GPhoneAtReq_Set(c->at, queue, a, b, s_ATCPIN); });
}
