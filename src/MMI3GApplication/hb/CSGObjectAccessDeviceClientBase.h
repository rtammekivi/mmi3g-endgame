#pragma interface

#include "CHBClientBase.h"

class CHBClient_084c99a4;
class CHBString;
class CIdList;
class CStringList;
class CRecordList;

class CSGObjectAccessDeviceClientBaseBroker {
public:
    static CSGObjectAccessDeviceClientBaseBroker *attach(void *context, CHBListener_093d4d2c *listener) __asm__("FUN_084c87b0");
    void detach(CHBClient_084c99a4 *client) __asm__("FUN_084c8868");
    void removeListener(CHBListener_093d4d2c *listener) __asm__("FUN_084c87f8");
    void request(int id, CHBClient_084c99a4 *client) __asm__("FUN_084c8840");
    void cancel(int id, CHBClient_084c99a4 *client) __asm__("FUN_084c8854");
    int requestCreate(void *client, const int &device, const int &type, const CHBString &name,
                      const int &flags) __asm__("FUN_084c8afc");
};

class CHBClient_084c99a4 {
public:
    CHBClient_084c99a4();
    virtual ~CHBClient_084c99a4();
    virtual void onMessage(CHBMessage *msg) = 0;

private:
    int m_4;
    int m_8;
    int m_12;
};

class CSGObjectAccessDeviceClientBase : public CHBClient_084c99a4, public CHBListener_093d4d2c {
public:
    CSGObjectAccessDeviceClientBase(void *context);
    virtual ~CSGObjectAccessDeviceClientBase();
    virtual void onMessage(CHBMessage *msg) __asm__("FUN_08fdbc64");
    virtual void objectAccessReady() __asm__("FUN_08fdb36c");
    virtual int vf4() __asm__("FUN_08fdb380");
    virtual int vf5() __asm__("FUN_08fdb394");
    virtual int vf6() __asm__("FUN_08fdb3a8");
    virtual int vf7() __asm__("FUN_08fdb3bc");
    virtual int vf8() __asm__("FUN_08fdb3d0");
    virtual int vf9() __asm__("FUN_08fdb3e4");
    virtual int vf10() __asm__("FUN_08fdb3f8");
    virtual int vf11() __asm__("FUN_08fdb40c");
    virtual int vf12() __asm__("FUN_08fdb420");
    virtual int vf13() __asm__("FUN_08fdb434");
    virtual int vf14() __asm__("FUN_08fdb448");
    virtual int vf15() __asm__("FUN_08fdb45c");
    virtual int vf16() __asm__("FUN_08fdb470");
    virtual int vf17() __asm__("FUN_08fdb484");
    virtual int vf18() __asm__("FUN_08fdb498");
    virtual int vf19() __asm__("FUN_08fdb4ac");
    virtual int vf20() __asm__("FUN_08fdb4c0");
    virtual int vf21() __asm__("FUN_08fdb4d4");
    virtual int vf22() __asm__("FUN_08fdb4e8");
    virtual int vf23() __asm__("FUN_08fdb4fc");
    virtual int vf24() __asm__("FUN_08fdb510");
    virtual int vf25() __asm__("FUN_08fdb524");
    virtual int vf26() __asm__("FUN_08fdb538");
    virtual int vf27() __asm__("FUN_08fdb54c");
    virtual int vf28() __asm__("FUN_08fdb560");
    virtual int vf29() __asm__("FUN_08fdb574");
    virtual int vf30() __asm__("FUN_08fdb588");
    virtual int vf31() __asm__("FUN_08fdb59c");
    virtual int vf32() __asm__("FUN_08fdb5b0");
    virtual int vf33() __asm__("FUN_08fdb5c4");
    virtual int vf34() __asm__("FUN_08fdb5d8");
    virtual int vf35() __asm__("FUN_08fdb5ec");
    virtual int vf36() __asm__("FUN_08fdb600");
    virtual int vf37() __asm__("FUN_08fdb614");
    virtual int vf38() __asm__("FUN_08fdb628");
    virtual int vf39() __asm__("FUN_08fdb63c");
    virtual int vf40() __asm__("FUN_08fdb650");
    virtual int vf41() __asm__("FUN_08fdb664");
    virtual int vf42() __asm__("FUN_08fdb678");
    virtual int vf43() __asm__("FUN_08fdb68c");
    virtual int vf44() __asm__("FUN_08fdb6a0");
    virtual int vf45() __asm__("FUN_08fdb6b4");
    virtual int vf46() __asm__("FUN_08fdb6c8");
    virtual int vf47() __asm__("FUN_08fdb6dc");
    virtual int vf48() __asm__("FUN_08fdb6f0");
    virtual int vf49() __asm__("FUN_08fdb704");
    virtual int vf50() __asm__("FUN_08fdb718");
    virtual int vf51() __asm__("FUN_08fdb72c");
    virtual int vf52() __asm__("FUN_08fdb740");
    virtual void responseObjectTypes(const int &error, const CIdList &types) __asm__("FUN_08fdb754");
    virtual int vf54() __asm__("FUN_08fdb768");
    virtual void responseObjectType(const int &error, const CHBString &name) __asm__("FUN_08fdb77c");
    virtual int vf56() __asm__("FUN_08fdb790");
    virtual int vf57() __asm__("FUN_08fdb7a4");
    virtual int vf58() __asm__("FUN_08fdb7b8");
    virtual int vf59() __asm__("FUN_08fdb7cc");
    virtual int vf60() __asm__("FUN_08fdb7e0");
    virtual int vf61() __asm__("FUN_08fdb7f4");
    virtual int vf62() __asm__("FUN_08fdb808");
    virtual int vf63() __asm__("FUN_08fdb81c");
    virtual int vf64() __asm__("FUN_08fdb830");
    virtual int vf65() __asm__("FUN_08fdb844");
    virtual int vf66() __asm__("FUN_08fdb858");
    virtual void responseObjects(const int &error, const CIdList &objects) __asm__("FUN_08fdb86c");
    virtual int vf68() __asm__("FUN_08fdb880");
    virtual void responseGet(const int &error, const CIdList &types, const CRecordList &records) __asm__("FUN_08fdb894");
    virtual int vf70() __asm__("FUN_08fdb8a8");
    virtual int vf71() __asm__("FUN_08fdb8bc");
    virtual int vf72() __asm__("FUN_08fdb8d0");
    virtual void responseModify(const int &error, const int &object) __asm__("FUN_08fdb8e4");
    virtual int vf74() __asm__("FUN_08fdb8f8");
    virtual int vf75() __asm__("FUN_08fdb90c");
    virtual int vf76() __asm__("FUN_08fdb920");
    virtual int vf77() __asm__("FUN_08fdb934");
    virtual int vf78() __asm__("FUN_08fdb948");
    virtual int vf79() __asm__("FUN_08fdb95c");
    virtual int vf80() __asm__("FUN_08fdb970");
    virtual int vf81() __asm__("FUN_08fdb984");
    virtual int vf82() __asm__("FUN_08fdb998");
    virtual int vf83() __asm__("FUN_08fdb9ac");
    virtual int vf84() __asm__("FUN_08fdb9c0");
    virtual void responseComplexTypes(const int &error, const CIdList &types, const CStringList &names) __asm__("FUN_08fdb9d4");
    virtual int vf86() __asm__("FUN_08fdb9e8");
    virtual int vf87() __asm__("FUN_08fdb9fc");
    virtual int vf88() __asm__("FUN_08fdba10");
    virtual int vf89() __asm__("FUN_08fdba24");
    virtual int vf90() __asm__("FUN_08fdba38");
    virtual int vf91() __asm__("FUN_08fdba4c");
    virtual int vf92() __asm__("FUN_08fdba60");
    virtual int vf93() __asm__("FUN_08fdba74");
    virtual int vf94() __asm__("FUN_08fdba88");
    virtual int vf95() __asm__("FUN_08fdba9c");
    virtual int vf96() __asm__("FUN_08fdbab0");
    virtual int vf97() __asm__("FUN_08fdbac4");
    virtual int vf98() __asm__("FUN_08fdbad8");
    virtual void responseDelete(const int &error, const int &object) __asm__("FUN_08fdbaec");
    virtual int vf100() __asm__("FUN_08fdbb00");
    virtual int vf101() __asm__("FUN_08fdbb14");
    virtual int vf102() __asm__("FUN_08fdbb28");
    virtual int vf103() __asm__("FUN_08fdbb3c");
    virtual int vf104() __asm__("FUN_08fdbb50");
    virtual int vf105() __asm__("FUN_08fdbb64");
    virtual int vf106() __asm__("FUN_08fdbb78");
    virtual void responseGetAll(const int &error, const CIdList &types, const CRecordList &records) __asm__("FUN_08fdbb8c");
    virtual int vf108() __asm__("FUN_08fdbba0");
    virtual int vf109() __asm__("FUN_08fdbbb4");
    virtual int vf110() __asm__("FUN_08fdbbc8");
    virtual int vf111() __asm__("FUN_08fdbbdc");
    virtual int vf112() __asm__("FUN_08fdbbf0");
    virtual int vf113() __asm__("FUN_08fdbc04");
    virtual int vf114() __asm__("FUN_08fdbc18");
    virtual void notify1() __asm__("FUN_08fdbc38");
    virtual void notify2() __asm__("FUN_08fdbc54");

    void request(int id, bool start) __asm__("FUN_08fdb324");
    int requestObjectType(const int &type) __asm__("FUN_0896a454");
    int requestObjects(const int &device, const int &type) __asm__("FUN_0896a494");
    int requestDelete(const int &object) __asm__("FUN_0896a4d8");
    int requestCreate(const int &device, const int &type, const CHBString &name, const int &flags) __asm__("FUN_0896a518");
    int requestModify(const int &object, const int &type, const CStringList &values) __asm__("FUN_0896a5a0");
    int requestComplexTypes(const int &object) __asm__("FUN_0896a5e8");

private:
    CSGObjectAccessDeviceClientBaseBroker *m_broker;
    int m_24;
};
