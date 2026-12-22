/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -Isrc/MMI3GApplication/hb */
#pragma interface

class CGTraceMark {
public:
    ~CGTraceMark() {}
};

class CHydraController {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0c();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1c();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2c();
    virtual void vf30();
    virtual void cancel();
    virtual void vf38();
    virtual void vf3c();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void setPosition(const int &client, const unsigned &id, int x, int y, int z);
    virtual void vf50();
};

class CHydraServerStub {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0c();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1c();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2c();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3c();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4c();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5c();
    virtual void vf60();
    virtual void vf64();
    virtual void vf68();
    virtual void vf6c();
    virtual void vf70();
    virtual void vf74();
    virtual void vf78();
    virtual void vf7c();

    void sendError(unsigned error) __asm__("FUN_08c88194");

private:
    int m_data[152];
};

class CHBObject {
public:
    virtual ~CHBObject();

private:
    int m_4[4];
};

class CGHydraServer : public CHBObject, public CHydraServerStub {
public:
    void requestCancel(const unsigned &controller) __asm__("FUN_080af488");
    void requestSetPosition(const int &client, const unsigned &id, int x, int y, int z) __asm__("FUN_080af65c");

private:
    int m_632[9];
    CHydraController *m_controllers[14];
};

void CGHydraServer::requestCancel(const unsigned &controller)
{
    CGTraceMark mark;
    if (controller < 14 && m_controllers[controller])
        m_controllers[controller]->cancel();
}

void CGHydraServer::requestSetPosition(const int &client, const unsigned &id, int x, int y, int z)
{
    CGTraceMark mark;
    unsigned controller = id >> 24;
    if (controller < 14 && m_controllers[controller])
        m_controllers[controller]->setPosition(client, id, x, y, z);
    else
        sendError(0x80000007);
}
