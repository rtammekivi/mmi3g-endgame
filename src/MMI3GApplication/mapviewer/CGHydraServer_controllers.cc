/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer */
#pragma interface

class CGHydraController {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void requestUpdate();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void requestOpen(void *client, const unsigned &handle, void *data, int first, int second);
};

class CSGHydraObject {
public:
    virtual ~CSGHydraObject();

private:
    int m_4[4];
};

class CSGHydraStub {
public:
    virtual ~CSGHydraStub();
    void sendError(unsigned request) __asm__("FUN_08c88194");

private:
    int m_4[161];
};

struct SHydraScope {
    char m_state[4];
};

class CGHydraServer : public CSGHydraObject, public CSGHydraStub {
public:
    void requestUpdate(const unsigned &index) __asm__("FUN_080af488");
    void requestOpen(void *client, const unsigned &handle, void *data, int first, int second) __asm__("FUN_080af65c");

private:
    enum { CONTROLLER_COUNT = 14 };

    CGHydraController *m_controllers[CONTROLLER_COUNT];
};

enum { REQUEST_OPEN = 0x80000007 };

void CGHydraServer::requestUpdate(const unsigned &index)
{
    SHydraScope scope;
    unsigned type = index;
    if (type < CONTROLLER_COUNT) {
        CGHydraController *controller = m_controllers[type];
        if (controller)
            controller->requestUpdate();
    }
}

void CGHydraServer::requestOpen(void *client, const unsigned &handle, void *data, int first, int second)
{
    SHydraScope scope;
    unsigned index = handle >> 24;
    if (index < CONTROLLER_COUNT && m_controllers[index])
        m_controllers[index]->requestOpen(client, handle, data, first, second);
    else
        sendError(REQUEST_OPEN);
}
