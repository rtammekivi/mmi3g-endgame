/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-implicit-templates -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZZN10CGGROpenGL9areaStyleEP13CGGRFillStyleE11defaultFill=0x09d89954 _ZGVZN10CGGROpenGL9areaStyleEP13CGGRFillStyleE11defaultFill=0x09d8989c _ZZN10CGGROpenGL9lineStyleEP13CGGRLineStyleE13defaultStyles=0x09d898ac _ZGVZN10CGGROpenGL9lineStyleEP13CGGRLineStyleE13defaultStyles=0x09d898a4 _ZN13CHBSortedListIP13CGGRFillStyle14CHBCompareKeysIS1_EE12insertSortedERKS1_=0x092d8410 _ZN13CHBSortedListIP13CGGRLineStyle14CHBCompareKeysIS1_EE12insertSortedERKS1_=0x092d81bc _ZN7CHBListIP13CGGRFillStyleE6removeEii=0x092d6088 _ZN7CHBListIP13CGGRLineStyleE6removeEii=0x092d61cc _ZN7CHBListIP9CGGRImageE6removeEii=0x092d729c _ZNK13CHBSortedListIP13CGGRFillStyle14CHBCompareKeysIS1_EE4findERKS1_=0x092d57a8 _ZNK13CHBSortedListIP13CGGRLineStyle14CHBCompareKeysIS1_EE4findERKS1_=0x092d54b8 _ZNK13CHBSortedListIP9CGGRImage14CHBCompareKeysIS1_EE4findERKS1_=0x092d56f8 _Z18pthread_mutex_lockPi=0x0804c770 _Z20pthread_mutex_unlockPi=0x0804bd28 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _Znwj=0x0807e738 atexit=0x0804bfac __tcf_0=0x092d2f5c _ZN15SGMapLineStylesC1Ev=0x09336a00 _ZN13SGGRFillStyleC1Ev=0x0927d3bc _ZN13CGGRFillStyleC1ERK13SGGRFillStyle=0x09321030 _ZN13CGGRLineStyleC1Ev=0x092d2478 _ZN14CGMapLineFlagsD1Ev=0x0926a286 _ZN14CGMapLineRangeD1Ev=0x0926a294 */
#include "CGGROpenGL.h"
#include "CGGRLineStyle.h"

extern const CHBTraceInfo traceLineStyle __asm__("d_09d897a0");
extern const CHBTraceInfo traceAreaStyle __asm__("d_09d89794");
extern const CHBTraceInfo traceRemoveAreaStyle __asm__("d_09d89824");
extern const CHBTraceInfo traceRemoveImage __asm__("d_09d8983c");
extern const CHBTraceInfo traceCreateAreaStyle __asm__("d_09d89830");
extern const char fileCGGROpenGL[] __asm__("d_09a070a0");
extern const char textInvalidate[] __asm__("s_09a072b8");
extern const char textRemoveAreaStyle[] __asm__("s_09a07604");
extern const char textRemoveImage[] __asm__("s_09a076e0");
extern const char textCreateAreaStyle[] __asm__("s_09a07770");


const SGMapLineStyles &CGGROpenGL::lineStyle(CGGRLineStyle *style)
{
    CHBTrace trace(&traceLineStyle);
    CGGRLock lock(m_mutex);
    if (style) {
        if (m_lineStyles.find(style) < 0)
            hbAssertFailed(576, fileCGGROpenGL);
        trace.info(textInvalidate);
        if (m_renderer)
            m_renderer->invalidate();
        return style->styles();
    }
    static SGMapLineStyles defaultStyles;
    return defaultStyles;
}

void CGGROpenGL::setLineStyle(CGGRLineStyle *style, const SGMapLineStyles *styles)
{
    CGGRLock lock(m_mutex);
    if (m_isDrawing)
        hbAssertFailed(537, fileCGGROpenGL);
    if (style) {
        if (m_lineStyles.find(style) < 0)
            hbAssertFailed(540, fileCGGROpenGL);
        if (m_renderer)
            m_renderer->setLineStyle(style, styles);
    }
}

const SGGRFillStyle &CGGROpenGL::areaStyle(CGGRFillStyle *style)
{
    CHBTrace trace(&traceAreaStyle);
    CGGRLock lock(m_mutex);
    if (style) {
        if (m_areaStyles.find(style) < 0)
            hbAssertFailed(655, fileCGGROpenGL);
        trace.info(textInvalidate);
        if (m_renderer)
            m_renderer->invalidate();
        return style->fill();
    }
    static SGGRFillStyle defaultFill;
    return defaultFill;
}

void CGGROpenGL::setAreaStyle(CGGRFillStyle *style, const SGGRFillStyle *fill)
{
    if (style) {
        if (m_areaStyles.find(style) < 0)
            hbAssertFailed(611, fileCGGROpenGL);
        if (fill->m_image && m_images.find(fill->m_image) < 0)
            hbAssertFailed(613, fileCGGROpenGL);
        if (m_renderer)
            m_renderer->setAreaStyle(style, fill);
    }
}

void CGGROpenGL::removeAreaStyle(CGGRFillStyle *style)
{
    CGGRLock lock(m_mutex);
    CHBTrace trace(&traceRemoveAreaStyle);
    trace.info(textRemoveAreaStyle, style);
    if (style) {
        if (m_tile)
            hbAssertFailed(631, fileCGGROpenGL);
        int index = m_areaStyles.find(style);
        if (index < 0)
            hbAssertFailed(635, fileCGGROpenGL);
        m_areaStyles.remove(index, index);
        if (m_renderer)
            m_renderer->removeAreaStyle(style);
    }
}

void CGGROpenGL::removeLineStyle(CGGRLineStyle *style)
{
    CGGRLock lock(m_mutex);
    if (style) {
        if (m_tile)
            hbAssertFailed(555, fileCGGROpenGL);
        int index = m_lineStyles.find(style);
        if (index < 0)
            hbAssertFailed(557, fileCGGROpenGL);
        m_lineStyles.remove(index, index);
        if (m_renderer)
            m_renderer->removeLineStyle(style);
    }
}

void CGGROpenGL::removeImage(CGGRImage *image)
{
    CGGRLock lock(m_mutex);
    CHBTrace trace(&traceRemoveImage);
    if (m_flatRenderer) {
        trace.info(textRemoveImage, image);
        int index = m_images.find(image);
        if (index < 0)
            hbAssertFailed(1335, fileCGGROpenGL);
        m_images.remove(index, index);
        m_flatRenderer->removeImage(image);
    }
}

CGGRLineStyle *CGGROpenGL::createLineStyle(const SGMapLineStyles *styles)
{
    CGGRLock lock(m_mutex);
    CGGRLineStyle *style = new CGGRLineStyle;
    m_lineStyles.insertSorted(style);
    loadLineStyle(style, styles);
    return style;
}

CGGRFillStyle *CGGROpenGL::createAreaStyle(const SGGRFillStyle &fill)
{
    CGGRLock lock(m_mutex);
    CHBTrace trace(&traceCreateAreaStyle);
    if (fill.m_image && m_images.find(fill.m_image) < 0)
        hbAssertFailed(596, fileCGGROpenGL);
    CGGRFillStyle *style = new CGGRFillStyle(fill);
    m_areaStyles.insertSorted(style);
    trace.info(textCreateAreaStyle, style);
    return style;
}
