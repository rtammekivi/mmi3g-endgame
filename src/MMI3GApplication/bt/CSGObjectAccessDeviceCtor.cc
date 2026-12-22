/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZTV21CSGObjectAccessDevice=0x09523d4c _ZN13CHBDeviceBaseC2Ev=0x08075388 _ZN25CSGObjectAccessDeviceStubC2Ev=0x084c5484 _ZN18CSGObjectAccessApiC2EP10CBSSClientRK9CHBStringi=0x08497b90 _ZN21CSGObjectAccessDeviceC1ERK13CHBDeviceInfo=0x08492c30 _ZN10CBSSClientC1ERK9CHBStringS2_S2_i=0x08f70834 */
#include "CHBString.h"

const char *const &objectAccessClientName() __asm__("FUN_0804d424");
const char *objectAccessHost() __asm__("FUN_08556880");
int objectAccessPort() __asm__("FUN_08556894");
int reserveReaderThread(CHBString client) __asm__("FUN_08492b4c");
CHBString readerThreadName(int index) __asm__("FUN_08492c00");

class CHBDeviceInfo {
public:
    virtual void i0() const;
    virtual void i1() const;
    virtual CHBString name() const;
};

class CBSSClient {
public:
    CBSSClient(const CHBString &thread, const CHBString &name, const CHBString &host, int port);
    void *operator new(unsigned n) throw() __asm__("FUN_0807e738");

private:
    char m_0[0xb8];
};

class CHBDeviceBase {
public:
    CHBDeviceBase();
    virtual ~CHBDeviceBase();
    virtual void a2();
    virtual void a3();
    virtual void a4();
    virtual void a5();
    virtual void a6();
    virtual void a7();
    virtual void a8();
    virtual void a9();
    virtual void a10();
    virtual void a11();
    virtual void a12();
    virtual void a13();
    virtual void a14();
    virtual void a15();
    virtual void a16();
    virtual void a17();
    virtual void a18();
    virtual void a19();
    virtual void a20();
    virtual void a21();
    virtual void a22();
    virtual void a23();
    virtual void a24();
    virtual void a25();
    virtual void a26();
    virtual void a27();
    virtual void a28();
    virtual void a29();
    virtual void a30();
    virtual void a31();
    virtual void a32();
    virtual void a33();
    virtual void a34();
    virtual void a35();
    virtual void a36();
    virtual void a37();
    virtual void a38();
    virtual void a39();
    virtual void a40();
    virtual void a41();
    virtual void a42();
    virtual void a43();
    virtual void a44();
    virtual void a45();
    virtual void a46();
    virtual void a47();
    virtual void a48();
    virtual void a49();
    virtual void a50();
    virtual void a51();
    virtual void a52();
    virtual void a53();
    virtual void a54();
    virtual void a55();
    virtual void a56();
    virtual void a57();
    virtual void a58();
    virtual void a59();
    virtual void a60();
    virtual void a61();
    virtual void a62();
    virtual void a63();
    virtual void a64();
    virtual void a65();
    virtual void a66();
    virtual void a67();
    virtual void a68();
    virtual void a69();
    virtual void a70();
    virtual void a71();
    virtual void a72();
    virtual void a73();
    virtual void a74();
    virtual void a75();
    virtual void a76();
    virtual void a77();
    virtual void a78();
    virtual void a79();
    virtual void a80();
    virtual void a81();
    virtual void a82();
    virtual void a83();
    virtual void a84();
    virtual void a85();
    virtual void a86();
    virtual void a87();
    virtual void a88();
    virtual void a89();
    virtual void a90();
    virtual void a91();
    virtual void a92();
    virtual void a93();
    virtual void a94();
    virtual void a95();
    virtual void a96();
    virtual void a97();
    virtual void a98();
    virtual void a99();
    virtual void a100();
    virtual void a101();
    virtual void a102();
    virtual void a103();
    virtual void a104();
    virtual void a105();
    virtual void a106();
    virtual void a107();
    virtual void a108();
    virtual void a109();
    virtual void a110();
    virtual void a111();
    virtual void a112();
    virtual void a113();
    virtual void a114();
    virtual void a115();
    virtual void a116();
    virtual void a117();
    virtual void a118();
    virtual void a119();
    virtual void a120();
    virtual void a121();
    virtual void a122();
    virtual void a123();
    virtual void a124();
    virtual void a125();
    virtual void a126();
    virtual void a127();
    virtual void a128();
    virtual void a129();
    virtual void a130();
    virtual void a131();
    virtual void a132();
    virtual void a133();
    virtual void a134();
    virtual void a135();
    virtual void a136();
    virtual void a137();
    virtual void a138();
    virtual void a139();
    virtual void a140();
    virtual void a141();
    virtual void a142();
    virtual void a143();
    virtual void a144();
    virtual void a145();
    virtual void a146();

private:
    int m_4[4];
};

class CSGObjectAccessDeviceStub {
public:
    CSGObjectAccessDeviceStub();
    virtual ~CSGObjectAccessDeviceStub();
    virtual void b2();
    virtual void b3();
    virtual void b4();
    virtual void b5();
    virtual void b6();
    virtual void b7();
    virtual void b8();
    virtual void b9();
    virtual void b10();
    virtual void b11();
    virtual void b12();
    virtual void b13();
    virtual void b14();
    virtual void b15();
    virtual void b16();
    virtual void b17();
    virtual void b18();
    virtual void b19();
    virtual void b20();
    virtual void b21();
    virtual void b22();
    virtual void b23();
    virtual void b24();
    virtual void b25();
    virtual void b26();
    virtual void b27();
    virtual void b28();
    virtual void b29();
    virtual void b30();
    virtual void b31();
    virtual void b32();
    virtual void b33();
    virtual void b34();
    virtual void b35();
    virtual void b36();
    virtual void b37();
    virtual void b38();
    virtual void b39();
    virtual void b40();
    virtual void b41();
    virtual void b42();
    virtual void b43();
    virtual void b44();
    virtual void b45();
    virtual void b46();
    virtual void b47();
    virtual void b48();
    virtual void b49();
    virtual void b50();
    virtual void b51();
    virtual void b52();
    virtual void b53();
    virtual void b54();
    virtual void b55();
    virtual void b56();
    virtual void b57();
    virtual void b58();
    virtual void b59();
    virtual void b60();
    virtual void b61();
    virtual void b62();
    virtual void b63();
    virtual void b64();
    virtual void b65();
    virtual void b66();
    virtual void b67();
    virtual void b68();
    virtual void b69();
    virtual void b70();
    virtual void b71();
    virtual void b72();
    virtual void b73();
    virtual void b74();
    virtual void b75();
    virtual void b76();
    virtual void b77();
    virtual void b78();
    virtual void b79();
    virtual void b80();
    virtual void b81();
    virtual void b82();
    virtual void b83();
    virtual void b84();
    virtual void b85();
    virtual void b86();
    virtual void b87();
    virtual void b88();
    virtual void b89();
    virtual void b90();
    virtual void b91();
    virtual void b92();
    virtual void b93();
    virtual void b94();
    virtual void b95();
    virtual void b96();
    virtual void b97();
    virtual void b98();
    virtual void b99();
    virtual void b100();
    virtual void b101();
    virtual void b102();
    virtual void b103();
    virtual void b104();
    virtual void b105();
    virtual void b106();
    virtual void b107();
    virtual void b108();
    virtual void b109();
    virtual void b110();
    virtual void b111();
    virtual void b112();
    virtual void b113();
    virtual void b114();
    virtual void b115();
    virtual void b116();

private:
    int m_4[28];
};

class CSGObjectAccessApi {
public:
    CSGObjectAccessApi(CBSSClient *client, const CHBString &name, int flag);
    virtual ~CSGObjectAccessApi();

private:
    int m_4[38];
};

class CSGObjectAccessDevice : public CHBDeviceBase, public CSGObjectAccessDeviceStub, public CSGObjectAccessApi {
public:
    CSGObjectAccessDevice(const CHBDeviceInfo &info);
    virtual ~CSGObjectAccessDevice();
};

inline CBSSClient *newClient(const CHBString &thread, const CHBString &name, const CHBString &host, int port)
{
    return new CBSSClient(thread, name, host, port);
}

CSGObjectAccessDevice::CSGObjectAccessDevice(const CHBDeviceInfo &info)
    : CSGObjectAccessApi(newClient(readerThreadName(reserveReaderThread(CHBString(objectAccessClientName()))),
                                        CHBString(objectAccessClientName()), CHBString(objectAccessHost()),
                                        objectAccessPort()),
                         info.name(), 1)
{
}
