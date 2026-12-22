/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN17CGSceneryGeometryD1Ev=0x0936d178 _ZN18CGSceneryMaterialsD1Ev=0x0936b1d4 _ZN17CGScenerySurfacesD1Ev=0x0936bb4c _ZN16CGSceneryBuffersD1Ev=0x0936b1fc _ZN15CGSceneryImagesD1Ev=0x0936b224 _ZN13CGSceneryTileD1Ev=0x0936d28c _ZTV13CGSceneryTile=0x09a1850c */
#pragma interface

class CGSceneryGeometry {
public:
    ~CGSceneryGeometry();

private:
    char m_data[164];
};

class CGSceneryMaterials {
public:
    ~CGSceneryMaterials();

private:
    char m_data[48];
};

class CGScenerySurfaces {
public:
    ~CGScenerySurfaces();

private:
    char m_data[140];
};

class CGSceneryBuffers {
public:
    ~CGSceneryBuffers();

private:
    char m_data[104];
};

class CGSceneryImages {
public:
    ~CGSceneryImages();

private:
    char m_data[4];
};

class CGSceneryTile {
public:
    virtual ~CGSceneryTile();

private:
    CGSceneryGeometry m_geometry;
    CGSceneryMaterials m_materials;
    CGScenerySurfaces m_surfaces;
    CGSceneryBuffers m_buffers;
    CGSceneryImages m_images;
};

CGSceneryTile::~CGSceneryTile()
{
}
