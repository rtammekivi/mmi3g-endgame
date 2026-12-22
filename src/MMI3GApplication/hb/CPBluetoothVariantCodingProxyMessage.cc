/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

class CHBString {
public:
    CHBString &operator=(const CHBString &other) __asm__("FUN_080641d0");

private:
    int m_0;
};

struct CPBluetoothVariantCodingProxyAttributes {
    const CHBString &v0() const { return m_0; }

    CHBString m_0;
};

class CPBluetoothVariantCodingProxyMessage {
public:
    const CHBString &v56() const { return m_56.m_0; }
    const CPBluetoothVariantCodingProxyAttributes &attributes() const { return m_56; }

    char m_0[32];
    unsigned m_32;
    unsigned m_36;
    int m_40;
    char m_44[12];
    CPBluetoothVariantCodingProxyAttributes m_56;
};

class CPBluetoothVariantCodingProxy {
public:
    void handleMessage(const CPBluetoothVariantCodingProxyMessage &message) __asm__("FUN_09031940");

private:
    void setAttributeState(unsigned id, int state) __asm__("FUN_08093098");
    void dispatch(unsigned id, unsigned request, unsigned type, int sequence) __asm__("FUN_08093a20");

    char m_0[104];
    CHBString m_104;
};

struct CPBluetoothVariantCodingProxyEventMap {
    char m_0[28];
    unsigned *m_ids;
};

extern const CPBluetoothVariantCodingProxyEventMap eventMap __asm__("d_09d7d860");

void CPBluetoothVariantCodingProxy::handleMessage(const CPBluetoothVariantCodingProxyMessage &message)
{
    unsigned id = message.m_36;
    unsigned type = message.m_32;
    unsigned attribute = id;
    int valid = 0;
    switch (type) {
    case 0x200:
        valid = 1;
    case 0x201:
        setAttributeState(id, valid ? 2 : 1);
        if (valid) {
            switch (id) {
            case 0x80000000:
                m_104 = message.attributes().v0();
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
