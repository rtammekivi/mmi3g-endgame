/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c memset=0x0804b7cc sprintf=0x0804bf58 strcat=0x0804a8ec */
#include "CHBTrace.h"

extern const CHBTraceInfo messageInfo __asm__("d_09cf6b2c");
extern const char receivedText[] __asm__("d_095dcf48");
extern const char byteFormat[] __asm__("d_095dcf78");
extern const char lineFormat[] __asm__("d_095dcf80");

extern "C" int sprintf(char *buffer, const char *format, ...);
extern "C" char *strcat(char *text, const char *tail);

const char *dtcpFunctionName(int function) __asm__("FUN_0873cc40");
const char *opTypeName(int type) __asm__("FUN_0873cd58");

struct CDSPMessage {
    unsigned char length() const { return m_words << 2; }

    unsigned char m_words;
    char m_1[7];
    signed char m_block;
    unsigned char m_instance;
    unsigned short m_function;
    unsigned char m_operation;
};

struct CDSPFrame {
    int m_0[5];
    CDSPMessage m_20;
};

class CPDTCPCommunicationNvidiaDSP {
public:
    void processDSPMessage(const CDSPFrame &frame) __asm__("FUN_08740098");

private:
    void processDSPMessageToMOST(const CDSPMessage &message) __asm__("FUN_0873ffc0");
    void processDSPMessageInternally(const CDSPMessage &message) __asm__("FUN_0873d028");
};

void CPDTCPCommunicationNvidiaDSP::processDSPMessage(const CDSPFrame &frame)
{
    CHBTrace trace(&messageInfo);
    const CDSPMessage &message = frame.m_20;
    if (trace.isEnabled(64))
{
        unsigned char length = message.length();
        unsigned char block = frame.m_20.m_block;
        unsigned char instance = frame.m_20.m_instance;
        const char *function = dtcpFunctionName(frame.m_20.m_function);
        const char *type = opTypeName(frame.m_20.m_operation);
        trace.debug(receivedText, length, block, instance, function, type);
    }
    char line[128] = { 0 };
    char byte[4] = { 0 };
    const unsigned char *data = (const unsigned char *)&message + 4;
    unsigned char i;
    for (i = 0; i < message.length(); i++) {
        sprintf(byte, byteFormat, data[i]);
        strcat(line, byte);
        if ((i & 31) == 31) {
            trace.info(lineFormat, line);
            line[0] = 0;
        }
    }
    if (i & 31)
        trace.info(lineFormat, line);
    if (message.m_block != -15)
        processDSPMessageToMOST(message);
    else
        processDSPMessageInternally(message);
}
