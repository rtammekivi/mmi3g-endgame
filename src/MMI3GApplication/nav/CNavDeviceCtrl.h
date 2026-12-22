#ifndef CNAVDEVICECTRL_H
#define CNAVDEVICECTRL_H

#pragma interface

#include "CHBTrace.h"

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

struct CMostEvent;

class CMostEventClient {
public:
    CMostEventClient();
    virtual ~CMostEventClient();
    virtual void processEvent(const CMostEvent &event);

private:
    int m_4[3];
};

struct SNCUpdateEvent;

class CNavFblockProperty {
public:
    int send() __asm__("FUN_08099b1a");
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

class CNavigationMostFblock {
public:
    CSpeechVolumeProperty &speechVolume() { return *(CSpeechVolumeProperty *)(m_0 + 0xa4b4); }
    CSpeechStatusProperty &speechStatus() { return *(CSpeechStatusProperty *)(m_0 + 0xa1bc); }
    void unregisterClient(CMostEventClient *client) __asm__("FUN_0808fecc");

private:
    char m_0[84880];
};

CNavigationMostFblock *getNavigationFblock(int instance, CMostEventClient *client, int reserved) __asm__("FUN_081bb6bc");

#endif
