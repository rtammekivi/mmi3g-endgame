/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#define EMPTY ((const char *)0x08382978)

extern const char str_stopped[] __asm__("s_08381c7c");
extern const char str_playing[] __asm__("s_08381c94");
extern const char str_paused[] __asm__("s_08381cac");
extern const char str_fwdSeek[] __asm__("s_08381cc4");
extern const char str_revSeek[] __asm__("s_08381ce0");
extern const char str_error[] __asm__("s_08380aa8");

const char *avrcp_mediaStatusStr(unsigned int s) __asm__("FUN_081cfac0");

const char *avrcp_mediaStatusStr(unsigned int s)
{
    const char *r = EMPTY;

    switch (s) {
    case 0: r = str_stopped; break;
    case 1: r = str_playing; break;
    case 2: r = str_paused; break;
    case 3: r = str_fwdSeek; break;
    case 4: r = str_revSeek; break;
    case 5: r = str_error; break;
    }
    return r;
}
