/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN19CHBTracePersistenceD2Ev=0x08094e2c _ZN23CHBNullTracePersistenceD1Ev=0x0807c7e4 _ZTV23CHBNullTracePersistence=0x093d57f0 _ZN13CHBRefCountedD2Ev=0x08082fcc _ZN14CHBSharedBytesD1Ev=0x0807dda8 _ZTV14CHBSharedBytes=0x093d58ec _ZdlPv=0x0807e414 */
#pragma interface

class CHBTracePersistence {
public:
    virtual ~CHBTracePersistence();
};

class CHBNullTracePersistence : public CHBTracePersistence {
public:
    virtual ~CHBNullTracePersistence();
};

CHBNullTracePersistence::~CHBNullTracePersistence()
{
}

class CHBRefCounted {
public:
    virtual ~CHBRefCounted();

private:
    int m_references;
};

class CHBSharedBytes : public CHBRefCounted {
public:
    virtual ~CHBSharedBytes();

private:
    char m_data[1];
};

CHBSharedBytes::~CHBSharedBytes()
{
}
