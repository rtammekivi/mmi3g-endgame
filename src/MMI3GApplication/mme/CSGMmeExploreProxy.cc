/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CHBProxy.h"

extern CHBProxyRequestMap requestMap __asm__("d_09cdc514");

struct CHBString {
    CHBString &operator=(const CHBString &v) __asm__("FUN_080641d0");
    char m_0[4];
};

struct CMmeExploreResponse2Value1 {
    CMmeExploreResponse2Value1 &operator=(const CMmeExploreResponse2Value1 &v) __asm__("FUN_083f16e8");
    char m_0[4];
};

class CSGMmeExplorePayload {
public:
    const int &response0_0() const { return m_response0_0; }
    const int &response0_1() const { return m_response0_1; }
    const int &response0_2() const { return m_response0_2; }
    const int &response0_3() const { return m_response0_3; }
    const CHBString &response4_1() const { return m_response4_1; }
    const CHBString &response4_2() const { return m_response4_2; }
    const CMmeExploreResponse2Value1 &response2_1() const { return m_response2_1; }

private:
    int m_response0_0;
    int m_response0_1;
    int m_response0_2;
    int m_response0_3;
    CHBString m_response4_1;
    CHBString m_response4_2;
    CMmeExploreResponse2Value1 m_response2_1;
};

class CSGMmeExploreProxyMessage : public CHBProxyMessage {
public:
    const CSGMmeExplorePayload &payload() const { return m_payload; }

private:
    CSGMmeExplorePayload m_payload;
};

class CSGMmeExploreProxy : public CHBProxy {
public:
    void handleMessage(const CSGMmeExploreProxyMessage &msg) __asm__("FUN_0845467c");

private:
    char m_pad100[28];
    int m_response0_0;
    int m_response0_1;
    int m_response0_2;
    int m_response0_3;
    CHBString m_response4_1;
    CHBString m_response4_2;
    CMmeExploreResponse2Value1 m_response2_1;
};

void CSGMmeExploreProxy::handleMessage(const CSGMmeExploreProxyMessage &msg)
{
    unsigned id = msg.m_id;
    unsigned responseId = id;
    unsigned type = msg.m_type;
    int valid = 0;
    switch (type) {
    case CHBProxyMessage::Response:
        valid = 1;
    case CHBProxyMessage::RequestError:
        setAttributeState(id, valid ? 2 : 1);
        if (valid) {
            switch (id) {
            case 0x80000000:
                m_response0_0 = msg.payload().response0_0();
                m_response0_1 = msg.payload().response0_1();
                m_response0_2 = msg.payload().response0_2();
                m_response0_3 = msg.payload().response0_3();
                break;
            case 0x80000003:
                m_response0_2 = msg.payload().response0_2();
                break;
            case 0x80000001:
                m_response0_0 = msg.payload().response0_0();
                m_response0_1 = msg.payload().response0_1();
                m_response0_2 = msg.payload().response0_2();
                m_response0_3 = msg.payload().response0_3();
                break;
            case 0x80000004:
                m_response0_0 = msg.payload().response0_0();
                m_response4_1 = msg.payload().response4_1();
                m_response4_2 = msg.payload().response4_2();
                m_response0_1 = msg.payload().response0_1();
                m_response0_2 = msg.payload().response0_2();
                m_response0_3 = msg.payload().response0_3();
                break;
            case 0x80000002:
                m_response0_0 = msg.payload().response0_0();
                m_response2_1 = msg.payload().response2_1();
                m_response0_2 = msg.payload().response0_2();
                break;
            }
        }
        break;
    case CHBProxyMessage::RequestRejected:
    case CHBProxyMessage::RequestCancelled: {
        unsigned request = requestMap.m_responseIds[id];
        if (request < 0xc0000000) {
            setAttributeState(request, 1);
            responseId = request;
        }
        break;
    }
    }
    dispatch(responseId, id, type, msg.m_sequence);
}
