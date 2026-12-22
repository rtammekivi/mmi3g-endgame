#ifndef MOSTMESSAGE_H
#define MOSTMESSAGE_H

#include "CPersistencePresCtrl.h"

#pragma interface

class CHBStringList {
public:
    CHBStringList();
    ~CHBStringList();
    int size() const { return m_size; }
    const CHBString &at(int index) const __asm__("FUN_080643b4");

private:
    int m_size;
    int m_capacity;
    CHBString *m_data;
    int m_12;
};

class CHBProcess {
public:
    CHBProcess(int id, int node);

private:
    char m_0[8];
};

class CHBChannel {
public:
    CHBChannel(int id, int node);
    CHBChannel(const CHBChannel &other);
    unsigned short id() const { return m_id; }

private:
    char m_0[4];
    unsigned short m_id;
};

class CMostHeader {
public:
    CMostHeader(int function, int block, int instance, int type, int options, int size);
    ~CMostHeader();

private:
    int m_0[3];
};

class CHBMessage {
public:
    void send(const CHBProcess &process, const CHBChannel &channel) __asm__("FUN_08073964");
};

class CMostPacket {
public:
    CMostPacket(const CMostHeader &header, const CDiagBusData &data, int segment, int options);
    ~CMostPacket();
    CHBMessage *createMessage() const __asm__("FUN_08065548");

private:
    int m_0[11];
};

void findRoles(const CHBString &role, CHBStringList &components) __asm__("FUN_0806d688");
const CHBChannel &findChannel(const char *component, const char *role) __asm__("FUN_0806d6c8");

#endif
