/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN10CLayerListC1Ev=0x088e4b0c _ZN10CLayerListD1Ev=0x088e4b2c _ZN6SLayerC1Ev=0x088e4af4 _ZN7CHBListIiED1Ev=0x080728e0 _ZN7CHBListIiE6appendERKi=0x0806dfe8 */
#include "COnOffFSMHandler.h"

extern const CHBTraceInfo traceDisplay __asm__("d_09d02098");
extern const char sScreenSizeIoDisplay[] __asm__("s_096ad21c");
extern const char sDisplayAttachFailed[] __asm__("s_096ad254");
extern const char sDevAttachFailed[] __asm__("s_096ad280");
extern const char sScreenSize[] __asm__("s_096ad2a8");
extern const char sComponentConnect[] __asm__("s_096ad2d0");
extern const char sRegisterDisplayable[] __asm__("s_096ad304");
extern const char sUpdateVfb[] __asm__("s_096ad338");

struct gf_display_info_t {
    int pad[2];
    unsigned short xres;
    unsigned short yres;
    int rest[8];
};

int gf_dev_attach(void **dev, const char *name, void *info) __asm__("FUN_08049cc8");
int gf_display_attach(void **display, void *dev, int index, gf_display_info_t *info) __asm__("FUN_0804ae80");
int lmgrComponentConnect() __asm__("FUN_08513330");
int lmgrRegisterDisplayable(int id, int w, int h, int n) __asm__("FUN_08513380");
int lmgrUpdateVfb(int id) __asm__("FUN_085135f0");

template <class T> class CHBList {
public:
    ~CHBList();
    void append(const T &v);
    int m_0[4];
};

struct SLayer {
    SLayer();
    int id;
    CHBList<int> displays;
};

class CLayerList {
public:
    CLayerList();
    ~CLayerList();
    void append(const SLayer &l) __asm__("FUN_088e553c");
    int m_0[8];
};

class CDisplayManagement {
public:
    void setLayers(const CLayerList &l) __asm__("FUN_0917be14");
};

class CVideoManagement {
public:
    void init(const unsigned char &a, const unsigned char &b, const int &c) __asm__("FUN_0847e184");
    void setWindow(const unsigned char &a, const unsigned char &b, int c, int d, int e, int f) __asm__("FUN_0847e218");
    void setBrightness(const unsigned char &a, const unsigned char &b, int v) __asm__("FUN_0847e000");
    void setContrast(const unsigned char &a, const unsigned char &b, int v) __asm__("FUN_0847e050");
    void setColor(const unsigned char &a, const unsigned char &b, int v) __asm__("FUN_0847e0a0");
    void setTint(const unsigned char &a, const unsigned char &b, int v) __asm__("FUN_0847e0f0");
};

inline CVideoManagement *video(COnOffFSMHandler *self)
{
    return (CVideoManagement *)self->m_videoManagement;
}

void COnOffFSMHandler::f5558()
{
    CHBTrace trace(&traceDisplay);
    CLayerList layers;
    SLayer first;
    SLayer second;
    int width = 800;
    int height = 480;
    void *dev;
    void *display;
    gf_display_info_t info;
    if (gf_dev_attach(&dev, 0, 0) == 0) {
        if (gf_display_attach(&display, dev, 0, &info) == 0) {
            width = info.xres;
            height = info.yres;
            trace.info(sScreenSizeIoDisplay, width, height);
        } else
            trace.info(sDisplayAttachFailed);
    } else
        trace.info(sDevAttachFailed);
    trace.info(sScreenSize, width, height);
    trace.info(sComponentConnect, lmgrComponentConnect());
    trace.info(sRegisterDisplayable, lmgrRegisterDisplayable(17, width, height, 1));
    trace.info(sUpdateVfb, lmgrUpdateVfb(17));
    first.id = 97;
    first.displays.append(17);
    second.id = 98;
    second.displays.append(0);
    layers.append(first);
    layers.append(second);
    ((CDisplayManagement *)m_displayManagement)->setLayers(layers);
    video(this)->init(2, 1, 1);
    if ((height == 240) & (width == 400)) {
        video(this)->setWindow(2, 1, 9, 4, 708, 480);
        video(this)->setBrightness(2, 1, -10);
        video(this)->setContrast(2, 1, -10);
        video(this)->setColor(2, 1, 25);
        video(this)->setTint(2, 1, 0);
    } else {
        video(this)->setWindow(2, 1, 6, 0, 708, 480);
        video(this)->setBrightness(2, 1, -10);
        video(this)->setContrast(2, 1, -10);
        video(this)->setColor(2, 1, 50);
        video(this)->setTint(2, 1, 0);
    }
}
