/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -Isrc/MMI3GApplication/hb */
extern char vtAa87d2f78[] __asm__("d_09627e30");
extern char vtBa87d2f78[] __asm__("d_09627ea4");
extern char vtCa87d2f78[] __asm__("d_09627eb8");
extern char vtDa87d2f78[] __asm__("d_09627ef8");
void ga87d2f78(void *a) __asm__("FUN_087d2260");
void ha87d2f78(int a, void *b) __asm__("FUN_0918d6cc");
void d1087d2dec(void *p) __asm__("FUN_087d2d94");
void d2087d2dec(void *p) __asm__("FUN_087d19ec");
void d3087d2dec(void *p) __asm__("FUN_0918de38");
void d4087d2dec(void *p) __asm__("FUN_08f5b1f4");
void d5087d2dec(void *p) __asm__("FUN_08456758");
void ba87d2f78(void *p) __asm__("FUN_0878a408");
void f087d2f78(char *a) __asm__("FUN_087d2f78");

void f087d2f78(char *a)
{
    char *s4 = a + 4;
    char *s20 = a + 20;
    char *s24 = a + 24;
    *(char **)a = vtAa87d2f78;
    *(char **)(a + 4) = vtBa87d2f78;
    *(char **)(a + 20) = vtCa87d2f78;
    *(char **)(a + 24) = vtDa87d2f78;
    ga87d2f78(a);
    if (*(int *)(a + 40))
        *(int *)(a + 40) = 0;
    ha87d2f78(*(int *)(a + 48), s24);
    d1087d2dec(a + 0xfc);
    d2087d2dec(a + 56);
    d3087d2dec(s24);
    d4087d2dec(s20);
    d5087d2dec(s4);
    ba87d2f78(a);
}
