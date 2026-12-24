/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __fpscr_values=0x09a61230 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN10CGTileAreaC1ERK11CGTilePointS2_=0x080bc2a0 _ZN13CGGRTransformC1Ev=0x08d59844 memset=0x0804b7cc glClear=0x0804c47c glBlendFunc=0x0804d084 glHint=0x08048e90 glDisable=0x08049ff4 glFinish=0x080498d8 glMatrixMode=0x0804a0d4 glLoadIdentity=0x0804b3f8 glColor4f=0x0804cf18 glVertexPointer=0x0804b5b8 glDrawArrays=0x08049e50 ceilf=0x0804c594 */
#include "CGTexTileRenderer.h"
#include "CGGRTransform.h"
#include "CHBTrace.h"

extern "C" {
float ceilf(float value);
void glClear(unsigned mask);
void glBlendFunc(unsigned source, unsigned destination);
void glHint(unsigned target, unsigned mode);
void glDisable(unsigned capability);
void glFinish(void);
void glMatrixMode(unsigned mode);
void glLoadIdentity(void);
void glColor4f(float red, float green, float blue, float alpha);
void glVertexPointer(int size, unsigned type, int stride, const void *pointer);
void glDrawArrays(unsigned mode, int first, int count);
}

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
void toOpenGLMatrix(const CGGRTransform &transform, float *matrix) __asm__("FUN_09259994");
int contextKind(CGOpenGLContext *context) __asm__("FUN_08d0e108");
int isDebugOptionSet(int option) __asm__("FUN_09323290");

extern const CHBTraceInfo traceRenderArea __asm__("d_09d8a660");
extern const char textRendering[] __asm__("s_09a0e530");
extern const char textMatrixRow[] __asm__("s_09a0e574");
extern const char textFilling[] __asm__("s_09a0e588");
extern const char textFillingTile[] __asm__("s_09a0e5b0");
extern const char textFile[] __asm__("s_09a0e334");
extern signed char debugColor __asm__("d_09a5f6fc");

void CGTexTileRenderer::renderArea(const CGTileIndexList &indices, CGTileArea &area, const CGTileVector &pixels,
                                   const int &isCancelled, float zoom, float scale, void *styles, int isPrefetched,
                                   int markers, int tileKind, int isForced)
{
    CHBTrace trace(&traceRenderArea);
    if (indices.count() != 0) {
        lockSurface(&m_surface->m_lock);
        double border = getBorderSize();
        double borderX = m_tileSize.width() * border / m_textureSize * 0.5;
        double borderY = m_tileSize.height() * border / m_textureSize * 0.5;
        trace.info(textRendering, area.left(), area.top(), area.right(), area.bottom(), pixels.x(), pixels.y(), borderX,
                   borderY);
        CGGRTransform transform;
        transform.translate(SGGRPoint(borderX - area.left(), borderY - area.top()));
        transform.stretch(pixels.x(), pixels.y());
        if (trace.isEnabled(8)) {
            float matrix[16];
            toOpenGLMatrix(transform, matrix);
            for (int i = 0; i <= 3; i++)
                trace.info(textMatrixRow, i, matrix[i], matrix[4 + i], matrix[8 + i], matrix[12 + i]);
        }
        CGTileArea viewport(CGTilePoint(0, 0), CGTilePoint((int)ceilf(area.size().width() * pixels.x()) + 1,
                                                           (int)ceilf(area.size().height() * pixels.y()) + 1));
        begin(viewport);
        glClear(0x4000);
        glBlendFunc(0x302, 0x303);
        glHint(0xc52, 0x1102);
        glDisable(0xb71);
        if (!m_contentRenderer)
            hbAssertFailed(989, textFile);
        else
            m_contentRenderer->render(transform, area, m_surface, zoom, scale, isCancelled, styles, markers, tileKind,
                                      isForced);
        if (contextKind(m_context) == 3 || contextKind(m_context) == 0)
            glFinish();
        releaseCurrent(m_context);
        CGOpenGLScope scope;
        begin(CGTileArea(CGTilePoint(0, 0), m_surface->m_size));
        glMatrixMode(0x1702);
        glLoadIdentity();
        glMatrixMode(0x1700);
        if (isDebugOptionSet(1)) {
            debugColor = (debugColor + 1) & 7;
            int red = debugColor >> 2;
            int green = debugColor >> 1 & 1;
            int blue = debugColor & 1;
            trace.info(textFilling, red, green, blue);
            glColor4f(red, green, blue, 1.0f);
        }
        for (int i = 0; i < indices.count() && isCancelled == 0; i++) {
            int index = indices[i];
            int x = (int)((m_tiles[index].m_area.left() - area.left()) * pixels.x() + 0.5f);
            int y = (int)((m_tiles[index].m_area.top() - area.top()) * pixels.y() + 0.5f);
            trace.info(textFillingTile, index, m_tiles[index].m_area.left(), m_tiles[index].m_area.top(), x, y);
            if (isDebugOptionSet(1)) {
                float left = x + 2.0f + 0.5f;
                float top = y + 2.0f + 0.5f;
                float right = x + m_textureSize + 2.0f - 1.5f;
                float bottom = y + m_textureSize + 2.0f - 1.5f;
                float vertices[8] = {left, top, right, top, right, bottom, left, bottom};
                glVertexPointer(2, 0x1406, 0, vertices);
                glDrawArrays(2, 0, 4);
            }
            copyTexImage(m_tiles[index].m_texture, x, y, m_textureSize, m_textureSize);
            m_tiles[index].m_flags.set(isPrefetched ? 12 : 5);
            m_tiles[index].m_flags.reset(isPrefetched ? 17 : 24);
        }
        releaseCurrent(m_context);
        unlockSurface(&m_surface->m_lock);
    }
}
