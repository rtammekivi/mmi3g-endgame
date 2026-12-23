#pragma interface

#include "CHBClientBase.h"

class CHBNodePositionAddress {
    unsigned short m_0[2];
};

class CHBNetBlockVersion {
    int m_0[2];
};

class CHBStream {
    int m_0[6];
};

class CHBClient_08dea980;

class CHBNetBlockInformationClientBaseBroker {
public:
    static CHBNetBlockInformationClientBaseBroker *attach(void *context, CHBListener_093d4d2c *listener) __asm__("FUN_08dea1a4");
    void detach(CHBClient_08dea980 *client) __asm__("FUN_08dea274");
    void removeListener(CHBListener_093d4d2c *listener) __asm__("FUN_08dea204");
    void request(int id, CHBClient_08dea980 *client) __asm__("FUN_08dea24c");
    void cancel(int id, CHBClient_08dea980 *client) __asm__("FUN_08dea260");

    int m_0[25];
    unsigned char m_nodeCount;
    int m_networkState;
    CHBNodePositionAddress m_ownAddress;
    CHBNetBlockVersion m_version;
    int m_configuration;
    int m_nodeCountState;
    int m_networkStateState;
    int m_ownAddressState;
    int m_versionState;
    int m_configurationState;
    int m_positionState;
    int m_typeState;
    int m_informationState;
    int m_resultState;
    int m_functionIdState;
    int m_result;
    unsigned short m_functionId;
    unsigned char m_position;
    int m_type;
    CHBStream m_information;
};

class CHBClient_08dea980 {
public:
    CHBClient_08dea980();
    virtual ~CHBClient_08dea980();
    virtual void onMessage(CHBMessage *msg) = 0;

private:
    int m_4;
    int m_8;
    int m_12;
};

class CHBNetBlockInformationClientBase : public CHBClient_08dea980, public CHBListener_093d4d2c {
public:
    CHBNetBlockInformationClientBase(void *context);
    virtual ~CHBNetBlockInformationClientBase();
    virtual void onMessage(CHBMessage *msg) __asm__("FUN_08de956c");
    virtual void nodeCountChanged(const unsigned char &count, const int &state) __asm__("FUN_08de946c");
    virtual void networkStateChanged(const int &networkState, const int &state) __asm__("FUN_08de9480");
    virtual void ownAddressChanged(const CHBNodePositionAddress &address, const int &state) __asm__("FUN_08de9494");
    virtual void versionChanged(const CHBNetBlockVersion &version, const int &state) __asm__("FUN_08de94a8");
    virtual void configurationChanged(const int &configuration, const int &state) __asm__("FUN_08de94bc");
    virtual void requestInformationFailed(int error) __asm__("FUN_08de94d0");
    virtual void responseInformation(const int &result, const unsigned short &functionId, const unsigned char &position, const int &type, const CHBStream &information) __asm__("FUN_08de94e4");
    virtual void requestCancelFailed(int error) __asm__("FUN_08de94f8");
    virtual void requestNotificationFailed(int error) __asm__("FUN_08de950c");
    virtual void responseFailed(int code) __asm__("FUN_08de9520");
    virtual void notify1() __asm__("FUN_08de9540");
    virtual void notify2() __asm__("FUN_08de955c");

    void request(int id, bool start) __asm__("FUN_08de9424");

private:
    CHBNetBlockInformationClientBaseBroker *m_broker;
    int m_24;
};
