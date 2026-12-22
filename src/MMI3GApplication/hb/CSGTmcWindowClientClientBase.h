#pragma interface

#include "CHBClientBase.h"

class CHBClient_080ec4b8;
class CTmcEventList;
class CTmcWindowItems;

class CSGTmcWindowClientClientBaseBroker {
public:
    static CSGTmcWindowClientClientBaseBroker *attach(void *context, CHBListener_093d4d2c *listener) __asm__("FUN_080eb988");
    void detach(CHBClient_080ec4b8 *client) __asm__("FUN_080eba28");
    void removeListener(CHBListener_093d4d2c *listener) __asm__("FUN_080eb9b8");
    void request(int id, CHBClient_080ec4b8 *client) __asm__("FUN_080eba00");
    void cancel(int id, CHBClient_080ec4b8 *client) __asm__("FUN_080eba14");
    int setWindowPane(CHBClient_080ec4b8 *client, const CTmcEventList &events, int first, int offset, int count)
        __asm__("FUN_080ec284");
};

class CHBClient_080ec4b8 {
public:
    CHBClient_080ec4b8();
    virtual ~CHBClient_080ec4b8();
    virtual void onMessage(CHBMessage *msg) = 0;

private:
    int m_4;
    int m_8;
    int m_12;
};

class CSGTmcWindowClientClientBase : public CHBClient_080ec4b8, public CHBListener_093d4d2c {
public:
    CSGTmcWindowClientClientBase(void *context);
    virtual ~CSGTmcWindowClientClientBase();
    virtual void onMessage(CHBMessage *msg) __asm__("FUN_080eb84c");
    virtual int vf3() __asm__("FUN_080eb760");
    virtual int vf4() __asm__("FUN_080eb774");
    virtual int vf5() __asm__("FUN_080eb788");
    virtual int vf6() __asm__("FUN_080eb79c");
    virtual int vf7() __asm__("FUN_080eb7b0");
    virtual int vf8() __asm__("FUN_080eb7c4");
    virtual int vf9() __asm__("FUN_080eb7d8");
    virtual int vf10() __asm__("FUN_080eb7ec");
    virtual int vf11() __asm__("FUN_080eb800");
    virtual void notify1() __asm__("FUN_080eb820");
    virtual void notify2() __asm__("FUN_080eb83c");

    void request(int id, bool start) __asm__("FUN_080eb718");
    int setWindowPane(const CTmcEventList &events, int first, int offset, int count) __asm__("FUN_080dff14");
    void sendChanged() __asm__("FUN_080dff60");
    void sendCount(int count) __asm__("FUN_080dff94");
    void sendDetails(const CTmcWindowItems &items) __asm__("FUN_080dffc8");

private:
    CSGTmcWindowClientClientBaseBroker *m_broker;
    int m_24;
};
