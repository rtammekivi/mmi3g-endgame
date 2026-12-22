/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN17CInterfaceVersionD1Ev=0x08084da2 */

class CInterfaceVersion {
public:
    ~CInterfaceVersion();
    CInterfaceVersion &operator=(const CInterfaceVersion &version) __asm__("FUN_0806d09c");

private:
    short m_0;
    short m_2;
    short m_4;
};

class CHBString {
public:
    CHBString &operator=(const CHBString &other) __asm__("FUN_080641d0");

private:
    int m_0;
};

class CSmsItemList {
public:
    CSmsItemList &operator=(const CSmsItemList &other) __asm__("FUN_0895ddfc");

private:
    int m_0[4];
};

struct SmsForBthsAttributes {
    const int &available() const { return m_available; }
    const int &error() const { return m_error; }
    const CHBString &reference() const { return m_reference; }
    const int &change() const { return m_change; }
    const int &storage() const { return m_storage; }
    const int &index() const { return m_index; }
    const int &status() const { return m_status; }
    const CHBString &data() const { return m_data; }
    const CHBString &name() const { return m_name; }
    const CSmsItemList &items() const { return m_items; }

    int m_available;
    int m_error;
    CHBString m_reference;
    int m_change;
    int m_storage;
    int m_index;
    int m_status;
    CHBString m_data;
    CHBString m_name;
    CSmsItemList m_items;
};

class SmsForBthsMessage {
public:
    CInterfaceVersion interfaceVersion() const __asm__("FUN_0806e928");
    const SmsForBthsAttributes &attributes() const { return m_56; }

    char m_0[32];
    unsigned m_32;
    unsigned m_36;
    int m_40;
    char m_44[12];
    SmsForBthsAttributes m_56;
};

class CSPSmsForBthsProxy {
public:
    void handleMessage(const SmsForBthsMessage &message) __asm__("FUN_0895de3c");

private:
    void setAttributeState(unsigned id, int state) __asm__("FUN_08093098");
    void dispatch(unsigned id, unsigned request, unsigned type, int sequence) __asm__("FUN_08093a20");

    char m_0[36];
    CInterfaceVersion m_36;
    char m_42[58];
    int m_available;
    char m_104[40];
    int m_error;
    CHBString m_reference;
    int m_change;
    int m_storage;
    int m_index;
    int m_status;
    CHBString m_data;
    CHBString m_name;
    CSmsItemList m_items;
};

struct SmsForBthsEventMap {
    char m_0[28];
    unsigned *m_ids;
};

extern const SmsForBthsEventMap eventMap __asm__("d_09d0524c");

void CSPSmsForBthsProxy::handleMessage(const SmsForBthsMessage &message)
{
    unsigned id = message.m_36;
    unsigned type = message.m_32;
    unsigned attribute = id;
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
                m_available = message.attributes().available();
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
            case 0x80000000:
                m_error = message.attributes().error();
                m_reference = message.attributes().reference();
                break;
            case 0x80000001:
                m_error = message.attributes().error();
                break;
            case 0x80000002:
                m_error = message.attributes().error();
                break;
            case 0x80000003:
                m_change = message.attributes().change();
                m_storage = message.attributes().storage();
                m_index = message.attributes().index();
                m_status = message.attributes().status();
                m_data = message.attributes().data();
                m_name = message.attributes().name();
                break;
            case 0x80000004:
                m_error = message.attributes().error();
                m_items = message.attributes().items();
                break;
            }
        }
        break;
    case 0x204:
    case 0x205: {
        unsigned mapped = eventMap.m_ids[id];
        if (mapped < 0xc0000000) {
            setAttributeState(mapped, 1);
            attribute = mapped;
        }
        break;
    }
    }
    dispatch(attribute, id, type, message.m_40);
}
