/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZTV18CNullStreamFactory=0x094f5070 _ZN14CStreamFactoryD2Ev=0x08f8e0a0 _ZN18CNullStreamFactoryD1Ev=0x083c79d4 _ZN18CNullStreamFactoryD0Ev=0x083c79f4 _ZdlPv=0x0807e414 */
#pragma interface

class CStreamFactory {
public:
    CStreamFactory();
    virtual ~CStreamFactory();
};

class CNullStreamFactory : public CStreamFactory {
public:
    CNullStreamFactory();
    virtual ~CNullStreamFactory();
};

CNullStreamFactory::~CNullStreamFactory()
{
}
