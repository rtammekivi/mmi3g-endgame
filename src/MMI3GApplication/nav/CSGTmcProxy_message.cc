/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN17CInterfaceVersionD1Ev=0x08084da2 */

class CInterfaceVersion {
public:
    ~CInterfaceVersion();
    CInterfaceVersion &operator=(const CInterfaceVersion &version) __asm__("FUN_0806d09c");

private:
    short m_major;
    short m_minor;
    short m_patch;
};

class CHBString {
public:
    CHBString &operator=(const CHBString &other) __asm__("FUN_080641d0");

private:
    int m_data[1];
};

class CTmcLocationFilter {
public:
    CTmcLocationFilter &operator=(const CTmcLocationFilter &other) __asm__("FUN_0810d90c");

private:
    int m_data[7];
};

class CTmcEventList {
public:
    CTmcEventList &operator=(const CTmcEventList &other) __asm__("FUN_080eda8c");

private:
    int m_data[5];
};

class CTmcMessageList {
public:
    CTmcMessageList &operator=(const CTmcMessageList &other) __asm__("FUN_0810e09c");

private:
    int m_data[41];
};

class CTmcEventDetailList {
public:
    CTmcEventDetailList &operator=(const CTmcEventDetailList &other) __asm__("FUN_0810da94");

private:
    int m_data[10];
};

struct SSGTmcMessageData {
    const int &status() const { return m_status; }
    const CTmcLocationFilter &locationFilter() const { return m_locationFilter; }
    const short &country() const { return m_country; }
    const CHBString &stationName() const { return m_stationName; }
    const int &reception() const { return m_reception; }
    const CTmcEventList &events() const { return m_events; }
    const CTmcMessageList &messages() const { return m_messages; }
    const CTmcEventDetailList &details() const { return m_details; }

    int m_status;
    CTmcLocationFilter m_locationFilter;
    short m_country;
    CHBString m_stationName;
    int m_reception;
    CTmcEventList m_events;
    CTmcMessageList m_messages;
    CTmcEventDetailList m_details;
};

class CSGTmcMessage {
public:
    CInterfaceVersion interfaceVersion() const __asm__("FUN_0806e928");
    const SSGTmcMessageData &data() const { return m_data; }
    const unsigned &type() const { return m_type; }
    const unsigned &id() const { return m_id; }
    const int &sequence() const { return m_sequence; }

private:
    char m_pad0[32];
    unsigned m_type;
    unsigned m_id;
    int m_sequence;
    char m_pad44[12];
    SSGTmcMessageData m_data;
};

struct SResponseMap {
    int m_0[7];
    const unsigned *m_ids;
};

class CSGTmcProxy {
public:
    void handleMessage(const CSGTmcMessage &message) __asm__("FUN_08da4ccc");

private:
    void setAttributeState(unsigned id, int state) __asm__("FUN_08093098");
    void dispatch(unsigned id, unsigned request, unsigned type, int sequence) __asm__("FUN_08093a20");

    char m_pad0[36];
    CInterfaceVersion m_version;
    char m_pad42[58];
    int m_status;
    CTmcLocationFilter m_locationFilter;
    short m_country;
    CHBString m_stationName;
    int m_reception;
    CTmcEventList m_events;
    char m_pad164[32];
    CTmcMessageList m_messages;
    CTmcEventDetailList m_details;
};

extern const SResponseMap responseMap __asm__("d_09d0f910");

void CSGTmcProxy::handleMessage(const CSGTmcMessage &message)
{
    unsigned id = message.id();
    unsigned attribute = id;
    unsigned type = message.type();
    int isValid = 0;
    switch (type) {
    case 0x202:
        isValid = 1;
    case 0x203:
        setAttributeState(id, isValid ? 2 : 1);
        if (isValid) {
            switch (id) {
            case 0xfffffffe:
                m_version = message.interfaceVersion();
                break;
            case 0xc0000000:
                m_status = message.data().status();
                break;
            case 0xc0000001:
                m_locationFilter = message.data().locationFilter();
                break;
            case 0xc0000002:
                m_country = message.data().country();
                break;
            case 0xc0000004:
                m_stationName = message.data().stationName();
                break;
            case 0xc0000003:
                m_reception = message.data().reception();
                break;
            case 0xc0000005:
                m_events = message.data().events();
                break;
            }
        }
        break;
    case 0x200:
        isValid = 1;
    case 0x201:
        setAttributeState(id, isValid ? 2 : 1);
        if (isValid) {
            switch (id) {
            case 0x80000000:
                m_messages = message.data().messages();
                break;
            case 0x80000001:
                m_details = message.data().details();
                break;
            }
        }
        break;
    case 0x204:
    case 0x205: {
        unsigned response = responseMap.m_ids[id];
        if (response < 0xc0000000) {
            setAttributeState(response, 1);
            attribute = response;
        }
        break;
    }
    }
    dispatch(attribute, id, type, message.sequence());
}
