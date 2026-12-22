#ifndef CNAVDEVICECTRL_H
#define CNAVDEVICECTRL_H

#pragma interface

#include "CHBTrace.h"
#include "../most/CMostProperty.h"

class CHBObject {
public:
    CHBObject();
    virtual ~CHBObject();

private:
    int m_4[4];
};

class CMostNotificationClient {
public:
    CMostNotificationClient();
    virtual ~CMostNotificationClient();
    virtual void n2();
    virtual void n3();
    virtual void n4();
    virtual void n5();

private:
    int m_4[26];
};

struct CMostEventMessage : public CMostMessage {
    int m_session;
    int m_device;
};

struct CMostEvent {
    int m_0[5];
    CMostEventMessage m_message;
};

class CMostHandle {
public:
    CMostHandle();
    CMostHandle(int session, int device, int sender);
    ~CMostHandle();
    int target() const { return m_target; }

private:
    int m_target;
    int m_device;
    int m_session;
};

class CMostEventClient {
public:
    CMostEventClient();
    virtual ~CMostEventClient();
    virtual void processEvent(const CMostEvent &event);

private:
    int m_4[3];
};

struct SNCUpdate {
    int m_0[2];
    unsigned m_id;
};

struct SNCUpdateEvent {
    int m_0[5];
    SNCUpdate m_update;
};

class CNavFblockProperty {
public:
    int send() __asm__("FUN_08099b1a");
    void sendResult() __asm__("FUN_080adce0");
    void setTarget(int target) __asm__("FUN_08099c64");
    void addClient(int device) __asm__("FUN_080a0760");
    void removeClient(int device) __asm__("FUN_080a06fc");
    void sendError(int target, unsigned char code, const CMostPayload &data) __asm__("FUN_08defd68");
};

class CSpeechVolumeProperty : public CNavFblockProperty {
public:
    int setVolume(unsigned char volume) __asm__("FUN_08e07a90");
};

class CSpeechStatusProperty : public CNavFblockProperty {
public:
    int setActive(int active) __asm__("FUN_08e076d0");
    int setState(int state) __asm__("FUN_08e07678");
};

class CSpeechSpeakersProperty : public CNavFblockProperty {
};

class CSpeechOutputProperty : public CNavFblockProperty {
};

class CSpeechTestProperty : public CNavFblockProperty {
public:
    int setResult(unsigned short result) __asm__("FUN_08e19230");
};

class CNavigationMostFblock {
public:
    CSpeechVolumeProperty &speechVolume() { return *(CSpeechVolumeProperty *)(m_0 + 0xa4b4); }
    CSpeechSpeakersProperty &speechSpeakers() { return *(CSpeechSpeakersProperty *)(m_0 + 0x9fe4); }
    CSpeechOutputProperty &speechOutput() { return *(CSpeechOutputProperty *)(m_0 + 0xa338); }
    CSpeechTestProperty &speechTest() { return *(CSpeechTestProperty *)(m_0 + 0x133d4); }
    CSpeechStatusProperty &speechStatus() { return *(CSpeechStatusProperty *)(m_0 + 0xa1bc); }
    void unregisterClient(CMostEventClient *client) __asm__("FUN_0808fecc");

private:
    char m_0[84880];
};

CNavigationMostFblock *getNavigationFblock(int instance, CMostEventClient *client, int reserved) __asm__("FUN_081bb6bc");

#endif
