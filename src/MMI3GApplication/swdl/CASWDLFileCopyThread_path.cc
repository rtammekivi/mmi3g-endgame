/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms: _ZN11CSwdlStringC1ERKS_=0x08609b84 */
#include "CASWDLFileCopyThread.h"

CSwdlString CASWDLFileCopyThread::withoutTrailingSlash(const CSwdlString &path)
{
    int length = path.length();
    if (length > 0 && path.at(length - 1) == '/')
        return path.substr(0, length - 1);
    return path;
}
