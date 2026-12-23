/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-builtin -fno-rerun-cse-after-loop */
/* asmtree-syms: __fpscr_values=0x09a61230 memset=0x0804b7cc acosf=0x0804be78 _Sin=0x080490c0 glBindTexture=0x0804c1a4 glColor4f=0x0804cf18 glDisable=0x08049ff4 glDrawArrays=0x08049e50 glEnable=0x0804c1f8 glMultMatrixf=0x08049ea4 glPopMatrix=0x0804b564 glPushMatrix=0x0804c0a8 glRotatef=0x08049590 glTexCoordPointer=0x08048c44 glTranslatef=0x0804cd58 glVertexPointer=0x0804b5b8 */
#include "CGFaceRenderer.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

extern const char texturedFaceFile[] __asm__("s_09a02390");
extern const float groundPlane[4] __asm__("d_09a5f318");

extern "C" {
void *memset(void *data, int value, unsigned size);
float acosf(float value);
double _Sin(double angle, unsigned quadrant);
void glBindTexture(unsigned target, unsigned texture);
void glColor4f(float red, float green, float blue, float alpha);
void glDisable(unsigned capability);
void glDrawArrays(unsigned mode, int first, int count);
void glEnable(unsigned capability);
void glMultMatrixf(const float *matrix);
void glPopMatrix();
void glPushMatrix();
void glRotatef(float angle, float x, float y, float z);
void glTexCoordPointer(int size, unsigned type, int stride, const void *pointer);
void glTranslatef(float x, float y, float z);
void glVertexPointer(int size, unsigned type, int stride, const void *pointer);
}

inline double sin(double angle) { return _Sin(angle, 0); }
inline double cos(double angle) { return _Sin(angle, 1); }

enum { GL_TRIANGLE_STRIP = 5, GL_LINE_STRIP = 3, GL_TEXTURE_2D = 0x0de1, GL_FLOAT = 0x1406 };

static const double degreesPerRadian = 57.295779513082323;

void CGTexturedFace::drawCorners(SGFaceCorners *corners, const CGFaceTexture *texture, const SGFacePosition &position, float yaw, float pitch,
                                 int isShadow, int isFlat)
{
    if (!corners)
        return;
    glBindTexture(GL_TEXTURE_2D, texture->texture());
    glTexCoordPointer(2, GL_FLOAT, 0, corners->m_texture);
    glVertexPointer(2, GL_FLOAT, 0, corners->m_position);
    glPushMatrix();
    if (isShadow) {
        float light[4];
        float matrix[16];
        glColor4f(0, 0, 0, m_alpha * 0.5f);
        memset(light, 0, sizeof(light));
        light[2] = 1;
        light[3] = -m_position.m_z;
        shadowMatrix(matrix, groundPlane, light);
        glMultMatrixf(matrix);
    } else {
        float alpha = m_alpha;
        if (m_isKept)
            alpha = 1;
        glColor4f(1, 1, 1, alpha);
    }
    float height = 0;
    if (!isFlat)
        height = m_scale * m_height;
    glTranslatef(position.x(), position.y(), position.z() + height);
    if (m_isDirected) {
        float heading;
        if (m_directionY < 0)
            heading = 360 - acosf(m_directionX) * 57.2957764f;
        else
            heading = acosf(m_directionX) * 57.2957764f;
        if (yaw < 0)
            yaw += 360;
        if (yaw < 0)
            hbAssertFailed(273, texturedFaceFile);
        if (yaw > 360)
            hbAssertFailed(274, texturedFaceFile);
        if (heading < 0)
            hbAssertFailed(275, texturedFaceFile);
        if (heading > 360)
            hbAssertFailed(276, texturedFaceFile);
        SGFacePosition view(-sin(yaw / degreesPerRadian) * sin(pitch / degreesPerRadian),
                            cos(yaw / degreesPerRadian) * sin(pitch / degreesPerRadian), cos(pitch / degreesPerRadian));
        SGFacePosition normal = view.cross(SGFacePosition(m_directionX, m_directionY, 0));
        normal.normalize();
        float tilt = acosf(normal.m_z) * degreesPerRadian - 90.0;
        if (tilt < 0) {
            tilt = -tilt;
            heading += 180;
        }
        glRotatef(heading, 0, 0, 1);
        glRotatef(tilt, 1, 0, 0);
    } else {
        glRotatef(yaw, 0, 0, 1);
        glRotatef(pitch, 1, 0, 0);
    }
    glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);
    if (m_isKept) {
        if (!isShadow && m_alpha < 1) {
            corners->m_position[4] = 0;
            corners->m_position[5] = -m_scale * m_height;
            glVertexPointer(2, GL_FLOAT, 0, &corners->m_position[2]);
            glDisable(GL_TEXTURE_2D);
            glColor4f(1, 0, 0, 1 - m_alpha);
            glDrawArrays(GL_LINE_STRIP, 0, 3);
            glEnable(GL_TEXTURE_2D);
        }
    }
    glPopMatrix();
}
