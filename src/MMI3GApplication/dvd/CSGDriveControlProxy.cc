/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CHBProxy.h"

extern CHBProxyRequestMap requestMap __asm__("d_09cdc384");

struct CDriveControlResponse3Value3 {
    CDriveControlResponse3Value3 &operator=(const CDriveControlResponse3Value3 &v) __asm__("FUN_08f6fa80");
    char m_0[40];
};

struct CDriveControlResponse1 {
    CDriveControlResponse1 &operator=(const CDriveControlResponse1 &v) __asm__("FUN_08f6fce8");
    char m_0[44];
};

class CSGDriveControlPayload {
public:
    const int &response3_0() const { return m_response3_0; }
    const int &response3_1() const { return m_response3_1; }
    const int &response3_2() const { return m_response3_2; }
    const CDriveControlResponse3Value3 &response3_3() const { return m_response3_3; }
    const int &response0_0() const { return m_response0_0; }
    const int &response0_1() const { return m_response0_1; }
    const int &response0_2() const { return m_response0_2; }
    const CDriveControlResponse1 &response1() const { return m_response1; }
    const int &response2() const { return m_response2; }

private:
    int m_response3_0;
    int m_response3_1;
    int m_response3_2;
    CDriveControlResponse3Value3 m_response3_3;
    int m_response0_0;
    int m_response0_1;
    int m_response0_2;
    CDriveControlResponse1 m_response1;
    int m_response2;
};

class CSGDriveControlProxyMessage : public CHBProxyMessage {
public:
    const CSGDriveControlPayload &payload() const { return m_payload; }

private:
    CSGDriveControlPayload m_payload;
};

class CSGDriveControlProxy : public CHBProxy {
public:
    void handleMessage(const CSGDriveControlProxyMessage &msg) __asm__("FUN_0844a65c");

private:
    char m_pad100[36];
    int m_response3_0;
    int m_response3_1;
    int m_response3_2;
    CDriveControlResponse3Value3 m_response3_3;
    int m_response0_0;
    int m_response0_1;
    int m_response0_2;
    CDriveControlResponse1 m_response1;
    int m_response2;
};

void CSGDriveControlProxy::handleMessage(const CSGDriveControlProxyMessage &msg)
{
    unsigned type = msg.m_type;
    unsigned id = msg.m_id;
    unsigned responseId = id;
    int valid = 0;
    switch (type) {
    case CHBProxyMessage::Response:
        valid = 1;
    case CHBProxyMessage::RequestError:
        setAttributeState(id, valid ? 2 : 1);
        if (valid) {
            switch (id) {
            case 0x80000003:
                m_response3_0 = msg.payload().response3_0();
                m_response3_1 = msg.payload().response3_1();
                m_response3_2 = msg.payload().response3_2();
                m_response3_3 = msg.payload().response3_3();
                break;
            case 0x80000000:
                m_response0_0 = msg.payload().response0_0();
                m_response0_1 = msg.payload().response0_1();
                m_response0_2 = msg.payload().response0_2();
                break;
            case 0x80000001:
                m_response1 = msg.payload().response1();
                break;
            case 0x80000002:
                m_response2 = msg.payload().response2();
                break;
            case 0x80000004:
                m_response0_2 = msg.payload().response0_2();
                break;
            case 0x80000005: {
                int unused = msg.m_sequence;
                break;
            }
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
