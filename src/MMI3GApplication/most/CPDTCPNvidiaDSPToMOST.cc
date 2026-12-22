/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo toMOSTInfo __asm__("d_09cf6b20");
extern const char unimplementedText[] __asm__("d_095dcef4");

struct CDSPMessage {
    int m_0[2];
    unsigned short m_8;
    unsigned short m_function;
    unsigned char m_operation;
};

class CPDTCPCommunicationNvidiaDSP {
public:
    void processDSPMessageToMOST(const CDSPMessage &message) __asm__("FUN_0873ffc0");

private:
    void processStartProcess(const CDSPMessage &message, unsigned char operation) __asm__("FUN_0873fbc8");
    void processControl(const CDSPMessage &message, unsigned char operation) __asm__("FUN_0873f85c");
    void processStatus(const CDSPMessage &message, unsigned char operation) __asm__("FUN_0873f4e8");
    void processCipherStatus(const CDSPMessage &message, unsigned char operation) __asm__("FUN_0873e1c4");
    void processInfo(const CDSPMessage &message, unsigned char operation) __asm__("FUN_0873d504");
    void processContentKeyProcess(const CDSPMessage &message, unsigned char operation) __asm__("FUN_0873fdc0");
};

void CPDTCPCommunicationNvidiaDSP::processDSPMessageToMOST(const CDSPMessage &message)
{
    CHBTrace trace(&toMOSTInfo);
    unsigned char operation = message.m_operation;
    unsigned short function = message.m_function;
    switch (function) {
    case 289:
        processControl(message, operation);
        break;
    case 290:
        processStatus(message, operation);
        break;
    case 292:
        processInfo(message, operation);
        break;
    case 291:
        processCipherStatus(message, operation);
        break;
    case 293:
        processContentKeyProcess(message, operation);
        break;
    case 288:
        processStartProcess(message, operation);
        break;
    default:
        trace.warning(unimplementedText, function);
        break;
    }
}
