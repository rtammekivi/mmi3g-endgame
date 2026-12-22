#ifndef CSPHDDMGRINTCLIENTBASE_H
#define CSPHDDMGRINTCLIENTBASE_H

#pragma interface

#include "CHBClientBase.h"

class CSPHddMgrIntClientBaseBroker;

class CHBClient_0852bd6c {
public:
    CHBClient_0852bd6c();
    virtual ~CHBClient_0852bd6c();
    virtual void onMessage(CHBMessage *msg) = 0;

private:
    int m_4;
    int m_8;
    int m_12;
};

class CSPHddMgrIntClientBase : public CHBClient_0852bd6c, public CHBListener_093d4d2c {
public:
    CSPHddMgrIntClientBase(void *context);
    virtual ~CSPHddMgrIntClientBase();
    virtual void onMessage(CHBMessage *msg) __asm__("FUN_09033134");
    virtual int vf3() __asm__("FUN_09032d50");
    virtual int vf4() __asm__("FUN_09032d64");
    virtual int vf5() __asm__("FUN_09032d78");
    virtual int vf6() __asm__("FUN_09032d8c");
    virtual int vf7() __asm__("FUN_09032da0");
    virtual int vf8() __asm__("FUN_09032db4");
    virtual int vf9() __asm__("FUN_09032dc8");
    virtual int vf10() __asm__("FUN_09032ddc");
    virtual int vf11() __asm__("FUN_09032df0");
    virtual int vf12() __asm__("FUN_09032e04");
    virtual int vf13() __asm__("FUN_09032e18");
    virtual int vf14() __asm__("FUN_09032e2c");
    virtual int vf15() __asm__("FUN_09032e40");
    virtual int vf16() __asm__("FUN_09032e54");
    virtual int vf17() __asm__("FUN_09032e68");
    virtual int vf18() __asm__("FUN_09032e7c");
    virtual int vf19() __asm__("FUN_09032e90");
    virtual int vf20() __asm__("FUN_09032ea4");
    virtual int vf21() __asm__("FUN_09032eb8");
    virtual int vf22() __asm__("FUN_09032ecc");
    virtual int vf23() __asm__("FUN_09032ee0");
    virtual int vf24() __asm__("FUN_09032ef4");
    virtual int vf25() __asm__("FUN_09032f08");
    virtual int vf26() __asm__("FUN_09032f1c");
    virtual int vf27() __asm__("FUN_09032f30");
    virtual int vf28() __asm__("FUN_09032f44");
    virtual int vf29() __asm__("FUN_09032f58");
    virtual int vf30() __asm__("FUN_09032f6c");
    virtual int vf31() __asm__("FUN_09032f80");
    virtual int vf32() __asm__("FUN_09032f94");
    virtual int vf33() __asm__("FUN_09032fa8");
    virtual int vf34() __asm__("FUN_09032fbc");
    virtual int vf35() __asm__("FUN_09032fd0");
    virtual int vf36() __asm__("FUN_09032fe4");
    virtual int vf37() __asm__("FUN_09032ff8");
    virtual int vf38() __asm__("FUN_0903300c");
    virtual int vf39() __asm__("FUN_09033020");
    virtual int vf40() __asm__("FUN_09033034");
    virtual int vf41() __asm__("FUN_09033048");
    virtual int vf42() __asm__("FUN_0903305c");
    virtual void responseRemountPartition(const int &partition, int mode, const int &failed)
        __asm__("FUN_09033070");
    virtual int vf44() __asm__("FUN_09033084");
    virtual int vf45() __asm__("FUN_09033098");
    virtual int vf46() __asm__("FUN_090330ac");
    virtual int vf47() __asm__("FUN_090330c0");
    virtual int vf48() __asm__("FUN_090330d4");
    virtual int vf49() __asm__("FUN_090330e8");
    virtual void notify1() __asm__("FUN_09033108");
    virtual void notify2() __asm__("FUN_09033124");

    void request(int id, bool start) __asm__("FUN_09032d08");

private:
    CSPHddMgrIntClientBaseBroker *m_broker;
    int m_24;
};

#endif
