/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct dproto_name {
    int id;
    const char *str;
    int len;
};

struct dproto_tag {
    int id;
    const char *str;
    int len;
    int f12;
};

extern int dproto_namesReady __asm__("d_0839fb0c");
extern struct dproto_tag dproto_tags[] __asm__("d_0839f4d8");
extern struct dproto_name dproto_names[] __asm__("d_0839f758");

unsigned int strlen(const char *s) __asm__("FUN_08048f34");

int dproto_InitNames(void) __asm__("FUN_080aebc8");

int dproto_InitNames(void)
{
    int i;

    if (dproto_namesReady == 0) {
        for (i = 0; dproto_tags[i].id != -1; i++)
            dproto_tags[i].len = strlen(dproto_tags[i].str);
        for (i = 0; dproto_names[i].id != -1; i++)
            dproto_names[i].len = strlen(dproto_names[i].str);
        dproto_namesReady = 1;
    }
    return 0;
}
