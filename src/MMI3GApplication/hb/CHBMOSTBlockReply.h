#ifndef CHBMOSTBLOCKREPLY_H
#define CHBMOSTBLOCKREPLY_H

#include "MOSTMessage.h"

enum { OPERATION_GET = 1, OPERATION_ERRORACK = 9, OPERATION_STATUS = 12, OPERATION_ERROR = 15 };

class CHBMOSTBlockInput {
public:
    int readByte(unsigned char &value) __asm__("FUN_0805e960");

private:
    void *m_vtable;
};

class CHBMOSTBlockOutput {
public:
    CHBMOSTBlockOutput &write(const unsigned char &value) __asm__("FUN_0805e97e");

private:
    void *m_vtable;
};

class CHBMOSTBlockStream : public CHBMOSTBlockInput, public CHBMOSTBlockOutput {
public:
    CHBMOSTBlockOutput *out() { return this; }

    int size() const { return m_size; }

    void clear() { m_size = 0; }

    void rewind() { m_position = 0; }
    void reserve(int size) __asm__("FUN_0807db4c");

private:
    int m_8[2];
    int m_size;
    int m_position;
};

struct CHBMOSTBlockHeader {
    unsigned short length() const { return m_length[1] | m_length[0] << 8; }

    void setLength(unsigned short length)
    {
        m_length[0] = length >> 8;
        m_length[1] = length;
    }

    unsigned char operation() const { return m_operation; }

    void setOperation(unsigned char operation) { m_operation = operation; }

    void setInstanceId(unsigned char instanceId) { m_instanceId = instanceId; }

    void setFblockId(unsigned char fblockId) { m_fblockId = fblockId; }

    unsigned char m_deviceId[2];
    unsigned char m_fblockId;
    unsigned char m_instanceId;
    unsigned char m_functionId[2];
    unsigned char m_operation;
    unsigned char m_length[2];
    unsigned short m_10;
};

struct CHBMOSTBlockData {
    void resetTransfer() { m_transferType = 0; }

    CHBMOSTBlockHeader m_header;
    CHBMOSTBlockStream m_stream;
    int m_transferType;
};

struct CHBMOSTBlockSender {
    unsigned short queue() const { return m_queue; }

    unsigned short m_queue;
};

class CHBMOSTRequest {
public:
    static CHBMOSTRequest *create(const CHBMOSTBlockData &data) __asm__("FUN_08065548");
    void post(const CHBThreadAddress &sender, const CHBQueueAddress &receiver) __asm__("FUN_08073964");

    unsigned short senderQueue() const { return m_sender.m_queue; }

    int m_0[6];
    CHBMOSTBlockSender m_sender;
    int m_28[3];
    CHBMOSTBlockData m_data;
};

class CHBMOSTVersionBlock {
public:
    void replyVersion(const CHBMOSTRequest &request) __asm__("FUN_080903cc");

private:
    int m_0;
    unsigned char m_fblockId;
    unsigned char m_instanceId;
    int m_8[41];
    unsigned char m_version[3];
    unsigned char m_ownVersion[3];
};

#endif
