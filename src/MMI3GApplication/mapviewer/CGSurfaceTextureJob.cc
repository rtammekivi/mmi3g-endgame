/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: memset=0x0804b7cc __fpscr_values=0x09a61230 */
#include "CGGRDrawContext.h"
#include "CGSurfaceTextureJob.h"

extern "C" void *memset(void *data, int value, unsigned size);
void toMatrix(const CGGRTransform *transform, float *matrix) __asm__("FUN_09259994");
void setTextureEnvironment(int target, int name, int value) __asm__("FUN_08cf92a4");
void glBindTexture(int target, unsigned texture) __asm__("FUN_0804c1a4");
void glTexCoordPointer(int size, int type, int stride, const void *pointer) __asm__("FUN_08048c44");
void glVertexPointer(int size, int type, int stride, const void *pointer) __asm__("FUN_0804b5b8");
void glDrawArrays(int mode, int first, int count) __asm__("FUN_08049e50");
void glEnable(int capability) __asm__("FUN_0804c1f8");
void glDisable(int capability) __asm__("FUN_08049ff4");
void glEnableClientState(int array) __asm__("FUN_080499d4");
void glDisableClientState(int array) __asm__("FUN_0804c658");

enum {
    GL_TRIANGLE_STRIP = 5,
    GL_TEXTURE_2D = 0xde1,
    GL_FLOAT = 0x1406,
    GL_MODELVIEW = 0x1700,
    GL_TEXTURE = 0x1702,
    GL_REPLACE = 0x1e01,
    GL_TEXTURE_ENV_MODE = 0x2200,
    GL_TEXTURE_ENV = 0x2300,
    GL_TEXTURE_COORD_ARRAY = 0x8078
};

void CGSurfaceTexturePrimitive::draw()
{
    float vertices[4][2] = {};
    vertices[0][0] = m_area.m_corner.m_x;
    vertices[0][1] = m_area.m_corner.m_y;
    vertices[1][0] = m_area.m_corner.m_x + m_area.m_size.m_x;
    vertices[1][1] = m_area.m_corner.m_y;
    vertices[2][0] = m_area.m_corner.m_x;
    vertices[2][1] = m_area.m_corner.m_y + m_area.m_size.m_y;
    vertices[3][0] = m_area.m_corner.m_x + m_area.m_size.m_x;
    vertices[3][1] = m_area.m_corner.m_y + m_area.m_size.m_y;
    float coordinates[4][2] = {};
    coordinates[0][0] = m_textureArea.m_corner.m_x;
    coordinates[0][1] = m_textureArea.m_corner.m_y;
    coordinates[1][0] = m_textureArea.m_corner.m_x + m_textureArea.m_size.m_x;
    coordinates[1][1] = m_textureArea.m_corner.m_y;
    coordinates[2][0] = m_textureArea.m_corner.m_x;
    coordinates[2][1] = m_textureArea.m_corner.m_y + m_textureArea.m_size.m_y;
    coordinates[3][0] = m_textureArea.m_corner.m_x + m_textureArea.m_size.m_x;
    coordinates[3][1] = m_textureArea.m_corner.m_y + m_textureArea.m_size.m_y;
    glBindTexture(GL_TEXTURE_2D, m_texture);
    glTexCoordPointer(2, GL_FLOAT, 0, coordinates);
    glVertexPointer(2, GL_FLOAT, 0, vertices);
    glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);
}

int CGSurfaceTextureJob::render(SGGRDrawContext &context)
{
    CGGRGraphics *graphics = context.graphics();
    context.m_device->m_mutex.lock();
    graphics->setClipping(1);
    graphics->setMatrixMode(GL_TEXTURE);
    graphics->pushMatrix();
    graphics->loadIdentity();
    graphics->setMatrixMode(GL_MODELVIEW);
    graphics->pushMatrix();
    float matrix[16];
    toMatrix(context.m_view, matrix);
    graphics->multMatrix(matrix);
    graphics->scale(0.0072f, 1.0f / 90.0f, 1);
    glEnableClientState(GL_TEXTURE_COORD_ARRAY);
    glEnable(GL_TEXTURE_2D);
    setTextureEnvironment(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_REPLACE);
    CGSurfaceTexturePrimitive *next;
    for (CGSurfaceTexturePrimitive *primitive = m_first; primitive; primitive = next) {
        primitive->draw();
        next = primitive->next();
    }
    glDisableClientState(GL_TEXTURE_COORD_ARRAY);
    glDisable(GL_TEXTURE_2D);
    graphics->setMatrixMode(GL_TEXTURE);
    graphics->popMatrix();
    graphics->setMatrixMode(GL_MODELVIEW);
    graphics->popMatrix();
    graphics->setClipping(0);
    context.m_device->m_mutex.unlock();
    return 1;
}
