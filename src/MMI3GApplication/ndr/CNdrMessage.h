#ifndef CNDRMESSAGE_H
#define CNDRMESSAGE_H

#pragma interface

#include "CHBString.h"

void *operator new(unsigned) throw() __asm__("FUN_0807e738");

class CNdrPayload {
public:
    CNdrPayload(const CNdrPayload &payload);
    ~CNdrPayload();
    const unsigned char *data() const __asm__("FUN_08f51ad2");
    unsigned short type() const __asm__("FUN_08f51eec");
    int length() const __asm__("FUN_08f51ed4");

private:
    int m_data[4];
};

enum ENdrMessageType {
    NDR_STATUS = 0,
    NDR_ADD_NOTIFICATION = 5,
    NDR_ACKNOWLEDGE = 6,
    NDR_REQUEST_NOTIFICATION = 13,
    NDR_NOTIFICATION_ACCEPTED = 14,
    NDR_REMOVE_NOTIFICATION = 15
};

class CNdrMessage {
public:
    CNdrMessage();
    CNdrMessage(int id, int type);
    CNdrMessage(const CNdrMessage &message);
    virtual ~CNdrMessage();
    virtual int id() const __asm__("FUN_08f51588");
    virtual void setId(int id) __asm__("FUN_08f51598");
    virtual int type() const __asm__("FUN_08f515a8");
    virtual void setType(int type) __asm__("FUN_08f515b8");
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual int setByte(unsigned char value) __asm__("FUN_08f51630");
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual int setInteger(int value) __asm__("FUN_08f516f0");
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual int setFloat(float value) __asm__("FUN_08f51750");
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual int setData(const void *data, int size) __asm__("FUN_08f517c8");
    virtual void vf29();
    virtual const CNdrPayload &payload() const __asm__("FUN_08f517f8");
    virtual void vf31();
    virtual void vf32();
    virtual CNdrMessage &operator=(const CNdrMessage &message);

private:
    int m_id;
    int m_type;
    int m_12;
    int m_payload[4];
};

class CNdrChannel {
public:
    virtual void vf0();
    virtual void vf1();
    virtual int connect(const char *name, const char *fallback);
    virtual int close();
    virtual CNdrMessage request(const CNdrMessage &message);
    virtual int getLibraryVersion(int *major, int *minor, const char **date);
    virtual int getVersion(int *major, int *minor, const char **date);
    virtual int wait(int milliseconds);
    virtual int receive(CNdrMessage &message);
};

CNdrChannel *createNdrChannel() __asm__("FUN_08f539e0");
void destroyNdrChannel(CNdrChannel *channel) __asm__("FUN_08f53930");

#endif
