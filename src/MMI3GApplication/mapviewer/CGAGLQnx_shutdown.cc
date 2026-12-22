/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZTV8CGAGLQnx=0x0982eb3c printf=0x08048fc4 __get_errno_ptr=0x0804acc0 eglGetError=0x0804b644 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 atomic_sub_value=0x0804aac8 eglTerminate=0x0804b6ec gf_display_detach=0x0804adf4 gf_dev_detach=0x08049de0 pthread_mutex_lock=0x0804c770 pthread_mutex_unlock=0x0804bd28 _ZN8CGAGLQnx7cleanupEP12CGSurfaceQnx=0x08d078dc _ZN8CGAGLQnxD1Ev=0x08d0844c _ZN8CGAGLQnxD0Ev=0x08d083bc _ZN9CGAGLBaseD2Ev=0x08d0ec88 _ZdlPv=0x0807e414 */
#include "CGAGLQnx.h"

struct gf_display;

extern "C" {
int eglTerminate(EGLDisplay display);
void gf_display_detach(gf_display *display);
int pthread_mutex_lock(void *mutex);
int pthread_mutex_unlock(void *mutex);
}

class CGReferenceCount {
public:
    int isUsedAfterRelease() { return atomic_sub_value(&m_count, 1) != 1; }

private:
    volatile unsigned m_count;
};

class CGMutexLock {
public:
    CGMutexLock(void *mutex) : m_mutex(mutex) { pthread_mutex_lock(m_mutex); }
    ~CGMutexLock() { pthread_mutex_unlock(m_mutex); }

private:
    void *m_mutex;
};

extern const CHBTraceInfo traceFree __asm__("d_09d0c958");
extern CGReferenceCount initializationCount __asm__("d_09a5aea8");
extern EGLDisplay globalDisplay __asm__("d_09d0c900");
extern gf_display *globalGFDisplay __asm__("d_09d0c8b4");
extern gf_dev_t globalDevice __asm__("d_09d0c904");
extern int graphicsMutex __asm__("d_09d0c908");
extern int graphicsCount __asm__("d_09a5aeac");
extern CGSurfaceQnx *sharedSurface __asm__("d_09a5aeb0");

void CGGlobalGFInitialization::free()
{
    CHBTrace trace(&traceFree);
    if (!initializationCount.isUsedAfterRelease()) {
        CGGRGraphicLocker::lock();
        if (!eglTerminate(globalDisplay))
            REPORT_EGL_ERROR(1374)
        CGGRGraphicLocker::unlock();
        gf_display_detach(globalGFDisplay);
        gf_dev_detach(globalDevice);
    }
}

CGAGLQnx::~CGAGLQnx()
{
    CGMutexLock lock(&graphicsMutex);
    if (--graphicsCount == 0 && sharedSurface) {
        cleanup(sharedSurface);
        ::operator delete(sharedSurface);
        sharedSurface = 0;
    }
    CGGlobalGFInitialization::free();
}
