/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN17CInterfaceVersionD1Ev=0x08084da2 */
#include "CHBString.h"

class CInterfaceVersion {
public:
    ~CInterfaceVersion();
    CInterfaceVersion &operator=(const CInterfaceVersion &version) __asm__("FUN_0806d09c");

private:
    short m_0;
    short m_2;
    short m_4;
};

class AddressbookValueA {
public:
    AddressbookValueA &operator=(const AddressbookValueA &other) __asm__("FUN_085be3e0");

private:
    int m_0[84];
};

class AddressbookValueB {
public:
    AddressbookValueB &operator=(const AddressbookValueB &other) __asm__("FUN_09124e08");

private:
    int m_0[12];
};

class CFieldA {
public:
    CFieldA &operator=(const CFieldA &other) __asm__("FUN_080d6bd4");

private:
    int m_0[4];
};

class AddressbookValueC {
public:
    AddressbookValueC &operator=(const AddressbookValueC &other) __asm__("FUN_091252d4");

private:
    int m_0[10];
};

class AddressbookValueD {
public:
    AddressbookValueD &operator=(const AddressbookValueD &other) __asm__("FUN_0887d848");

private:
    int m_0[5];
};

class AddressbookValueE {
public:
    AddressbookValueE &operator=(const AddressbookValueE &other) __asm__("FUN_0912402c");

private:
    int m_0;
};

struct AddressbookReplyMap {
    char m_0[28];
    unsigned *m_ids;
};

extern AddressbookReplyMap replyMap __asm__("d_09d80238");

struct AddressbookData {
    const int &v0() const { return m_0; }
    const int &v4() const { return m_4; }
    const int &v8() const { return m_8; }
    const int &v12() const { return m_12; }
    const int &v16() const { return m_16; }
    const int &v20() const { return m_20; }
    const AddressbookValueA &v24() const { return m_24; }
    const AddressbookValueB &v360() const { return m_360; }
    const int &v408() const { return m_408; }
    const int &v412() const { return m_412; }
    const CHBString &v416() const { return m_416; }
    const CHBString &v420() const { return m_420; }
    const int &v424() const { return m_424; }
    const CFieldA &v428() const { return m_428; }
    const AddressbookValueC &v444() const { return m_444; }
    const CHBString &v484() const { return m_484; }
    const int &v488() const { return m_488; }
    const AddressbookValueD &v492() const { return m_492; }
    const AddressbookValueE &v512() const { return m_512; }

    int m_0;
    int m_4;
    int m_8;
    int m_12;
    int m_16;
    int m_20;
    AddressbookValueA m_24;
    AddressbookValueB m_360;
    int m_408;
    int m_412;
    CHBString m_416;
    CHBString m_420;
    int m_424;
    CFieldA m_428;
    AddressbookValueC m_444;
    CHBString m_484;
    int m_488;
    AddressbookValueD m_492;
    AddressbookValueE m_512;
};

class AddressbookMessage {
public:
    CInterfaceVersion interfaceVersion() const __asm__("FUN_0806e928");
    const AddressbookData &data() const { return m_data; }

    char m_0[32];
    unsigned m_32;
    unsigned m_36;
    int m_40;
    char m_44[12];
    AddressbookData m_data;
};

class CSPHAddressbookProxy {
public:
    void handleMessage(const AddressbookMessage &message) __asm__("FUN_091266d4");

private:
    void setAttributeState(unsigned id, int state) __asm__("FUN_08093098");
    void dispatch(unsigned id, unsigned request, unsigned type, int sequence) __asm__("FUN_08093a20");

    char m_0[36];
    CInterfaceVersion m_36;
    char m_42[58];
    int m_100;
    int m_104;
    int m_108;
    int m_112;
    int m_116;
    char m_120[76];
    int m_196;
    AddressbookValueA m_200;
    AddressbookValueB m_536;
    int m_584;
    int m_588;
    CHBString m_592;
    CHBString m_596;
    int m_600;
    CFieldA m_604;
    AddressbookValueC m_620;
    CHBString m_660;
    int m_664;
    AddressbookValueD m_668;
    AddressbookValueE m_688;
};

void CSPHAddressbookProxy::handleMessage(const AddressbookMessage &message)
{
    unsigned id = message.m_36;
    unsigned request = id;
    unsigned type = message.m_32;
    int valid = 0;
    switch (type) {
    case 0x202:
        valid = 1;
    case 0x203:
        setAttributeState(id, valid ? 2 : 1);
        if (valid) {
            switch (id) {
            case 0xfffffffe:
                m_36 = message.interfaceVersion();
                break;
            case 0xc0000000:
                m_100 = message.data().v0();
                break;
            case 0xc0000001:
                m_104 = message.data().v4();
                break;
            case 0xc0000002:
                m_108 = message.data().v8();
                break;
            case 0xc0000003:
                m_112 = message.data().v12();
                break;
            case 0xc0000004:
                m_116 = message.data().v16();
                break;
            }
        }
        break;
    case 0x200:
        valid = 1;
    case 0x201:
        setAttributeState(id, valid ? 2 : 1);
        if (valid) {
            switch (id) {
            case 0x80000001:
                m_196 = message.data().v20();
                m_200 = message.data().v24();
                break;
            case 0x80000002:
                m_196 = message.data().v20();
                m_200 = message.data().v24();
                break;
            case 0x80000003:
                m_196 = message.data().v20();
                m_200 = message.data().v24();
                break;
            case 0x80000004:
                m_196 = message.data().v20();
                break;
            case 0x80000000:
                m_196 = message.data().v20();
                break;
            case 0x80000006:
                m_196 = message.data().v20();
                m_536 = message.data().v360();
                break;
            case 0x80000007:
                m_584 = message.data().v408();
                break;
            case 0x80000005:
                m_196 = message.data().v20();
                m_536 = message.data().v360();
                m_588 = message.data().v412();
                m_592 = message.data().v416();
                m_596 = message.data().v420();
                m_600 = message.data().v424();
                break;
            case 0x80000008:
                m_196 = message.data().v20();
                m_604 = message.data().v428();
                break;
            case 0x80000009:
                m_196 = message.data().v20();
                break;
            case 0x8000000a:
                m_196 = message.data().v20();
                break;
            case 0x8000000b:
                m_196 = message.data().v20();
                m_536 = message.data().v360();
                break;
            case 0x8000000c:
                m_620 = message.data().v444();
                m_196 = message.data().v20();
                break;
            case 0x8000000d:
                m_196 = message.data().v20();
                m_536 = message.data().v360();
                break;
            case 0x8000000e:
                m_196 = message.data().v20();
                m_536 = message.data().v360();
                m_588 = message.data().v412();
                m_592 = message.data().v416();
                m_596 = message.data().v420();
                m_600 = message.data().v424();
                break;
            case 0x8000000f:
                m_196 = message.data().v20();
                break;
            case 0x80000010:
                m_196 = message.data().v20();
                break;
            case 0x80000011:
                m_196 = message.data().v20();
                break;
            case 0x80000012:
                m_660 = message.data().v484();
                m_664 = message.data().v488();
                break;
            case 0x80000013:
                m_660 = message.data().v484();
                m_664 = message.data().v488();
                break;
            case 0x80000014:
                m_668 = message.data().v492();
                break;
            case 0x80000015:
                m_688 = message.data().v512();
                break;
            case 0x80000016:
                m_196 = message.data().v20();
                break;
            }
        }
        break;
    case 0x204:
    case 0x205: {
        unsigned reply = replyMap.m_ids[id];
        if (reply < 0xc0000000) {
            setAttributeState(reply, 1);
            request = reply;
        }
        break;
    }
    }
    dispatch(request, id, type, message.m_40);
}
