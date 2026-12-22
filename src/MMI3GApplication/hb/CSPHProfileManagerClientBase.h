#pragma interface

#include "CHBClientBase.h"
#include "CHBString.h"

class CHBClient_091a0db4;

struct CProfileName {
    int m_id;
    CHBString m_name;
};

class CProfileNames {
public:
    CProfileNames();
    CProfileNames(const CProfileNames &other);
    ~CProfileNames();
    int count() const { return m_count; }
    const CProfileName &operator[](int index) const __asm__("FUN_08895a28");

private:
    int m_count;
    int m_4[9];
};

class CSPHProfileManagerClientBaseBroker {
public:
    static CSPHProfileManagerClientBaseBroker *attach(void *context, CHBListener_093d4d2c *listener) __asm__("FUN_091a01a8");
    void detach(CHBClient_091a0db4 *client) __asm__("FUN_091a0260");
    void removeListener(CHBListener_093d4d2c *listener) __asm__("FUN_091a01f0");
    void request(int id, CHBClient_091a0db4 *client) __asm__("FUN_091a0238");
    void cancel(int id, CHBClient_091a0db4 *client) __asm__("FUN_091a024c");

    int m_0[25];
    int m_activeProfile;
    int m_104;
    CProfileNames m_profileNames;
    int m_148[3];
    int m_maxLocalEntries;
    int m_164[3];
    int m_activeProfileValidity;
    int m_180;
    int m_profileNamesValidity;
    int m_188[3];
    int m_maxLocalEntriesValidity;
};

class CHBClient_091a0db4 {
public:
    CHBClient_091a0db4();
    virtual ~CHBClient_091a0db4();
    virtual void onMessage(CHBMessage *msg) = 0;

private:
    int m_4;
    int m_8;
    int m_12;
};

class CSPHProfileManagerClientBase : public CHBClient_091a0db4, public CHBListener_093d4d2c {
public:
    CSPHProfileManagerClientBase(void *context);
    virtual ~CSPHProfileManagerClientBase();
    virtual void onMessage(CHBMessage *msg) __asm__("FUN_0919e5b4");
    virtual int vf3() __asm__("FUN_0919e2c0");
    virtual int vf4() __asm__("FUN_0919e2d4");
    virtual int vf5() __asm__("FUN_0919e2e8");
    virtual int vf6() __asm__("FUN_0919e2fc");
    virtual int vf7() __asm__("FUN_0919e310");
    virtual int vf8() __asm__("FUN_0919e324");
    virtual int vf9() __asm__("FUN_0919e338");
    virtual int vf10() __asm__("FUN_0919e34c");
    virtual int vf11() __asm__("FUN_0919e360");
    virtual int vf12() __asm__("FUN_0919e374");
    virtual int vf13() __asm__("FUN_0919e388");
    virtual int vf14() __asm__("FUN_0919e39c");
    virtual int vf15() __asm__("FUN_0919e3b0");
    virtual int vf16() __asm__("FUN_0919e3c4");
    virtual int vf17() __asm__("FUN_0919e3d8");
    virtual int vf18() __asm__("FUN_0919e3ec");
    virtual int vf19() __asm__("FUN_0919e400");
    virtual int vf20() __asm__("FUN_0919e414");
    virtual int vf21() __asm__("FUN_0919e428");
    virtual int vf22() __asm__("FUN_0919e43c");
    virtual int vf23() __asm__("FUN_0919e450");
    virtual int vf24() __asm__("FUN_0919e464");
    virtual int vf25() __asm__("FUN_0919e478");
    virtual int vf26() __asm__("FUN_0919e48c");
    virtual int vf27() __asm__("FUN_0919e4a0");
    virtual int vf28() __asm__("FUN_0919e4b4");
    virtual int vf29() __asm__("FUN_0919e4c8");
    virtual int vf30() __asm__("FUN_0919e4dc");
    virtual int vf31() __asm__("FUN_0919e4f0");
    virtual int vf32() __asm__("FUN_0919e504");
    virtual int vf33() __asm__("FUN_0919e518");
    virtual int vf34() __asm__("FUN_0919e52c");
    virtual int vf35() __asm__("FUN_0919e540");
    virtual int vf36() __asm__("FUN_0919e554");
    virtual int vf37() __asm__("FUN_0919e568");
    virtual void notify1() __asm__("FUN_0919e588");
    virtual void notify2() __asm__("FUN_0919e5a4");

    void request(int id, bool start) __asm__("FUN_0919e278");
    const int &getActiveProfile(int &validity) const
    {
        validity = m_broker->m_activeProfileValidity;
        return m_broker->m_activeProfile;
    }
    const CProfileNames &getProfileNames(int &validity) const
    {
        validity = m_broker->m_profileNamesValidity;
        return m_broker->m_profileNames;
    }
    const int &getMaxLocalEntries(int &validity) const
    {
        validity = m_broker->m_maxLocalEntriesValidity;
        return m_broker->m_maxLocalEntries;
    }

private:
    CSPHProfileManagerClientBaseBroker *m_broker;
    int m_24;
};
