/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-optimize-sibling-calls */
struct GPhoneClcc {
    char pad00[0x0c];
    char at[0x48 - 0x0c];
};

extern const char s_ATCLCC[] __asm__("s_0835a544");

int GPhoneAtReq_Set(void *at, int queue, int a, int b, const char *cmd) __asm__("FUN_08167ca0");

void GPhoneClcc_Query(struct GPhoneClcc *c, int queue, int a, int b, const char *cmd) __asm__("FUN_081a23e0");

void GPhoneClcc_Query(struct GPhoneClcc *c, int queue, int a, int b, const char *cmd)
{
    ({ GPhoneAtReq_Set(c->at, queue, a, b, cmd ? cmd : s_ATCLCC); });
}
