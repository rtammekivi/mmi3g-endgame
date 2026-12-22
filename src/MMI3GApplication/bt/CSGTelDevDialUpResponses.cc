/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN11SDialUpModeC1Ev=0x08f7baec _ZN11SDialUpModeD1Ev=0x08f7bb16 _ZN12CGPRSContextC1Ev=0x08f7bbd8 _ZN12CGPRSContextD1Ev=0x08f7bc84 _ZN16CGPRSContextListC1Ev=0x0849e810 _ZN16CGPRSContextListD1Ev=0x0849e830 */
#include "CHBString.h"

struct SDialUpMode {
    SDialUpMode();
    ~SDialUpMode();
    int m_mode;
    int m_state;
};

class CIntList {
public:
    int &at(int index) const __asm__("FUN_080a0610");
    int m_count;
};

class CStringList {
public:
    CHBString &at(int index) const __asm__("FUN_0806c590");
    int m_count;
};

class CGPRSContext {
public:
    CGPRSContext();
    ~CGPRSContext();
    int m_id;
    CHBString m_name;
    CHBString m_user;
    CHBString m_number;
    int m_type;
    int m_flags;
};

class CGPRSContextList {
public:
    CGPRSContextList();
    ~CGPRSContextList();
    void append(const CGPRSContext &context) __asm__("FUN_0849ea70");

private:
    int m_0[9];
};

class CDialUpObject {
public:
    virtual ~CDialUpObject();

private:
    int m_4[4];
};

class CDialUpStub {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void onMode(const SDialUpMode &mode);
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void openCSDConnectionResponse(const int &result);
    virtual void openGPRSConnectionResponse(const int &result);
    virtual void closeConnectionResponse(const int &result);
    virtual void v12();
    virtual void getGPRSContextResponse(const int &result, const CGPRSContextList &contexts);
};

class CSGTelDevDialUp : public CDialUpObject, public CDialUpStub {
public:
    int resultCode(int result, int error) __asm__("FUN_0849e4c8") __attribute__((pure));
    void openCSDConnectionDone(const int *result, int error) __asm__("FUN_0849e574");
    void openGPRSConnectionDone(const int *result, int error) __asm__("FUN_0849e67c");
    void closeConnectionDone(const int *result, int error) __asm__("FUN_0849e76c");
    void getGPRSContextDone(const CIntList &ids, const CStringList &names, const CStringList &users, const CStringList &numbers,
                       const CIntList &types, const CIntList &flags, const int *result, int error) __asm__("FUN_0849ea9c");
};

void CSGTelDevDialUp::openCSDConnectionDone(const int *result, int error)
{
    SDialUpMode mode;
    mode.m_mode = 1;
    mode.m_state = 3;
    onMode(mode);
    openCSDConnectionResponse(resultCode(*result, error));
}

void CSGTelDevDialUp::openGPRSConnectionDone(const int *result, int error)
{
    SDialUpMode mode;
    mode.m_mode = 2;
    mode.m_state = 3;
    onMode(mode);
    openGPRSConnectionResponse(resultCode(*result, error));
}

void CSGTelDevDialUp::closeConnectionDone(const int *result, int error)
{
    SDialUpMode mode;
    mode.m_mode = 0;
    mode.m_state = 1;
    onMode(mode);
    closeConnectionResponse(resultCode(*result, error));
}

void CSGTelDevDialUp::getGPRSContextDone(const CIntList &ids, const CStringList &names, const CStringList &users,
                                    const CStringList &numbers, const CIntList &types, const CIntList &flags,
                                    const int *result, int error)
{
    CGPRSContextList contexts;
    CGPRSContext context;
    for (int i = 0; i < ids.m_count; i++) {
        context.m_id = ids.at(i);
        context.m_name = names.at(i);
        context.m_user = users.at(i);
        context.m_number = numbers.at(i);
        context.m_type = types.at(i);
        context.m_flags = flags.at(i);
        contexts.append(context);
    }
    getGPRSContextResponse(resultCode(*result, error), contexts);
}
