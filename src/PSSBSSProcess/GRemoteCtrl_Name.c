/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -nopad */
#include "gremotectrl.h"

const char *GRemoteCtrl_Name(int i) __asm__("FUN_08107594");
struct GRemoteCtrl_Elem *GRemoteCtrl_Elem(struct GRemoteCtrl *grc, unsigned int i) __asm__("FUN_081075b0");

extern const char *const GRemoteCtrl_names[] __asm__("d_083afefc");

const char *GRemoteCtrl_Name(int i)
{
    return GRemoteCtrl_names[i];
}

struct GRemoteCtrl_Elem *GRemoteCtrl_Elem(struct GRemoteCtrl *grc, unsigned int i)
{
    if (i > 12)
        return 0;
    return &grc->data.elem[i];
}
