/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CHBStringC1ERKS_=0x08078b38 _ZN10CHBVariantC1Ev=0x08328cc4 _ZN16CHBDmsFacadeBaseC2Ev=0x08f6017c _ZN17CHBDmsClientViewsC1Ei=0x08f5b8d0 _ZN18CHBDmsClientTablesC1Eii=0x08f5b958 _ZN18CHBDmsSqlViewQueueC1ERK9CHBString=0x08f5cd48 _ZTV12CHBDmsClient=0x09930230 _ZN12CHBDmsClientC1ERK9CHBString=0x08f5b980 */
#include "CHBString.h"

class CHBVariant {
public:
    CHBVariant();

private:
    char m_0[8];
};

class CHBDmsFacadeBase {
public:
    CHBDmsFacadeBase();
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();

private:
    char m_4[12];
};

class CHBDmsFacade {
public:
    virtual void facade0();
};

struct CHBDmsClientViews {
    CHBDmsClientViews(int capacity);
    char m_0[16];
};

struct CHBDmsClientTables {
    CHBDmsClientTables(int a, int b);
    char m_0[32];
};

struct CHBDmsSqlViewQueue {
    CHBDmsSqlViewQueue(const CHBString &name);
    char m_0[16];
};

class CHBDmsSqlViewProxy;

CHBDmsSqlViewProxy *hbDmsSqlViewProxy(const char *name) __asm__("FUN_08f5f1cc");
void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const char sourceFileDmsSqlClientFacade[] __asm__("s_099302cc");

class CHBDmsClient : public CHBDmsFacadeBase, public CHBDmsFacade {
public:
    CHBDmsClient(const CHBString &name);
    virtual void vf0();

private:
    int m_20;
    int m_24;
    CHBDmsSqlViewProxy *m_proxy;
    CHBVariant m_32;
    int m_40;
    int m_44;
    CHBDmsClientViews m_views;
    int m_64;
    CHBString m_name;
    CHBDmsClientTables m_tables;
    int m_refs;
    CHBDmsSqlViewQueue m_queue;
    char m_124[56];
    int m_180;
};

CHBDmsClient::CHBDmsClient(const CHBString &name)
    : m_20(0), m_24(-1), m_proxy(0), m_40(0), m_views(10), m_64(0), m_name(name), m_tables(0, 3), m_refs(0),
      m_queue(name), m_180(-1)
{
    m_proxy = hbDmsSqlViewProxy(m_name.c_str());
    if (!m_proxy)
        hbAssertFailed(64, sourceFileDmsSqlClientFacade);
}
