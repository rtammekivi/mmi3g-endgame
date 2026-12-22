/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: printf=0x08048fc4 __get_errno_ptr=0x0804acc0 eglGetError=0x0804b644 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 memcpy=0x08049910 _Znaj=0x0807e760 _ZdaPv=0x0807e79c eglGetConfigAttrib=0x0804ce54 eglChooseConfig=0x0804abfc eglGetDisplay=0x0804bbbc eglInitialize=0x0804cd90 gf_dev_attach=0x08049cc8 gf_display_attach=0x0804ae80 pthread_mutex_lock=0x0804c770 pthread_mutex_unlock=0x0804bd28 _ZN24CGGlobalGFInitialization3getERP7_gf_devRP8CHBMutexRPvS7_R15CGDisplayFormatR13CGDisplayInfoRP10gf_display=0x08d0a0b4 */
#include "CGAGLQnx.h"

enum {
    EGL_ALPHA_SIZE = 0x3021,
    EGL_BLUE_SIZE = 0x3022,
    EGL_GREEN_SIZE = 0x3023,
    EGL_RED_SIZE = 0x3024,
    EGL_TRANSPARENT_TYPE = 0x3032
};

enum {
    GF_FORMAT_PKBE_RGB565 = 0x1310,
    GF_FORMAT_PKBE_ARGB1555 = 0x1710,
    GF_FORMAT_PKLE_RGB565 = 0x1110,
    GF_FORMAT_PKLE_ARGB1555 = 0x1510
};

enum { MaxConfigCount = 40, SurfaceFlags = 3 };

extern "C" {
void *memcpy(void *to, const void *from, unsigned size);
int pthread_mutex_lock(CHBMutex *mutex);
int pthread_mutex_unlock(CHBMutex *mutex);
int gf_display_attach(gf_display **display, gf_dev_t device, int index, CGDisplayInfo *info);
EGLDisplay eglGetDisplay(gf_dev_t device);
int eglInitialize(EGLDisplay display, int *major, int *minor);
int eglChooseConfig(EGLDisplay display, const int *attributes, EGLConfig *configs, int size, int *count);
}

extern const char s_0982f60c[] __asm__("s_0982f60c");
extern const char s_0982f644[] __asm__("s_0982f644");
extern const CHBTraceInfo traceGet __asm__("d_09d0c97c");
extern CHBMutex initializationMutex __asm__("d_09d0c8ac");
extern volatile unsigned initializationCount __asm__("d_09a5aea8");
extern gf_dev_t globalDevice __asm__("d_09d0c904");
extern gf_display *globalGFDisplay __asm__("d_09d0c8b4");
extern CGDisplayInfo globalDisplayInfo __asm__("d_09d0c8b8");
extern EGLDisplay globalDisplay __asm__("d_09d0c900");
extern EGLConfig globalConfig __asm__("d_09d0c8fc");
extern EGLConfig globalPbufferConfig __asm__("d_09d0c8f8");
extern EGLConfig globalZBufferConfig __asm__("d_09d0c8f4");
extern CGDisplayFormat globalFormat __asm__("d_09d0c8ec");
extern CGDisplayFormat globalZBufferFormat __asm__("d_09d0c8e4");
extern int configAttributes[] __asm__("d_09a5aee0");
extern int pbufferConfigAttributes[] __asm__("d_09a5aeec");
extern int zBufferConfigAttributes[] __asm__("d_09a5af18");

static inline unsigned exchangeIfEqual(unsigned expected, unsigned value, volatile unsigned *target)
{
    unsigned previous;
    __asm__ __volatile__(
        "mov	%1,r0;"
        "mov	%2,r5;"
        "mov	%3,r4;"
        "trapa	#0xff;"
        "mov	r0,%0;"
        : "=&r"(previous)
        : "r"(expected), "r"(value), "r"(target)
        : "r0", "r4", "r5", "cc", "memory");
    return previous;
}

void CGGlobalGFInitialization::get(gf_dev_t &device, CHBMutex *&mutex, EGLDisplay &display, EGLConfig &config,
                                   CGDisplayFormat &format, CGDisplayInfo &info, gf_display *&gfDisplay)
{
    CHBTrace trace(&traceGet);
    pthread_mutex_lock(&initializationMutex);
    if (exchangeIfEqual(0, 1, &initializationCount) == 0) {
        gf_dev_info_t deviceInfo;
        while (gf_dev_attach(&globalDevice, 0, &deviceInfo) != 0)
            ;
        gf_dev_t attachedDevice = globalDevice;
        CHECK_GF(1201, gf_display_attach(&globalGFDisplay, attachedDevice, 0, &globalDisplayInfo), s_0982f60c)
        globalDevice = attachedDevice;
        CGGRGraphicLocker::lock();
        globalDisplay = eglGetDisplay(globalDevice);
        if (!globalDisplay)
            REPORT_EGL_ERROR(1210)
        if (!eglInitialize(globalDisplay, 0, 0))
            REPORT_EGL_ERROR(1215)
        int count = 0;
        if (!eglChooseConfig(globalDisplay, configAttributes, &globalConfig, 1, &count))
            REPORT_EGL_ERROR(1218)
        if (count != 1) {
            trace.error(s_0982f644);
            hbAssertFailed(1221, s_0982eb70);
        }
        int displayFormat = globalDisplayInfo.m_format;
        switch (displayFormat) {
        case GF_FORMAT_PKBE_ARGB1555:
            globalFormat.m_format = GF_FORMAT_PKLE_ARGB1555;
            break;
        case GF_FORMAT_PKBE_RGB565:
            globalFormat.m_format = GF_FORMAT_PKLE_RGB565;
            break;
        default:
            globalFormat.m_format = displayFormat;
            break;
        }
        globalFormat.m_flags = SurfaceFlags;
        count = 0;
        EGLConfig *configs = new EGLConfig[MaxConfigCount];
        if (!eglChooseConfig(globalDisplay, pbufferConfigAttributes, configs, MaxConfigCount, &count))
            REPORT_EGL_ERROR(1253)
        for (int i = 0; i < count; i++) {
            int depthSize;
            int stencilSize;
            int redSize;
            int greenSize;
            int blueSize;
            int alphaSize;
            int transparentType;
            if (!eglGetConfigAttrib(globalDisplay, configs[i], EGL_DEPTH_SIZE, &depthSize))
                REPORT_EGL_ERROR(1265)
            if (!eglGetConfigAttrib(globalDisplay, configs[i], EGL_STENCIL_SIZE, &stencilSize))
                REPORT_EGL_ERROR(1266)
            if (!eglGetConfigAttrib(globalDisplay, configs[i], EGL_RED_SIZE, &redSize))
                REPORT_EGL_ERROR(1267)
            if (!eglGetConfigAttrib(globalDisplay, configs[i], EGL_GREEN_SIZE, &greenSize))
                REPORT_EGL_ERROR(1268)
            if (!eglGetConfigAttrib(globalDisplay, configs[i], EGL_BLUE_SIZE, &blueSize))
                REPORT_EGL_ERROR(1269)
            if (!eglGetConfigAttrib(globalDisplay, configs[i], EGL_ALPHA_SIZE, &alphaSize))
                REPORT_EGL_ERROR(1270)
            if (!eglGetConfigAttrib(globalDisplay, configs[i], EGL_TRANSPARENT_TYPE, &transparentType))
                REPORT_EGL_ERROR(1271)
            if (redSize == 5 && greenSize == 6 && blueSize == 5 && depthSize == 0 && stencilSize == 0
                && transparentType == 0)
                globalPbufferConfig = configs[i];
        }
        delete[] configs;
        if (count == 0)
            globalPbufferConfig = 0;
        count = 0;
        if (!eglChooseConfig(globalDisplay, zBufferConfigAttributes, &globalZBufferConfig, 1, &count))
            REPORT_EGL_ERROR(1307)
        CGGRGraphicLocker::unlock();
        if (count != 1) {
            trace.error(s_0982f644);
            hbAssertFailed(1313, s_0982eb70);
        }
        globalZBufferFormat.m_format = globalFormat.m_format;
        globalZBufferFormat.m_flags = SurfaceFlags;
    } else {
        atomic_add(&initializationCount, 1);
        addThread();
    }
    device = globalDevice;
    mutex = &initializationMutex;
    display = globalDisplay;
    config = globalConfig;
    format = globalFormat;
    memcpy(&info, &globalDisplayInfo, sizeof(CGDisplayInfo));
    gfDisplay = globalGFDisplay;
    pthread_mutex_unlock(&initializationMutex);
}
