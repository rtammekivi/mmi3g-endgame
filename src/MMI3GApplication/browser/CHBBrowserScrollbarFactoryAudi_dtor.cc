/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN26CHBBrowserScrollbarFactoryD2Ev=0x08f8e0a0 _ZN30CHBBrowserScrollbarFactoryAudiD1Ev=0x083c79d4 _ZTV30CHBBrowserScrollbarFactoryAudi=0x094f5070 _ZdlPv=0x0807e414 */
#pragma interface

class CHBBrowserScrollbarFactory {
public:
    virtual ~CHBBrowserScrollbarFactory();
};

class CHBBrowserScrollbarFactoryAudi : public CHBBrowserScrollbarFactory {
public:
    virtual ~CHBBrowserScrollbarFactoryAudi();
};

CHBBrowserScrollbarFactoryAudi::~CHBBrowserScrollbarFactoryAudi()
{
}
