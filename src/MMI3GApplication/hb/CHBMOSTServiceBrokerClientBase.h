#pragma interface

#include "CHBClientBase.h"
#include "CHBMOSTServiceBrokerProxy.h"

enum CHBMOSTAttributeState {
    CHBMOSTAttributeStateMax = 0x7fffffff
};

class CHBMOSTServiceBrokerClientBase : public CHBClient_093d6fb8, public CHBListener_093d4d2c {
public:
    CHBMOSTServiceBrokerClientBase(void *context);
    virtual ~CHBMOSTServiceBrokerClientBase();
    virtual void onMessage(CHBMessage *msg) __asm__("FUN_08089cb8");
    virtual void vf3(const CHBMOSTServiceTable &value, const CHBMOSTAttributeState &state) __asm__("FUN_08089a64");
    virtual void vf4(const CHBMOSTInstanceNotice &value, const CHBMOSTAttributeState &state) __asm__("FUN_08089a78");
    virtual void vf5(const CHBMOSTServiceChangeNotice &value, const CHBMOSTAttributeState &state) __asm__("FUN_08089a8c");
    virtual void vf6(const CHBMOSTServiceChangeNotice &value, const CHBMOSTAttributeState &state) __asm__("FUN_08089aa0");
    virtual void vf7(const CHBMOSTServiceTable &value, const CHBMOSTAttributeState &state) __asm__("FUN_08089ab4");
    virtual void vf8(const CHBMOSTServiceTable &value, const CHBMOSTAttributeState &state) __asm__("FUN_08089ac8");
    virtual void vf9(const CHBMOSTReadyNodes &value, const CHBMOSTAttributeState &state) __asm__("FUN_08089adc");
    virtual void vf10(const CHBMOSTNodeStates &value, const CHBMOSTAttributeState &state) __asm__("FUN_08089af0");
    virtual void vf11(int id) __asm__("FUN_08089b04");
    virtual void vf12(int id) __asm__("FUN_08089b18");
    virtual void vf13(int id) __asm__("FUN_08089b2c");
    virtual void vf14() __asm__("FUN_08089b40");
    virtual void vf15(int id) __asm__("FUN_08089b54");
    virtual void vf16() __asm__("FUN_08089b68");
    virtual void vf17(int id) __asm__("FUN_08089b7c");
    virtual void vf18(int id) __asm__("FUN_08089b90");
    virtual void vf19(int id) __asm__("FUN_08089ba4");
    virtual void vf20(const CHBMOSTServiceTable &services, const CHBMOSTServiceTable &rejected) __asm__("FUN_08089bb8");
    virtual void vf21(const CHBMOSTServiceTable &services, const CHBMOSTServiceTable &rejected) __asm__("FUN_08089bcc");
    virtual void vf22(int id) __asm__("FUN_08089be0");
    virtual void vf23(int id) __asm__("FUN_08089bf4");
    virtual void vf24(int id) __asm__("FUN_08089c08");
    virtual void vf25(int id) __asm__("FUN_08089c1c");
    virtual void vf26(int id) __asm__("FUN_08089c30");
    virtual void vf27(int id) __asm__("FUN_08089c44");
    virtual void vf28(int id) __asm__("FUN_08089c58");
    virtual void vf29(int id) __asm__("FUN_08089c6c");
    virtual void notify1() __asm__("FUN_08089c8c");
    virtual void notify2() __asm__("FUN_08089ca8");

    void request(int id, bool start) __asm__("FUN_08089a1c");

private:
    const CHBMOSTServiceBrokerProxy *proxy() const
    {
        return reinterpret_cast<const CHBMOSTServiceBrokerProxy *>(m_broker);
    }

    CHBMOSTServiceBroker *m_broker;
    int m_24;
};
