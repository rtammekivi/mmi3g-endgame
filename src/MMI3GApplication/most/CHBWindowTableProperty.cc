/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
#pragma interface

class CHBArrayProperty {
public:
    virtual ~CHBArrayProperty();
    virtual void vf08();
    virtual void vf0c();
    virtual void vf10();
    virtual void vf14();
    virtual int functionId();

    int windowCount() __asm__("FUN_08096bcc");
    int client(int index) __asm__("FUN_08096c44");
    int windowId(int index) __asm__("FUN_08096c28");
};

class CHBArrayPropertyList {
public:
    int count() __asm__("FUN_0808ed20");
    CHBArrayProperty *at(int index) __asm__("FUN_0808ed98");
};

class CHBWindowTableProperty {
public:
    void update() __asm__("FUN_08098b40");
    int setFunction(unsigned char position, int functionId) __asm__("FUN_08098ab4");
    int setClient(unsigned char position, int client) __asm__("FUN_08098a24");
    int setWindow(unsigned char position, int windowId) __asm__("FUN_08098994");
    void setPositionCount(int count) __asm__("FUN_080a905e");
    int send() __asm__("FUN_08099b1a");

private:
    int m_0[22];
    CHBArrayPropertyList *m_arrays;
};

void CHBWindowTableProperty::update()
{
    unsigned char position = 0;
    int valid = 1;

    if (!m_arrays)
        return;
    for (int i = 0; i < m_arrays->count(); i++) {
        unsigned short windowId;
        int client;
        int functionId;
        CHBArrayProperty *array = m_arrays->at(i);
        functionId = array->functionId();
        for (int j = 0; j < array->windowCount(); j++) {
            client = array->client(j);
            windowId = array->windowId(j);
            valid = valid && setFunction(position, functionId);
            valid = valid && setClient(position, client);
            valid = valid && setWindow(position, windowId);
            position++;
        }
    }
    if (position <= 1)
        setPositionCount(position);
    if (valid)
        send();
}
