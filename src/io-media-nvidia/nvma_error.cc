/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
extern const char s_082b43f0[] __asm__("s_082b43f0");
extern const char s_082b43fc[] __asm__("s_082b43fc");
extern const char s_082b4410[] __asm__("s_082b4410");
extern const char s_082b4438[] __asm__("s_082b4438");
extern const char s_082b4464[] __asm__("s_082b4464");
extern const char s_082b448c[] __asm__("s_082b448c");
extern const char s_082b44b4[] __asm__("s_082b44b4");
extern const char s_082b44cc[] __asm__("s_082b44cc");
extern const char s_082b44ec[] __asm__("s_082b44ec");
extern const char s_082b451c[] __asm__("s_082b451c");
extern const char s_082b4548[] __asm__("s_082b4548");
extern const char s_082b456c[] __asm__("s_082b456c");
extern const char s_082b458c[] __asm__("s_082b458c");
extern const char s_082b45a8[] __asm__("s_082b45a8");
extern const char s_082b45c4[] __asm__("s_082b45c4");
extern const char s_082b4850[] __asm__("s_082b4850");
extern const char s_082b4868[] __asm__("s_082b4868");
extern const char s_082b45e4[] __asm__("s_082b45e4");
extern const char s_082b460c[] __asm__("s_082b460c");
extern const char s_082b463c[] __asm__("s_082b463c");
extern const char s_082b4650[] __asm__("s_082b4650");
extern const char s_082b467c[] __asm__("s_082b467c");
extern const char s_082b46a4[] __asm__("s_082b46a4");
extern const char s_082b46d4[] __asm__("s_082b46d4");
extern const char s_082b4724[] __asm__("s_082b4724");
extern const char s_082b4750[] __asm__("s_082b4750");
extern const char s_082b476c[] __asm__("s_082b476c");
extern const char s_082b4664[] __asm__("s_082b4664");
extern const char s_082b4704[] __asm__("s_082b4704");
extern const char s_082b4a34[] __asm__("s_082b4a34");
extern const char s_082b4784[] __asm__("s_082b4784");
extern const char s_082b47b0[] __asm__("s_082b47b0");
extern const char s_082b47c8[] __asm__("s_082b47c8");
extern const char s_082b479c[] __asm__("s_082b479c");
extern const char s_082b47e0[] __asm__("s_082b47e0");
extern const char s_082b4808[] __asm__("s_082b4808");
extern const char s_082b4828[] __asm__("s_082b4828");
extern const char s_082b4840[] __asm__("s_082b4840");
extern const char s_082b4888[] __asm__("s_082b4888");
extern const char s_082b48a4[] __asm__("s_082b48a4");
extern const char s_082b48cc[] __asm__("s_082b48cc");
extern const char s_082b48e8[] __asm__("s_082b48e8");
extern const char s_082b490c[] __asm__("s_082b490c");
extern const char s_082b4924[] __asm__("s_082b4924");
extern const char s_082b4938[] __asm__("s_082b4938");
extern const char s_082b4960[] __asm__("s_082b4960");
extern const char s_082b4994[] __asm__("s_082b4994");
extern const char s_082b4978[] __asm__("s_082b4978");
extern const char s_082b49ac[] __asm__("s_082b49ac");
extern const char s_082b49c4[] __asm__("s_082b49c4");
extern const char s_082b49d4[] __asm__("s_082b49d4");
extern const char s_082b49f0[] __asm__("s_082b49f0");
extern const char s_082b4a10[] __asm__("s_082b4a10");
extern const char s_082b4a68[] __asm__("s_082b4a68");

struct nvma_ops2 {
    void *pad0[4];
    int (*op4)(void *a, void *b, void *c, void *d);
    int (*op5)(void *a, void *b, void *c, void *d);
};
extern nvma_ops2 nvma_ops2_obj __asm__("d_082c5474");
extern int nvma_error __asm__("d_0838215c");

const char *nvma_error_str(int err) __asm__("FUN_081506a0");
const char *nvma_error_str(int err)
{
    switch (err) {
    case 0:
        return s_082b43f0;
    case 1:
        return s_082b43fc;
    case 2:
        return s_082b4410;
    case 3:
        return s_082b4438;
    case 4:
        return s_082b4464;
    case 5:
        return s_082b448c;
    case 6:
        return s_082b44b4;
    case 7:
        return s_082b44cc;
    case 0x64:
        return s_082b44ec;
    case 0x65:
        return s_082b451c;
    case 0x6e:
        return s_082b4548;
    case 0x6f:
        return s_082b456c;
    case 0xc8:
        return s_082b458c;
    case 0xc9:
        return s_082b45a8;
    case 0x12c:
        return s_082b45c4;
    case 0x12d:
        return s_082b4850;
    case 0x12e:
        return s_082b4868;
    case 0x190:
        return s_082b45e4;
    case 0x191:
        return s_082b460c;
    case 0x192:
        return s_082b463c;
    case 0x193:
        return s_082b4650;
    case 0x194:
        return s_082b467c;
    case 0x195:
        return s_082b46a4;
    case 0x196:
        return s_082b46d4;
    case 0x197:
        return s_082b4724;
    case 0x198:
        return s_082b4750;
    case 0x199:
        return s_082b476c;
    case 0x19a:
        return s_082b4664;
    case 0x19b:
        return s_082b4704;
    case 0x19c:
        return s_082b4a34;
    case 0x1f4:
        return s_082b4784;
    case 0x1f5:
        return s_082b47b0;
    case 0x1f6:
        return s_082b47c8;
    case 0x1f7:
        return s_082b479c;
    case 0x258:
        return s_082b47e0;
    case 0x259:
        return s_082b4808;
    case 0x25a:
        return s_082b4828;
    case 0x25b:
        return s_082b4840;
    case 0x2bc:
        return s_082b4888;
    case 0x2bd:
        return s_082b48a4;
    case 0x2be:
        return s_082b48cc;
    case 0x2bf:
        return s_082b48e8;
    case 0x2c0:
        return s_082b490c;
    case 0x2c1:
        return s_082b4924;
    case 0x320:
        return s_082b4938;
    case 0x384:
        return s_082b4960;
    case 0x3e8:
        return s_082b4994;
    case 0x3e9:
        return s_082b4978;
    case 0x3ea:
        return s_082b49ac;
    case 0x44c:
        return s_082b49c4;
    case 0x44d:
        return s_082b49d4;
    case 0x44e:
        return s_082b49f0;
    case 0x44f:
        return s_082b4a10;
    }
    return s_082b4a68;
}

int nvma_get_error(void) __asm__("FUN_08150aa0");
int nvma_get_error(void)
{
    return nvma_error;
}

int nvma_query2(int *a, int *b) __asm__("FUN_08150ac0");
int nvma_query2(int *a, int *b)
{
    *a = 0;
    *b = 0;
    return 1;
}

int nvma_query1(int *a) __asm__("FUN_08150ae0");
int nvma_query1(int *a)
{
    *a = 0;
    return 1;
}

int nvma_op4(void *a, void *b, void *c, void *d) __asm__("FUN_08150b00");
int nvma_op4(void *a, void *b, void *c, void *d)
{
    if (!nvma_ops2_obj.op4) {
        nvma_error = 6;
        return 0;
    }
    return nvma_ops2_obj.op4(a, b, c, d);
}

int nvma_op5(void *a, void *b, void *c, void *d) __asm__("FUN_08150b40");
int nvma_op5(void *a, void *b, void *c, void *d)
{
    if (!nvma_ops2_obj.op5) {
        nvma_error = 6;
        return 0;
    }
    return nvma_ops2_obj.op5(a, b, c, d);
}
