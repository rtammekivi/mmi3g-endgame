/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __fpscr_values=0x09a61230 _ZN17CGCityCoordinatesC1Ev=0x081231d0 _ZN17CGCityCoordinatesD1Ev=0x08111b1c _ZNK7CHBListI17CGSceneryBuildingEixEi=0x093633b4 _ZNK7CHBListI16CGSceneryOutlineEixEi=0x09363644 _ZNK7CHBListI20CGSceneryScreenPointEixEi=0x0936367c */
#include "CGCityModelRendererBase.h"

enum {
    GL_TRIANGLE_STRIP = 5,
    GL_FLOAT = 0x1406,
};

extern "C" {
void glPushMatrix() __asm__("FUN_0804c0a8");
void glPopMatrix() __asm__("FUN_0804b564");
void glTranslatef(float x, float y, float z) __asm__("FUN_0804cd58");
void glScalef(float x, float y, float z) __asm__("FUN_0804c968");
void glVertexPointer(int size, unsigned type, int stride, const void *pointer) __asm__("FUN_0804b5b8");
void glDrawArrays(unsigned mode, int first, int count) __asm__("FUN_08049e50");
}

class CGCityCoordinates {
public:
    CGCityCoordinates();
    ~CGCityCoordinates();
    int count() const { return m_count; }
    void clear() { resize(0, 0.0f); }
    void append(const float &value) { insert(m_count, 1, &value); }
    void resize(int count, const float &value) __asm__("FUN_0855f058");
    void reserve(int capacity) __asm__("FUN_0816950c");
    void insert(int index, int count, const float *values) __asm__("FUN_08120f3c");
    float &operator[](int index) __asm__("FUN_081139e0");

private:
    int m_count;
    int m_capacity;
    float *m_data;
    float m_default;
};

void CGCityModelRendererBase::drawSides(const CGSceneryScreenPoint &direction)
{
    CGCityModelLock lock(&m_semaphore);
    glPushMatrix();
    const CGCityOrigin &origin = m_origin;
    glTranslatef(origin.m_x, origin.m_y, 0);
    glScalef(m_scale.x(), m_scale.y(), m_scale.z());
    float bottom = -500.0f;
    CGCityCoordinates vertices;
    for (int i = 0; i < tileCount(); i++) {
        const CGSceneryTile &tile = static_cast<const CGCityModelRendererBase *>(this)->tile(i);
        if (!tile.hasSides())
            continue;
        const CGSceneryBuildings &buildings = tile.buildings();
        for (int j = 0; j < buildings.count(); j++) {
            const CGSceneryBuilding &building = buildings[j];
            if (building.m_object.m_alpha > 0) {
                glPushMatrix();
                glTranslatef(building.m_object.m_0[0], building.m_object.m_0[1],
                             building.m_object.m_0[2] + building.m_object.m_elevation);
                for (int k = 0; k < building.m_outlines.count(); k++) {
                    const CGSceneryOutline &outline = building.m_outlines[k];
                    CGSceneryScreenPoint offset(direction.x() * outline.m_height, direction.y() * outline.m_height);
                    if (outline.m_points.count()) {
                        vertices.clear();
                        vertices.reserve(outline.m_points.count() * 6 + 6);
                        const CGSceneryScreenPoint &first = outline.m_points[0];
                        const CGSceneryScreenPoint &last = outline.m_points[outline.m_points.count() - 1];
                        CGSceneryScreenPoint edge = last - first;
                        if (direction.m_y * edge.m_x - direction.m_x * edge.m_y > 0) {
                            vertices.append(first.x());
                            vertices.append(first.y());
                            vertices.append(bottom);
                            for (int m = 0; m < outline.m_points.count();) {
                                const CGSceneryScreenPoint &point = outline.m_points[m++];
                                vertices.append(point.x());
                                vertices.append(point.y());
                                vertices.append(outline.m_height);
                                vertices.append(point.x() + offset.x());
                                vertices.append(point.y() + offset.y());
                                vertices.append(bottom);
                            }
                            vertices.append(last.x());
                            vertices.append(last.y());
                            vertices.append(bottom);
                            glVertexPointer(3, GL_FLOAT, 0, &vertices[0]);
                            glDrawArrays(GL_TRIANGLE_STRIP, 0, vertices.count() / 3);
                        }
                    }
                }
                glPopMatrix();
            }
        }
    }
    glPopMatrix();
}
