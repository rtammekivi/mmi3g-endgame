/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "dlist.h"
#include "wbxml.h"

struct smlc_target {
    struct dl link;
    const char *uri;
};

extern struct dl smlc_targets __asm__("d_083d4b80");

unsigned char wbxml_StrCmp(struct wbxml_in *s, const char *b) __asm__("FUN_080da1f4");

struct smlc_target *smlc_FindTarget(struct wbxml_in *uri) __asm__("FUN_080c6094");

struct smlc_target *smlc_FindTarget(struct wbxml_in *uri)
{
    struct dl *n;

    for (n = smlc_targets.next; n != &smlc_targets; n = n->next)
        if (wbxml_StrCmp(uri, ((struct smlc_target *)n)->uri) == 0)
            return (struct smlc_target *)n;
    return 0;
}
