/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: printf=0x08048fc4 eglGetError=0x0804b644 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 pthread_mutex_lock=0x0804c770 pthread_mutex_unlock=0x0804bd28 _ZN9CHBStringC1Ev=0x08077ef0 eglMakeCurrent=0x0804ca48 _ZN14CGRenderTarget4lockEv=0x08d0f5f0 */
#include "CGAGLQnx.h"

int hbMutexLock(CHBMutex *mutex, int timeout) __asm__("FUN_08095ef8");

extern const char s_09830090[] __asm__("s_09830090");
extern const char s_098300b4[] __asm__("s_098300b4");
extern const char s_098300cc[] __asm__("d_098300cc");
extern CHBMutex graphicLock __asm__("d_09d0cb4c");
extern CGRenderTarget *currentTarget __asm__("d_09a5af88");

void CGRenderTarget::lock()
{
    hbMutexLock(&graphicLock, -1);
    if (currentTarget != this) {
        if (!eglMakeCurrent(m_display, m_surface, m_surface, m_context)) {
            const char *name = eglErrorName(eglGetError());
            CHBString message;
            message.format(s_09830090, s_098300b4, 108, name);
            hbErrorLog(0, 1, message.c_str());
            printf(s_098300cc, message.c_str());
            dumpGraphicState();
        }
        currentTarget = this;
    }
}
