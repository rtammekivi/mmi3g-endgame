/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN9CG3DModelD1Ev=0x092a9d44 _ZN16CGModelImageListD1Ev=0x092a0054 _ZN15CGModelPartListD1Ev=0x092a967c _ZN18CGModelTextureListD1Ev=0x080728e0 */
class CGModelTexture;

class CGModelTextureCache {
public:
    void release(CGModelTexture *texture) __asm__("FUN_093c4658");
};

class CGModelTextureList {
public:
    ~CGModelTextureList();
    int count() const { return m_count; }
    CGModelTexture *&operator[](int index) __asm__("FUN_08073230");
    void resize(int count, CGModelTexture *const &fill) __asm__("FUN_0806de7c");
    void clear() { resize(0, 0); }

private:
    int m_count;
    int m_capacity;
    CGModelTexture **m_data;
    CGModelTexture *m_default;
};

class CGModelPartList {
public:
    ~CGModelPartList();

private:
    int m_0[26];
};

class CGModelImageList {
public:
    ~CGModelImageList();

private:
    int m_0[6];
};

class CG3DModel {
public:
    ~CG3DModel();

private:
    void release(CGModelTexture *const &texture) { m_cache->release(texture); }

    CGModelPartList m_parts;
    CGModelImageList m_images;
    CGModelTextureList m_textures;
    CGModelTextureList m_shadows;
    CGModelTextureCache *m_cache;
};

CG3DModel::~CG3DModel()
{
    if (m_cache) {
        for (int i = 0; i < m_textures.count(); i++)
            release(m_textures[i]);
        m_textures.clear();
        for (int i = 0; i < m_shadows.count(); i++)
            release(m_shadows[i]);
        m_shadows.clear();
    }
}
