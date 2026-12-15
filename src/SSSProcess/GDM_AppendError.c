/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "gdm.h"

extern const char str_stars[] __asm__("s_0811c104");
extern const char fmt_s[] __asm__("s_0811c108");

void GDM_AppendError(struct Gdm *g, const char *s) __asm__("FUN_0804f424");

void GDM_AppendError(struct Gdm *g, const char *s)
{
    if (g == 0)
        return;
    if (s == 0)
        dynstring_append(g->err, str_stars);
    else
        dynstring_append(g->err, fmt_s, s);
}
