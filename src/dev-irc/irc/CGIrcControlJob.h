#ifndef CGIRCCONTROLJOB_H
#define CGIRCCONTROLJOB_H

#pragma interface

#include "GIrcLogs.h"
#include "GIrcTypes.h"

struct CGIrcClient {
    int m_readSize;
    int m_readOffset;
    unsigned int m_available;
    char *m_readBuffer;
    int m_error;
    unsigned int m_commandSize;
    unsigned int m_commandOffset;
    char *m_commandBuffer;
};

struct CGIrcMessageHeader {
    unsigned short length;
    unsigned short sequence;
    unsigned char command;
    unsigned short function;
};

class CGIrcControlJob : public CGIrcLogListener {
public:
    CGIrcControlJob();
    virtual void logged(CGIrcLogBase *log, CGIrcLogEntry *e);
    virtual ~CGIrcControlJob();
    int execute(CGIrcClient *client) __asm__("FUN_08066a3c");
    void trigger() __asm__("FUN_08066068");
    int idle() const { return !m_active && !m_listening; }

private:
    void reportError(int function, int error) __asm__("FUN_08065e54");
    void reportSuccess(int function) __asm__("FUN_08065e92");
    void writeLogs() __asm__("FUN_08065eb8");
    void startSession() __asm__("FUN_08065ee8");
    void stopSession() __asm__("FUN_08065f84");
    void initLogs(int type) __asm__("FUN_08065fec");
    void saveLogs(int type) __asm__("FUN_08066838");
    void listen(int enable, int function) __asm__("FUN_080660c8");
    void sendBlockInfo() __asm__("FUN_080661a8");
    void sendLogFile(int function, int instance, int block) __asm__("FUN_080663e4");
    void startOperation(int function, int parameter) __asm__("FUN_08066920");
    void sendReply() __asm__("FUN_080666fc");

    CGIrcClient *m_client;
    CGIrcMemoryStream m_stream;
    CHBMutex m_mutex;
    CGIrcMessageHeader m_header;
    int m_active;
    unsigned short m_44;
    int m_listening;
};

#endif
