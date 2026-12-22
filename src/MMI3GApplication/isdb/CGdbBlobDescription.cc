/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -fcheck-new -Isrc/MMI3GApplication/isdb -Isrc/MMI3GApplication/hydra -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager */
/* asmtree-syms: sprintf=0x0804bf58 */
#include "CGdbBlob.h"
#include "CGnTrace.h"

extern "C" int sprintf(char *text, const char *format, ...);

extern const CGnTraceContext traceObject_description __asm__("d_0981f1e4");
extern const char s_bufferNull[] __asm__("s_0981f1c0");
extern const char s_empty[] __asm__("s_0981f1d0");
extern const char s_blobType[] __asm__("s_0981f1d4");

void CGdbBlob::getDescription(char *buffer)
{
    CGnTraceScope trace(&traceObject_description);
    if (!buffer)
        GN_ASSERT(&traceObject_description, GnError, 47, s_bufferNull, (s_empty));
    else
        sprintf(buffer, s_blobType, m_blobType, m_blobSubType);
}
