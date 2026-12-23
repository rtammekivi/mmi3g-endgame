/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
/* asmtree-syms: _ZN16CGGRVertexLayoutC1ERK16CGGRVertexFormat=0x09320fbc memcpy=0x08049910 */

struct CGGRVertexFormat {
    const CGGRVertexFormat &format() const __asm__("FUN_09320fac");

    int m_0[4];
    int m_hasTexture;
    int m_20;
    int m_hasVertices;
    int m_isTextureShared;
    int m_32[2];
};

struct CGGRVertexLayout : CGGRVertexFormat {
    enum { Texture, Position, Color, Streams };

    CGGRVertexLayout(const CGGRVertexFormat &other);

    int m_streams[Streams];
    int m_first;
    int m_last;
};

CGGRVertexLayout::CGGRVertexLayout(const CGGRVertexFormat &other) : CGGRVertexFormat(other)
{
    const CGGRVertexFormat &current = format();
    if (current.m_hasVertices) {
        if (current.m_hasTexture && !current.m_isTextureShared) {
            m_streams[Texture] = 0;
            m_first = 0;
        } else {
            m_streams[Texture] = -1;
            m_first = 1;
        }
        m_streams[Position] = 1;
        m_streams[Color] = 2;
        m_last = 2;
    } else {
        for (unsigned i = 0; i < Streams; i++)
            m_streams[i] = -1;
        m_first = 0x7fffffff;
        m_last = -0x7fffffff;
    }
}
