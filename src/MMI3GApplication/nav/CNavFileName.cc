/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-optimize-sibling-calls -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _Znwj=0x0807e738 */
#include "CNavFileName.h"

int checkAccess(const char *path, int mode) __asm__("FUN_0804c620");

int CNavFileName::exists() const
{
    return checkAccess(c_str(), 0) != -1;
}
