/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _Znaj=0x0807e760 _ZN11CScreenRectC1ERK12CScreenPointRK11CScreenSize=0x080bc2a0 _ZN11CScreenRectC1ERKS_=0x08121ba0 _ZN19CGSceneryRangeEntryC1ERKiRK14CGSceneryRange=0x0936361c _ZN19CGSceneryRangeEntryD1Ev=0x09363636 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZNK13CHBSortedListI19CGSceneryRangeEntry17CHBCompareEntriesIS0_14CHBCompareKeysIiEEE4findERKS0_=0x09366c0c _ZNK7CHBListI13CGSceneryMeshEixEi=0x09362d74 _ZNK7CHBListI14CGSceneryImageEixEi=0x093635e4 _ZNK7CHBListI15CGSceneryBufferEixEi=0x093633ec _ZNK7CHBListI17CGSceneryBuildingEixEi=0x093633b4 _ZNK7CHBListI19CGSceneryRangeEntryEixEi=0x093642dc _ZNK7CHBListI25CGCityTransparentBuildingEixEi=0x09364314 __fpscr_values=0x09a61230 */
#include "CHBTrace.h"
#include "CGCityModelRendererBase.h"

enum {
    GL_LESS = 0x0201,
    GL_LEQUAL = 0x0203,
    GL_ALPHA_TEST = 0x0bc0,
    GL_BLEND = 0x0be2,
    GL_TEXTURE_2D = 0x0de1,
    GL_MODELVIEW = 0x1700,
    GL_NORMAL_ARRAY = 0x8075,
    GL_TEXTURE_COORD_ARRAY = 0x8078
};

extern "C" {
float absolute(float value) __asm__("FUN_08049f68");
float roundDown(float value) __asm__("FUN_0804cde4");
float roundUp(float value) __asm__("FUN_0804c594");
void glPushMatrix() __asm__("FUN_0804c0a8");
void glPopMatrix() __asm__("FUN_0804b564");
void glMatrixMode(int mode) __asm__("FUN_0804a0d4");
void glTranslatef(float x, float y, float z) __asm__("FUN_0804cd58");
void glDrawArrays(unsigned mode, int first, int count) __asm__("FUN_08049e50");
void glEnableClientState(int array) __asm__("FUN_080499d4");
void glDisableClientState(int array) __asm__("FUN_0804c658");
void glEnable(int capability) __asm__("FUN_0804c1f8");
void glDisable(int capability) __asm__("FUN_08049ff4");
void glColorMask(int red, int green, int blue, int alpha) __asm__("FUN_0804a1b4");
void glDepthMask(int isWritten) __asm__("FUN_0804a064");
void glDepthFunc(int function) __asm__("FUN_0804bdd0");
}

extern const CHBTraceInfo traceRenderPlane __asm__("d_09d8c3a4");
extern const CHBTraceInfo traceRenderTransparentBuildings __asm__("d_09d8c398");
extern const char textRenderingPlane[] __asm__("s_09a17b30");
extern const char textRenderingArray[] __asm__("s_09a17b5c");
extern const char textElement[] __asm__("s_09a17b70");
extern const char textTransparentBuildings[] __asm__("s_09a17b90");

inline const CGCityMaterialColors &colors(const CGSceneryMesh &mesh)
{
    return reinterpret_cast<const CGCityMaterialColors &>(mesh.m_material);
}

void CGCityModelRendererBase::renderPlane(const CScreenRect &area, const CScreenPoint &transition)
{
    CHBTrace trace(&traceRenderPlane);
    CGCityModelLock lock(&m_semaphore);
    trace.info(textRenderingPlane, transition.m_x, transition.m_y);
    resetState();
    glEnableClientState(GL_NORMAL_ARRAY);
    for (int i = 0; i < tileCount(); i++) {
        const CGSceneryTile &tile = static_cast<const CGCityModelRendererBase *>(this)->tile(i);
        const CGSceneryBox &box = tile.box();
        CScreenPoint topLeft(static_cast<int>(roundDown(box.m_minimum[0])), static_cast<int>(roundDown(box.m_minimum[1])));
        CScreenPoint bottomRight(static_cast<int>(roundUp(box.m_maximum[0])), static_cast<int>(roundUp(box.m_maximum[1])));
        CScreenRect bounds(topLeft, CScreenSize(bottomRight.x() - topLeft.x(), bottomRight.y() - topLeft.y()));
        CScreenRect visible(area);
        visible.clip(bounds);
        if (visible.isEmpty() <= 0) {
            const CGSceneryImages &images = tile.images();
            bindBuffer(i);
            for (int j = 0; j < tile.meshes().count(); j++) {
                const CGSceneryMesh &mesh = tile.meshes()[j];
                if (mesh.m_material.m_pass == 2) {
                    trace.info(textRenderingArray, j);
                    setVertexPointer(i, j);
                    setNormalPointer(i, j);
                    activateTexture(i, j, 1);
                    setLandUseMaterial(colors(mesh), mesh.m_material.m_landUse);
                    for (int k = 0; k < mesh.m_ranges.count(); k++) {
                        const CGSceneryImage &image = images[mesh.m_ranges.at(k).m_key];
                        CScreenRect part = image.m_area.intersect(bounds);
                        if (part.isEmpty() <= 0) {
                            trace.info(textElement, k, image.x(), image.y());
                            glPushMatrix();
                            glTranslatef(static_cast<float>(image.x()) + transition.x(),
                                         static_cast<float>(image.y()) + transition.y(), 0);
                            const CGSceneryRange &range = mesh.m_ranges.at(k).m_value;
                            glDrawArrays(mesh.m_material.m_mode, range.m_first, range.m_count);
                            glPopMatrix();
                        }
                    }
                }
            }
            unbindBuffer();
        }
    }
    glDisableClientState(GL_NORMAL_ARRAY);
    glDisableClientState(GL_TEXTURE_COORD_ARRAY);
    glDisable(GL_TEXTURE_2D);
    glDisable(GL_ALPHA_TEST);
}

void CGCityModelRendererBase::renderTransparentBuildings()
{
    CHBTrace trace(&traceRenderTransparentBuildings);
    resetState();
    for (int i = m_transparentBuildings.count() - 1; i >= 0; i--) {
        const CGCityTransparentBuilding &transparent = m_transparentBuildings.at(i);
        const CGSceneryTile &tile = static_cast<const CGCityModelRendererBase *>(this)->tile(transparent.m_tile);
        trace.info(textTransparentBuildings, transparent.m_tile);
        float alpha = tile.buildings()[transparent.m_building].m_object.m_alpha;
        glPushMatrix();
        glTranslatef(tile.origin().x(), tile.origin().y(), tile.height());
        float height = tile.height();
        bindBuffer(transparent.m_tile);
        glDisableClientState(GL_NORMAL_ARRAY);
        glColorMask(0, 0, 0, 1);
        glDisable(GL_BLEND);
        int j;
        for (j = 0; j < tile.meshes().count(); j++) {
            const CGSceneryMesh &mesh = tile.meshes()[j];
            const CGSceneryBuilding &building = tile.buildings()[transparent.m_building];
            if (mesh.m_material.m_level == building.m_object.m_level) {
                float offset = building.m_object.m_0[2] + building.m_object.m_elevation - height;
                if (building.m_object.m_box.m_maximum[2] * 0.05f < absolute(offset)) {
                    glTranslatef(0, 0, offset);
                    height += offset;
                }
                activateTexture(transparent.m_tile, j, 1);
                const CGSceneryRangeMap &ranges = mesh.m_ranges;
                int key = transparent.m_building;
                int index = ranges.indexOf(key);
                if (index >= 0 && mesh.m_material.m_pass == 0) {
                    const CGSceneryRange &range = ranges.at(index).m_value;
                    setVertexPointer(transparent.m_tile, j);
                    glDrawArrays(mesh.m_material.m_mode, range.m_first, range.m_count);
                }
            }
        }
        glDepthFunc(GL_LEQUAL);
        glColorMask(1, 1, 1, 1);
        glDepthMask(0);
        glEnable(GL_BLEND);
        glDisable(GL_ALPHA_TEST);
        glEnableClientState(GL_NORMAL_ARRAY);
        for (j = 0; j < tile.meshes().count(); j++) {
            const CGSceneryMesh &mesh = tile.meshes()[j];
            const CGSceneryBuilding &building = tile.buildings()[transparent.m_building];
            if (mesh.m_material.m_level == building.m_object.m_level) {
                float offset = building.m_object.m_0[2] + building.m_object.m_elevation - height;
                if (building.m_object.m_box.m_maximum[2] * 0.05f < absolute(offset)) {
                    glTranslatef(0, 0, offset);
                    height += offset;
                }
                setVertexPointer(transparent.m_tile, j);
                setNormalPointer(transparent.m_tile, j);
                setMaterial(colors(mesh), activateTexture(transparent.m_tile, j, 0), alpha);
                const CGSceneryRangeMap &ranges = mesh.m_ranges;
                int key = transparent.m_building;
                int index = ranges.indexOf(key);
                if (index >= 0 && mesh.m_material.m_pass == 0) {
                    const CGSceneryRange &range = ranges.at(index).m_value;
                    glDrawArrays(mesh.m_material.m_mode, range.m_first, range.m_count);
                }
            }
        }
        glDepthMask(1);
        glDisable(GL_BLEND);
        glDepthFunc(GL_LESS);
        glPopMatrix();
        unbindBuffer();
    }
}

void CGCityModelRendererBase::renderBuilding(unsigned long long id)
{
    CGCityModelLock lock(&m_semaphore);
    resetState();
    glEnableClientState(GL_NORMAL_ARRAY);
    int tileIndex = -1;
    int buildingIndex = -1;
    unsigned level = 0;
    for (int i = 0; i < tileCount(); i++) {
        const CGSceneryTile &tile = static_cast<const CGCityModelRendererBase *>(this)->tile(i);
        for (int j = 0; j < tile.buffers().count(); j++) {
            const CGSceneryBuffer &buffer = tile.buffers()[j];
            if (id == buffer.m_id && level <= buffer.m_level) {
                level = buffer.m_level;
                tileIndex = i;
                buildingIndex = j;
            }
        }
    }
    int isFound = tileIndex >= 0 && buildingIndex >= 0;
    if (isFound) {
        const CGSceneryTile &tile = static_cast<const CGCityModelRendererBase *>(this)->tile(tileIndex);
        const CGSceneryBuffer &buffer = tile.buffers()[buildingIndex];
        int isBound = 0;
        glMatrixMode(GL_MODELVIEW);
        glPushMatrix();
        CGSceneryPoint offset = tile.origin() + buffer.m_box.centre();
        glTranslatef(offset.x(), offset.y(), 0);
        for (int i = 0; i < tile.meshes().count(); i++) {
            const CGSceneryMesh &mesh = tile.meshes()[i];
            int isActive = 0;
            for (int j = 0; j < tile.buildings().count(); j++) {
                if (tile.buildings()[j].m_type == buildingIndex) {
                    const CGSceneryRangeMap &ranges = mesh.m_ranges;
                    int index = ranges.indexOf(j);
                    if (index >= 0) {
                        if (!isBound) {
                            bindBuffer(tileIndex);
                            isBound = 1;
                        }
                        if (!isActive) {
                            setVertexPointer(tileIndex, i);
                            setNormalPointer(tileIndex, i);
                            activateTexture(tileIndex, i, 1);
                            isActive = 1;
                        }
                        const CGSceneryRange &range = ranges.at(index).m_value;
                        glDrawArrays(mesh.m_material.m_mode, range.m_first, range.m_count);
                    }
                }
            }
        }
        glPopMatrix();
    }
    unbindBuffer();
    glDisableClientState(GL_NORMAL_ARRAY);
    glDisableClientState(GL_TEXTURE_COORD_ARRAY);
    glDisable(GL_TEXTURE_2D);
    glDisable(GL_ALPHA_TEST);
}
