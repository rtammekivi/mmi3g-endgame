/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "gdm.h"

int GCFParse_GetErrorDetails(void *parser, void *msg, int *line, int *col, const char **text);

extern const char fmt_s[] __asm__("s_0811c108");

void GDM_SetParseError(struct Gdm *g, void *parser, void *msg) __asm__("FUN_0804fff0");

void GDM_SetParseError(struct Gdm *g, void *parser, void *msg)
{
    const char *text = 0;
    int line = 0;
    int col = 0;

    if (g != 0 && parser != 0 && msg != 0 && dynstring_reset(g->err) == 0
        && GCFParse_GetErrorDetails(parser, msg, &line, &col, &text) == 0 && text != 0)
        dynstring_append(g->err, fmt_s, text);
}
