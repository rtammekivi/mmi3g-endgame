/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN7CGColorC1Ev=0x08cf92cc __movstrSI12_i4=0x0804d180 */
#include "CHBTrace.h"
#include "CG3DGLModel.h"

extern const CHBTraceInfo traceFillPart __asm__("d_09d89004");
extern const char textColor[] __asm__("s_09a02164");
extern const char textPosition[] __asm__("s_09a02180");
extern const char textNormal[] __asm__("s_09a0219c");
extern const char textMaterials[] __asm__("s_09a021bc");

void CG3DGLModel::fillPart(SGGLModelPart &part, const CHBList<int> &indices, const CHBList<SGModelVector> &positions, const CHBList<SGModelVector> &normals,
                           const CHBList<UInt8> &colors, const CHBList<UInt8> &alphas, const SGModelColor &color)
{
    CHBTrace trace(&traceFillPart);
    SGGLModelVertex vertex;
    part.m_isUniform = 1;
    if (normals.m_count)
        part.m_hasNormals = 1;
    if (alphas.m_count)
        part.m_isTransparent = 1;
    if (color.m_alpha != 255)
        part.m_isTransparent = 1;
    CGColor first;
    if (colors.m_count) {
        if (alphas.m_count) {
            first.assign(colors[2], colors[1], colors[0], alphas[0]);
        } else {
            UInt8 red = colors[2];
            UInt8 green = colors[1];
            UInt8 blue = colors[0];
            first.setComponents(red, green, blue, 255);
        }
    }
    trace.info(textColor, first.red(), first.green(), first.blue(), first.alpha());
    for (int i = 0; i < indices.m_count; i++) {
        vertex.m_position = positions[indices[i]];
        vertex.m_normal = normals[i];
        trace.info(textPosition, i % 3, vertex.m_position.x(), vertex.m_position.y(), vertex.m_position.z());
        trace.info(textNormal, i % 3, vertex.m_normal.x(), vertex.m_normal.y(), vertex.m_normal.z());
        if (colors.m_count) {
            if (alphas.m_count)
                vertex.m_color.assign(colors[i * 3 + 2], colors[i * 3 + 1], colors[i * 3], alphas[i]);
            else
                vertex.m_color.assign(colors[i * 3 + 2], colors[i * 3 + 1], colors[i * 3], 255);
            if (vertex.m_color.m_value != first.m_value) {
                trace.info(textMaterials);
                part.m_isUniform = 0;
            }
        } else {
            vertex.m_color.assign(color.m_red, color.m_green, color.m_blue, color.m_alpha);
        }
        part.m_vertices.insert(part.m_vertices.m_count, 1, &vertex);
    }
}
