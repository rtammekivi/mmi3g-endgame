/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "obexlink.h"

struct obex_linkref {
    char pad0[8];
    struct obex_acl *acl;
};

extern unsigned char obex_linkMode __asm__("d_083d5490");
int obex_linkSetup(struct obex_acl **acl, struct obex_dev *dev, unsigned char mode) __asm__("FUN_081e72a8");

void obex_linkConfigure(struct obex_linkref *r) __asm__("FUN_081e74dc");

void obex_linkConfigure(struct obex_linkref *r)
{
    struct obex_acl *acl = r->acl;

    obex_linkSetup(&acl, acl->dev, obex_linkMode);
}
