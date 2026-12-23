/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN20SG3DTextureTransformC1ERKS_=0x092f731c */
struct SG3DTextureTransform {
    SG3DTextureTransform(const SG3DTextureTransform &other);

    float m_offsetX;
    float m_offsetY;
    float m_scaleX;
    float m_scaleY;
};

SG3DTextureTransform::SG3DTextureTransform(const SG3DTextureTransform &other)
    : m_offsetX(other.m_offsetX), m_offsetY(other.m_offsetY), m_scaleX(other.m_scaleX), m_scaleY(other.m_scaleY)
{
}
