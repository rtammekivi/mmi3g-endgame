/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: memcpy=0x08049910 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c memcmp=0x0804b44c _ZNK7CHBListI13CGSceneryMeshEixEi=0x09362d74 */
extern "C" int memcmp(const void *a, const void *b, unsigned size);
#include "CHBTrace.h"
#include "CGCityModelRendererBase.h"

enum {
    GL_GEQUAL = 0x0206,
    GL_ALPHA_TEST = 0x0bc0,
    GL_TEXTURE_2D = 0x0de1,
    GL_MODULATE = 0x2100,
    GL_TEXTURE_ENV_MODE = 0x2200,
    GL_TEXTURE_ENV = 0x2300,
    GL_LINEAR = 0x2601,
    GL_TEXTURE_MAG_FILTER = 0x2800,
    GL_TEXTURE_MIN_FILTER = 0x2801,
    GL_TEXTURE_WRAP_S = 0x2802,
    GL_TEXTURE_WRAP_T = 0x2803,
    GL_REPEAT = 0x2901,
    GL_TEXTURE_COORD_ARRAY = 0x8078,
};

extern "C" {
void glEnable(int capability) __asm__("FUN_0804c1f8");
void glDisable(int capability) __asm__("FUN_08049ff4");
void glEnableClientState(int array) __asm__("FUN_080499d4");
void glDisableClientState(int array) __asm__("FUN_0804c658");
void glAlphaFunc(int function, float reference) __asm__("FUN_080494e8");
}
void setTextureEnvironment(int target, int name, int value) __asm__("FUN_08cf92a4");
void setTextureParameter(int target, int name, int value) __asm__("FUN_08cf9290");

extern const CHBTraceInfo traceActivateTexture __asm__("d_09d8c374");
extern const char textBound[] __asm__("s_09a17898");
extern const char textNoTexture[] __asm__("s_09a178c8");

int CGCityModelRendererBase::activateTexture(int index, int array, int isAlphaTested)
{
    CHBTrace trace(&traceActivateTexture);
    int isActive = 0;
    const CGSceneryMaterial &material = tile(index).mesh(array).m_material;
    if (memcmp(&material.m_texture, &m_texture, sizeof(m_texture)) != 0) {
        m_isTextureActive = isActive;
        m_texture = material.m_texture;
        if ((material.m_flags >> 1 & 1) != 0 && m_textures.bind(material.m_texture, &material.m_textureSlot) != 0) {
            m_isTextureActive = 1;
            trace.info(textBound, material.m_texture.m_layer, material.m_texture.m_tile, material.m_texture.m_index,
                       index, array);
            setTextureCoordinatePointer(index, array);
            glEnableClientState(GL_TEXTURE_COORD_ARRAY);
            glEnable(GL_TEXTURE_2D);
            setTextureEnvironment(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_MODULATE);
            setTextureParameter(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
            setTextureParameter(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
            setTextureParameter(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
            setTextureParameter(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
            if (isAlphaTested) {
                glAlphaFunc(GL_GEQUAL, 0.9f);
                glEnable(GL_ALPHA_TEST);
            } else {
                glDisable(GL_ALPHA_TEST);
            }
            isActive = 1;
        } else {
            trace.info(textNoTexture, index, array);
            glDisableClientState(GL_TEXTURE_COORD_ARRAY);
            glDisable(GL_TEXTURE_2D);
            glDisable(GL_ALPHA_TEST);
        }
    } else {
        isActive = m_isTextureActive;
    }
    return isActive;
}
