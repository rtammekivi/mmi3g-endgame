/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN19CGSceneryBufferPartC1Ev=0x0936a3ac _ZN19CGSceneryBufferPartC1Eiii=0x0936a3c2 _ZN7CHBListI19CGSceneryBufferPartE6resizeEiRKS0_=0x0936a990 _ZN7CHBListI19CGSceneryBufferPartE7reserveEi=0x0936a664 _ZN7CHBListI19CGSceneryBufferPartE6insertEiiPKS0_=0x0936aa0c _ZN7CHBListI13CGSceneryMeshEixEi=0x0936a8ac _ZN7CHBListI15CGSceneryNormalEixEi=0x0936a8e8 _ZN7CHBListI15CGSceneryVertexEixEi=0x0936a920 _ZN7CHBListI26CGSceneryTextureCoordinateEixEi=0x0936a958 _ZN7CHBListI15CGSceneryNormalE4swapERS1_=0x0936a730 _ZN7CHBListI26CGSceneryTextureCoordinateE4swapERS1_=0x0936a75c _ZN7CHBListI15CGSceneryVertexE4swapERS1_=0x0936a788 _ZN7CHBListI15CGSceneryNormalEC1Ev=0x0936a704 _ZN7CHBListI15CGSceneryNormalED1Ev=0x0936a45c _ZN7CHBListI15CGSceneryVertexEC1Ev=0x0936a71a _ZN7CHBListI15CGSceneryVertexED1Ev=0x0936a4ac _ZN7CHBListI26CGSceneryTextureCoordinateEC1Ev=0x0936a3f8 _ZN7CHBListI26CGSceneryTextureCoordinateED1Ev=0x0936a484 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#define CHBLIST_CTOR_OUT_OF_LINE
#include "CGSceneryTileVbo.h"
#include "CGVertexBufferManager.h"
#include "CHBTrace.h"

typedef void (*GLExtension)();

extern GLExtension glGenBuffersOES __asm__("d_09a5af68");
extern GLExtension glBindBufferOES __asm__("d_09a5af78");
extern GLExtension glBufferDataOES __asm__("d_09a5af74");
extern GLExtension glBufferSubDataOES __asm__("d_09a5af70");

extern const CHBTraceInfo loadTraceInfo __asm__("d_09d8c42c");
extern const char fileName[] __asm__("s_09a183d0");
extern const char noExtension[] __asm__("s_09a18410");
extern const char isUploaded[] __asm__("s_09a1842c");
extern const char initializing[] __asm__("s_09a18458");
extern const char arrayOffset[] __asm__("s_09a18470");
extern const char notAllocated[] __asm__("s_09a18488");
extern const char emptyTile[] __asm__("s_09a184b0");

void hbAssertMessage(int line, const char *file, const char *message) __asm__("FUN_0807eea8");

extern template class CHBList<CGSceneryNormal>;
extern template class CHBList<CGSceneryTextureCoordinate>;
extern template class CHBList<CGSceneryVertex>;
extern template class CHBList<CGSceneryMesh>;
extern template class CHBList<CGSceneryBufferPart>;

int CGSceneryTileVbo::load(CGVertexBufferManager *manager)
{
    CHBTrace trace(&loadTraceInfo);
    int isLoaded = 0;
    if (!glGenBuffersOES || !glBindBufferOES || !glBufferDataOES || !glBufferSubDataOES) {
        hbAssertMessage(81, fileName, noExtension);
    } else if (m_buffer) {
        hbAssertMessage(82, fileName, isUploaded);
    } else {
        int i;
        m_parts.removeAll();
        m_parts.reserve(m_meshes.m_count);
        int size = 0;
        for (i = 0; i < m_meshes.m_count; i++) {
            const CGSceneryMesh &mesh = m_meshes[i];
            int meshSize = mesh.m_normals.count() * sizeof(CGSceneryNormal);
            meshSize += mesh.m_vertices.count() * sizeof(CGSceneryVertex);
            meshSize += mesh.m_textureCoordinates.count() * sizeof(CGSceneryTextureCoordinate);
            m_parts.append(CGSceneryBufferPart(size, meshSize, mesh.m_normals.count()));
            size += meshSize;
        }
        if (size > 0) {
            m_buffer = manager->allocate(size);
            if (m_buffer) {
                trace.info(initializing, m_buffer);
                int offset = 0;
                isLoaded = 1;
                for (i = 0; i < m_meshes.m_count; i++) {
                    CGSceneryMesh &mesh = const_cast<CGSceneryMesh &>(m_meshes[i]);
                    int listSize;
                    if (mesh.m_normals.count()) {
                        listSize = mesh.m_normals.count() * sizeof(CGSceneryNormal);
                        trace.info(arrayOffset, i, offset);
                        manager->upload(offset, listSize, &mesh.m_normals[0]);
                        offset += listSize;
                    }
                    if (mesh.m_vertices.count()) {
                        listSize = mesh.m_vertices.count() * sizeof(CGSceneryVertex);
                        manager->upload(offset, listSize, &mesh.m_vertices[0]);
                        offset += listSize;
                    }
                    if (mesh.m_textureCoordinates.count() > 0) {
                        listSize = mesh.m_textureCoordinates.count() * sizeof(CGSceneryTextureCoordinate);
                        manager->upload(offset, listSize, &mesh.m_textureCoordinates[0]);
                        offset += listSize;
                    }
                    CHBList<CGSceneryNormal> normals;
                    CHBList<CGSceneryTextureCoordinate> textureCoordinates;
                    CHBList<CGSceneryVertex> vertices;
                    mesh.m_normals.swap(normals);
                    mesh.m_textureCoordinates.swap(textureCoordinates);
                    mesh.m_vertices.swap(vertices);
                }
                manager->unbind();
            } else {
                trace.warning(notAllocated, size);
            }
        } else {
            trace.warning(emptyTile);
            isLoaded = 1;
        }
    }
    return isLoaded;
}
