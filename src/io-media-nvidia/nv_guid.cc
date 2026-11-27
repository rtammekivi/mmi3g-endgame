/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct fn_guid {
    unsigned d1;
    unsigned short d2;
    unsigned short d3;
    unsigned char d4[8] __attribute__((aligned(4)));
    fn_guid();
};

unsigned fn_guid_err(void) __asm__("FUN_08183ca0");
unsigned fn_guid_err(void)
{
    return 0x8000000a;
}

int fn_guid_zero(void)
{
    return 0;
}

fn_guid::fn_guid() : d1(0), d2(0), d3(0)
{
    __builtin_memset(d4, 0, 8);
}

void fn_guid_copy1(fn_guid *g, const fn_guid *s)
{
    *g = *s;
}

void fn_guid_copy2(fn_guid *g, const fn_guid *s) __asm__("FUN_08183d40");
void fn_guid_copy2(fn_guid *g, const fn_guid *s)
{
    *g = *s;
}
