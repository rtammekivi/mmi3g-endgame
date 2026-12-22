/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN16CGMapNameElementD2Ev=0x0929fb34 _ZN21CGMapNameTopTargetTMCD1Ev=0x0929908c _ZTV21CGMapNameTopTargetTMC=0x09a00580 _ZN13CGMapNameIconD1Ev=0x0929d8d4 _ZTV13CGMapNameIcon=0x09a00bac */
#pragma interface

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

extern const char fileCGMapNameTopTargetTMC[] __asm__("s_09a005e0");
extern const char fileCGMapNameIcon[] __asm__("s_09a00c24");

class CGMapNameElement {
public:
    virtual ~CGMapNameElement();

private:
    char m_element[48];
};

class CGMapNameTopTargetTMC : public CGMapNameElement {
public:
    virtual ~CGMapNameTopTargetTMC();

private:
    int m_references;
    char m_message[28];
    int m_target;
};

struct SGMapNameTexture {
    void assertUnused(int line)
    {
        if (m_references)
            hbAssertFailed(line, fileCGMapNameIcon);
    }

    int m_references;
};

class CGMapNameIcon : public CGMapNameElement {
public:
    virtual ~CGMapNameIcon();

private:
    char m_icon[32];
    SGMapNameTexture m_texture;
    char m_position[16];
    int m_image;
};

CGMapNameTopTargetTMC::~CGMapNameTopTargetTMC()
{
    m_target = 0;
    if (m_references)
        hbAssertFailed(120, fileCGMapNameTopTargetTMC);
}

CGMapNameIcon::~CGMapNameIcon()
{
    m_texture.assertUnused(66);
    m_image = 0;
    m_texture.assertUnused(120);
}
