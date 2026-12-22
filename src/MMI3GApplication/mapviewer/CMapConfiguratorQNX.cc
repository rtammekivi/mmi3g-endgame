/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _Znwj=0x0807e738 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1Ej=0x08079034 _ZN9CHBStringD1Ev=0x08077774 _ZN15CMapPerspectiveC1Efffff=0x08d31520 _ZN20CMapPerspectiveTableC1Ev=0x08d126a4 _ZN14CMapScaleRangeC1ERKfS1_=0x0855793c _ZN14CMapScaleRangeD1Ev=0x08557954 _ZN14CMapDrawParamsC1Efiii=0x08d33a30 _ZN14CMapDrawParamsD1Ev=0x08558404 _ZN12COpenGLValueC1Ei=0x08d0d4ca _ZN18CMapRendererParamsC1EiiifiiRK14CMapScaleRangeiiiiiiiiiiiiiiiiii=0x08d33018 _ZN18CMapRendererParamsD1Ev=0x08557964 _ZN8CMapViewC1ERK8CMapSizefPKcP12CMapRendererP10CMapWindowS4_RK14CMapDrawParamsi=0x08d37420 */
#define CHBSTRING_CAPACITY_CTOR
#include "CMapConfiguratorQNX.h"
#include "CHBString.h"
#include "CHBTrace.h"

extern const CHBTraceInfo traceCreateMapView __asm__("d_09ce0214");
extern const CHBTraceInfo traceInitRenderer __asm__("d_09ce0220");
extern const char s_mainMap[] __asm__("s_0955bd0c");
extern const char s_mapDrawTask[] __asm__("s_0955bd14");
extern const char s_unableToCreateView[] __asm__("s_0955bd20");
extern const char s_initHighRenderer[] __asm__("s_0955bc38");
extern const char s_textureInternalFormat[] __asm__("s_0955bc4c");
extern const char s_textureColorDepth[] __asm__("s_0955bc64");
extern const char s_keepGraphicMem[] __asm__("s_0955bc78");
extern const char s_keepEglPixmapSurfaces[] __asm__("s_0955bc88");
extern const char s_initBasicRenderer[] __asm__("s_0955bca0");
extern const char s_openGLFailed[] __asm__("s_0955bcb4");
extern const char s_openGLInitFailed[] __asm__("s_0955bcd0");
extern const char s_file[] __asm__("s_0955bcf0");

void hbAssert(int line, const char *file, const char *text) __asm__("FUN_0807eea8");

enum { GL_RGB = 6407, GL_RGBA = 6408 };

CMapScaleRange::CMapScaleRange(const float &from, const float &to) : m_from(from), m_to(to) {}

void CMapConfiguratorQNX::initRenderer()
{
    int display = 0;
    CHBTrace trace(&traceInitRenderer);
    if (displayInfo().highRenderer == 1) {
        trace.info(s_initHighRenderer);
        m_openGL->set(CHBString(s_textureInternalFormat), COpenGLValue(GL_RGB));
        m_openGL->set(CHBString(s_textureColorDepth), COpenGLValue(16));
        m_openGL->set(CHBString(s_keepGraphicMem), COpenGLValue(1));
        m_openGL->set(CHBString(s_keepEglPixmapSurfaces), COpenGLValue(1));
        CMapRendererParams params(400, 0x1000000, 516, 0.0f, display, 0, CMapScaleRange(0.5f, 0.8f), 1, 1, 1, 0, 1, 1, 0, 0,
                                  0x800000, 0x100000, 0x100000, 1, 0, 2048, 1, 0, 60, 0);
        createRenderer(params);
    } else if (displayInfo().basicRenderer == 1) {
        trace.info(s_initBasicRenderer);
        m_openGL->set(CHBString(s_textureInternalFormat), COpenGLValue(GL_RGBA));
        CMapRendererParams params(50, 0x1000000, 3, 0.0f, display, 0, CMapScaleRange(0.5f, 0.8f), 1, 1, 1, 1, 0, 0, 0, 0, 0,
                                  0x100000, 0x100000, 0, 0, 2048, 1, 0, 15, 1);
        createRenderer(params);
    } else {
        trace.error(s_openGLFailed);
        CHBString message(256u);
        message.format(s_openGLInitFailed);
        hbAssert(162, s_file, message.c_str());
    }
}

CMapPerspectiveTable *CMapConfiguratorQNX::createPerspectiveTable()
{
    CMapPerspectiveTable *table = new CMapPerspectiveTable;
    table->add(1822, CMapPerspective(30.0f, 70.0f, 100.0f, 1000.0f, 50.0f));
    table->add(3036, CMapPerspective(30.0f, 66.0f, 100.0f, 1000.0f, 50.0f));
    table->add(4554, CMapPerspective(30.0f, 62.0f, 100.0f, 1000.0f, 50.0f));
    table->add(6072, CMapPerspective(30.0f, 61.0f, 100.0f, 1000.0f, 50.0f));
    table->add(12145, CMapPerspective(30.0f, 60.0f, 100.0f, 1000.0f, 50.0f));
    table->add(18218, CMapPerspective(30.0f, 59.0f, 100.0f, 1000.0f, 50.0f));
    table->add(30364, CMapPerspective(30.0f, 58.0f, 100.0f, 1000.0f, 50.0f));
    table->add(45546, CMapPerspective(30.0f, 58.0f, 100.0f, 1000.0f, 50.0f));
    table->add(60728, CMapPerspective(30.0f, 58.0f, 100.0f, 1000.0f, 27.0f));
    table->add(72875, CMapPerspective(30.0f, 58.0f, 100.0f, 1000.0f, 26.0f));
    table->add(91093, CMapPerspective(30.0f, 58.0f, 100.0f, 1000.0f, 25.0f));
    table->add(103239, CMapPerspective(30.0f, 58.0f, 100.0f, 1000.0f, 24.0f));
    table->add(121457, CMapPerspective(30.0f, 58.0f, 100.0f, 1000.0f, 23.0f));
    table->add(151822, CMapPerspective(30.0f, 58.0f, 100.0f, 1000.0f, 22.0f));
    table->add(182186, CMapPerspective(30.0f, 58.0f, 100.0f, 1000.0f, 21.0f));
    table->add(212550, CMapPerspective(30.0f, 58.0f, 100.0f, 1000.0f, 20.0f));
    table->add(242915, CMapPerspective(30.0f, 58.0f, 100.0f, 1000.0f, 19.0f));
    table->add(273279, CMapPerspective(30.0f, 57.0f, 100.0f, 1000.0f, 18.0f));
    table->add(303644, CMapPerspective(30.0f, 56.0f, 100.0f, 1000.0f, 17.0f));
    table->add(364373, CMapPerspective(30.0f, 56.0f, 100.0f, 1000.0f, 16.0f));
    table->add(425101, CMapPerspective(30.0f, 56.0f, 100.0f, 1000.0f, 15.0f));
    table->add(485830, CMapPerspective(30.0f, 55.0f, 100.0f, 1000.0f, 14.0f));
    table->add(546559, CMapPerspective(30.0f, 55.0f, 100.0f, 1000.0f, 13.0f));
    table->add(607288, CMapPerspective(30.0f, 55.0f, 100.0f, 1000.0f, 12.0f));
    table->add(910932, CMapPerspective(30.0f, 54.0f, 100.0f, 950.0f, 11.0f));
    table->add(1214576, CMapPerspective(30.0f, 53.0f, 100.0f, 900.0f, 10.0f));
    table->add(1518221, CMapPerspective(30.0f, 52.0f, 100.0f, 850.0f, 9.0f));
    table->add(1821865, CMapPerspective(30.0f, 50.0f, 100.0f, 800.0f, 8.0f));
    table->add(2429153, CMapPerspective(30.0f, 45.0f, 100.0f, 750.0f, 7.0f));
    table->add(3036442, CMapPerspective(30.0f, 42.0f, 100.0f, 750.0f, 6.0f));
    table->add(3643730, CMapPerspective(30.0f, 37.0f, 100.0f, 750.0f, 5.0f));
    table->add(4251019, CMapPerspective(30.0f, 32.0f, 100.0f, 750.0f, 4.0f));
    table->add(5465596, CMapPerspective(30.0f, 27.0f, 100.0f, 750.0f, 3.0f));
    table->add(6072884, CMapPerspective(30.0f, 25.0f, 100.0f, 750.0f, 2.0f));
    table->add(30364423, CMapPerspective(30.0f, 24.0f, 100.0f, 750.0f, 1.0f));
    return table;
}

CMapView *CMapConfiguratorQNX::createMapView(CMapWindow *window)
{
    CHBTrace trace(&traceCreateMapView);
    const DisplayInfo &info = displayInfo();
    int width = info.width;
    int height = info.height;
    initRenderer();
    if (m_renderer) {
        CMapDrawParams params(0.3f, 0, 100, 1);
        params.m_enabled = 1;
        CMapSize size(width, height);
        return new CMapView(size, 0.152f, s_mapDrawTask, m_renderer, window, s_mainMap, params, 19);
    }
    trace.error(s_unableToCreateView);
    return 0;
}
