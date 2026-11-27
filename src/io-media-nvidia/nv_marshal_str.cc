/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: strlen=0x08045d20 _ZNSs6assignEPKcj=0x08044fe8 _ZdlPv=0x08045420 */
extern "C" {
unsigned strlen(const char *s);
void _ZNSs6assignEPKcj(void *s, const char *c, unsigned n);
void _ZdlPv(void *p);
}

#define FM_ADJ(p, o) ((p) + *(int *)(*(char **)(p) - (o)))

void fm_put_u8(char *p, unsigned char v, char *b) __asm__("FUN_0817e2e0");
void fm_put_u16(char *p, unsigned short v, char *b) __asm__("FUN_0817e300");
void fm_put_u32(char *p, unsigned v, char *b) __asm__("FUN_0817e320");
void fm_put_u64(char *p, unsigned long long v, char *b) __asm__("FUN_0817e340");
void fm_put_s8(char *p, signed char v, char *b) __asm__("FUN_0817e360");
void fm_put_s16(char *p, short v, char *b) __asm__("FUN_0817e380");
void fm_put_s32(char *p, int v, char *b) __asm__("FUN_0817e3a0");
void fm_put_s64(char *p, long long v, char *b) __asm__("FUN_0817e3c0");
void fm_put_wstr(char *p, void *s, char *b) __asm__("FUN_0817e3e0");
void fm_put_str(char *p, void *s, char *b) __asm__("FUN_0817e460");
unsigned char fm_get_u8(char *p, const char *b) __asm__("FUN_0817e4a0");
unsigned short fm_get_u16(char *p, const char *b) __asm__("FUN_0817e4c0");
unsigned fm_get_u32(char *p, const char *b) __asm__("FUN_0817e4e0");
unsigned long long fm_get_u64(char *p, const char *b) __asm__("FUN_0817e500");
signed char fm_get_s8(char *p, const char *b) __asm__("FUN_0817e520");
short fm_get_s16(char *p, const char *b) __asm__("FUN_0817e540");
int fm_get_s32(char *p, const char *b) __asm__("FUN_0817e560");
long long fm_get_s64(char *p, const char *b) __asm__("FUN_0817e580");
void fm_get_wstr(char *p, void *s, const char *b) __asm__("FUN_0817e5a0");
void fm_get_str(char *p, void *s, const char *b) __asm__("FUN_0817e640");

void fm_get_str(char *p, void *s, const char *b)
{
    _ZNSs6assignEPKcj(s, b, strlen(b));
}

void fm_dtor(void **p) __asm__("FUN_0817e680");
void fm_dtor(void **p)
{
    *p = (void *)0x082b5f44;
}

void fm_th_dtor(char *p)
{
    fm_dtor((void **)FM_ADJ(p, 92));
}

void fm_ddtor(void **p)
{
    *p = (void *)0x082b5f44;
    _ZdlPv(p);
}

void fm_th_ddtor(char *p)
{
    fm_ddtor((void **)FM_ADJ(p, 92));
}

void fm_th_put_u8(char *p, unsigned char v, char *b)
{
    fm_put_u8(FM_ADJ(p, 12), v, b);
}

void fm_th_put_u16(char *p, unsigned short v, char *b)
{
    volatile unsigned short t = v;
    fm_put_u16(FM_ADJ(p, 16), v, b);
}

void fm_th_put_u32(char *p, unsigned v, char *b)
{
    fm_put_u32(FM_ADJ(p, 20), v, b);
}

void fm_th_put_u64(char *p, unsigned long long v, char *b)
{
    fm_put_u64(FM_ADJ(p, 24), v, b);
}

void fm_th_put_s8(char *p, signed char v, char *b)
{
    fm_put_s8(FM_ADJ(p, 28), v, b);
}

void fm_th_put_s16(char *p, short v, char *b)
{
    fm_put_s16(FM_ADJ(p, 32), v, b);
}

void fm_th_put_s32(char *p, int v, char *b)
{
    fm_put_s32(FM_ADJ(p, 36), v, b);
}

void fm_th_put_s64(char *p, long long v, char *b)
{
    fm_put_s64(FM_ADJ(p, 40), v, b);
}

void fm_th_put_wstr(char *p, void *s, char *b)
{
    fm_put_wstr(FM_ADJ(p, 44), s, b);
}

void fm_th_put_str(char *p, void *s, char *b)
{
    fm_put_str(FM_ADJ(p, 48), s, b);
}

unsigned char fm_th_get_u8(char *p, const char *b)
{
    return fm_get_u8(FM_ADJ(p, 52), b);
}

unsigned short fm_th_get_u16(char *p, const char *b)
{
    return fm_get_u16(FM_ADJ(p, 56), b);
}

unsigned fm_th_get_u32(char *p, const char *b)
{
    return fm_get_u32(FM_ADJ(p, 60), b);
}

unsigned long long fm_th_get_u64(char *p, const char *b)
{
    return fm_get_u64(FM_ADJ(p, 64), b);
}

signed char fm_th_get_s8(char *p, const char *b)
{
    return fm_get_s8(FM_ADJ(p, 68), b);
}

short fm_th_get_s16(char *p, const char *b)
{
    return fm_get_s16(FM_ADJ(p, 72), b);
}

int fm_th_get_s32(char *p, const char *b)
{
    return fm_get_s32(FM_ADJ(p, 76), b);
}

long long fm_th_get_s64(char *p, const char *b)
{
    return fm_get_s64(FM_ADJ(p, 80), b);
}

void fm_th_get_wstr(char *p, void *s, const char *b)
{
    fm_get_wstr(FM_ADJ(p, 84), s, b);
}

void fm_th_get_str(char *p, void *s, const char *b)
{
    fm_get_str(FM_ADJ(p, 88), s, b);
}
