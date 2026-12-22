/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager -Isrc/MMI3GApplication/hydra -Isrc/MMI3GApplication/mapviewer */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN11CScreenRectC1Ev=0x080bbd60 _ZN11CScreenRectC1ERK12CScreenPointRK11CScreenSize=0x080bc2a0 _ZN7CGColorC1Ei=0x08cf939e _ZN7CGColorC1Effff=0x08cf9324 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 */
#define CHBSTRING_INLINE_COMPARE_ASSIGN
#include "CGMapJVRenderer.h"
#include "CHBTrace.h"

class CGGMemTracker {
public:
    void begin(const CHBString &owner) __asm__("FUN_08cf74ac");
    void end() __asm__("FUN_08cf67f4");
};

enum { ColorBuffer = 0x4000 };

void glClearColor(float red, float green, float blue, float alpha) __asm__("FUN_0804b970");
void glClear(unsigned buffers) __asm__("FUN_0804c47c");
void glFlush() __asm__("FUN_080498d8");
void drawText(const CHBString &text, const CGMapJVOverlay *overlay, const CGMapFont *font, CGLContext &context,
              const CScreenSize &size, int alignment) __asm__("FUN_08cf982c");

extern CGGMemTracker memoryTracker __asm__("d_09d0b444");
class CGMemoryScope {
public:
    CGMemoryScope(const char *owner) { memoryTracker.begin(CHBString(owner)); }
    ~CGMemoryScope() { memoryTracker.end(); }
};

extern const CScreenPoint nullScreenPoint __asm__("d_09a6c514");
extern const CHBTraceInfo traceClear __asm__("d_09a6c54c");
extern const char s_owner[] __asm__("s_093e0e40");
extern const char s_empty[] __asm__("s_093e0dd0");
extern const char s_maneuverId[] __asm__("s_093e0dd4");

void CGMapJVRenderer::clear(const CGMapSurface &surface)
{
    CHBTrace trace(&traceClear);
    CGMemoryScope memory(s_owner);
    selectConfiguration(0);
    m_context.setSurface(m_size, surface);
    m_context.activate();
    m_frameBuffer.begin();
    m_context.prepare(m_size);
    CScreenRect rect(CScreenPoint(0, 0), m_size);
    m_context.setViewport(m_size, rect);
    m_context.fill(m_size, rect, CGColor(0.0f, 0.0f, 0.0f, 1.0f));
    m_context.clear(CScreenRect(CScreenPoint(0, 0), m_size), 0, m_size);
    glFlush();
    m_context.deactivate();
    m_context.swap(m_size);
    m_frameBuffer.end();
}

void CGMapJVRenderer::drawManeuverId(const CGMapSurface &surface)
{
    selectConfiguration(0);
    m_context.setSurface(m_size, surface);
    m_context.activate();
    m_frameBuffer.begin();
    m_context.prepare(m_size);
    m_context.clear(CScreenRect(CScreenPoint(0, 0), m_size), 255, m_size);
    glClearColor(0.0f, 0.0f, 0.0f, 0.0f);
    glClear(ColorBuffer);
    glFlush();
    m_context.setViewport(m_size, CScreenRect(nullScreenPoint, m_size));
    CHBString text(s_empty);
    CGMapJVOverlay overlay;
    overlay.m_rect = CScreenRect(CScreenPoint(10, 10), CScreenSize(200, 20));
    overlay.m_configuration = 0;
    overlay.m_color = -1;
    overlay.m_isColorSet = 0;
    overlay.m_fontSize = 48;
    text.format(s_maneuverId, m_tileId);
    drawText(text, &overlay, m_styles.font(overlay.m_configuration), m_context, m_size, 0);
    overlay.m_rect.m_position = overlay.m_rect.m_position + CScreenPoint(0, 20);
    glFlush();
    m_context.deactivate();
    m_context.swap(m_size);
    m_frameBuffer.end();
}
