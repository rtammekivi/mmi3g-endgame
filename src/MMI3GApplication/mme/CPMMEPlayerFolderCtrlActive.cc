/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN9FolderKeyC1Ev=0x091825b2 _ZN9FolderKeyD1Ev=0x091825ec */
#include "CHBTrace.h"
#include "CDMSFacade.h"

extern const CHBTraceInfo traceFolderSetActive __asm__("d_09cfa18c");
extern const char msgFolderActive[] __asm__("s_09611ad8");
extern const char msgFolderInactive[] __asm__("s_09611af8");
extern const char dmsFacadeName[] __asm__("d_09610c10");

CDMSFacade *getDmsFacade(const CHBString &name) __asm__("FUN_08f5b488");

class FolderKey {
public:
    FolderKey();
    ~FolderKey();

    long long m_id;
    int m_8;
};

class CEventSource {
public:
    void addListener(unsigned id, void *listener) __asm__("FUN_08465b40");
    void removeListener(void *listener) __asm__("FUN_08465b68");
};

class CEventSource2 {
public:
    void addListener(unsigned id, void *listener) __asm__("FUN_0918d6a4");
    void removeListener(unsigned id, void *listener) __asm__("FUN_0918d6b8");
};

class CFolderActiveSink {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void setActive(int active);
};

class CPMMEFolderModeOwner {
public:
    void reset() __asm__("FUN_087c03d8");
    void clear()
    {
        reset();
        m_active = 0;
    }

    char m_pad0[52];
    int m_active;
    char m_pad38[4];
};

class CPMMEPlayerFolderCtrlActive {
public:
    void setActive(const int &active) __asm__("FUN_087c0a64");
    void setSource(const FolderKey &key) __asm__("FUN_087c0588");

    char m_pad0[8];
    char m_listener8[16];
    char m_listener24[0x300 - 24];
    CFolderActiveSink *m_sink;
    char m_pad304[0x3bc - 0x304];
    struct {
        char m_pad[32];
        long long m_id;
    } m_3bc;
    char m_pad3e4[0x408 - 0x3e4];
    CDMSFacade *m_dmsFacade;
    char m_pad40c[0x43c - 0x40c];
    struct {
        char m_pad[40];
        CEventSource *m_source;
        CEventSource2 *m_source2;
    } m_43c;
    char m_pad46c[0x4c0 - 0x46c];
    CPMMEFolderModeOwner m_owner;
};

void CPMMEPlayerFolderCtrlActive::setActive(const int &active)
{
    CHBTrace trace(&traceFolderSetActive);
    if ((m_dmsFacade != 0) != active) {
        if (active == 1) {
            trace.info(msgFolderActive);
            m_43c.m_source->addListener(0x80000001, m_listener8);
            m_43c.m_source2->addListener(0xc0000004, m_listener24);
            m_dmsFacade = getDmsFacade(dmsFacadeName);
            m_owner.m_active = 1;
            m_3bc.m_id = 0;
        } else {
            trace.info(msgFolderInactive);
            m_43c.m_source->removeListener(m_listener8);
            m_43c.m_source2->removeListener(0xc0000004, m_listener24);
            FolderKey key;
            key.m_id = 0;
            key.m_8 = 0;
            setSource(key);
            m_dmsFacade = 0;
            m_owner.clear();
        }
        m_sink->setActive(active);
    }
}
