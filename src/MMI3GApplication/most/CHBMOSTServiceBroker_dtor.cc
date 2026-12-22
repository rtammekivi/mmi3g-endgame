/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN24CHBMOSTServiceBrokerStubD2Ev=0x0805f9b4 _ZN20CHBMOSTServiceBrokerD1Ev=0x0805f8cc _ZTV20CHBMOSTServiceBroker=0x093d2b68 _ZdlPv=0x0807e414 */
#pragma interface

class CHBMOSTServiceBrokerBase {
public:
    virtual ~CHBMOSTServiceBrokerBase();
    virtual void request1();
    virtual void request2();
    virtual void request3();
    virtual void request4();
    virtual void request5();
    virtual void request6();
    virtual void request7();
    virtual void request8();
    virtual void request9();
    virtual void request10();
    virtual void request11();
    virtual void request12();
    virtual void request13();
    virtual void request14();
    virtual void request15();
    virtual void request16();
    virtual void request17();
    virtual void request18();
    virtual void request19();
    virtual void request20();
    virtual void request21();
    virtual void request22();
    virtual void request23();
    virtual void request24();
    virtual void request25();
    virtual void request26();
    virtual void request27();
    virtual void request28();
    virtual void request29();
    virtual void request30();

private:
    int m_4[120];
};

class CHBMOSTServiceBrokerRequests {
public:
    virtual ~CHBMOSTServiceBrokerRequests();
};

class CHBMOSTServiceBrokerStub : public CHBMOSTServiceBrokerBase, public CHBMOSTServiceBrokerRequests {
public:
    virtual ~CHBMOSTServiceBrokerStub();
};

class CHBMOSTServiceBroker : public CHBMOSTServiceBrokerStub {
public:
    virtual ~CHBMOSTServiceBroker();
};

CHBMOSTServiceBroker::~CHBMOSTServiceBroker()
{
}
