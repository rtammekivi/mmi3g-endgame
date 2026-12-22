/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN15CHBMemoryStreamC1Ej=0x0807dc60 _ZN15CHBMemoryStreamD1Ev=0x0807d524 */
#include "CHBString.h"
#include "CHBTrace.h"

extern const CHBTraceInfo sendInfo __asm__("d_09cf6718");
extern const char msgPacketSize[] __asm__("s_095da0f8");
extern const char msgTooLarge[] __asm__("s_095da130");
extern const char msgReady[] __asm__("s_095da174");
extern const char msgBlockClose[] __asm__("s_095da1b0");
extern const char msgBlockHold[] __asm__("s_095da1f8");
extern const char msgSingleClose[] __asm__("s_095da240");
extern const char msgSingleHold[] __asm__("s_095da290");
extern const char msgDefault[] __asm__("s_095da2e0");
extern const char msgDataFailed[] __asm__("s_095da33c");
extern const char msgSendFailed[] __asm__("s_095da378");

class CHBOutputStream {
public:
    CHBOutputStream &operator<<(const unsigned char &value) __asm__("FUN_0805e97e");

private:
    int m_0;
};

class CHBInputStream {
private:
    int m_0;
};

class CHBMemoryStream : public CHBInputStream, public CHBOutputStream {
public:
    CHBMemoryStream(unsigned size);
    ~CHBMemoryStream();

private:
    int m_8[4];
};

struct CMostMessage {
    int m_0[9];
    int m_36;
};

class CMostSendProperty {
public:
    unsigned packetSize() __asm__("FUN_0874d428");
    unsigned packets() __asm__("FUN_0874d444");
    int ackMode() __asm__("FUN_0874d460");
    int connection() __asm__("FUN_0874d47c");
    int setData(const CHBMemoryStream &data) __asm__("FUN_0874d498");
    void setSource(int source) __asm__("FUN_08099c64");
    void setError(int error) __asm__("FUN_08099cbe");
    void setResult(int result, int value) __asm__("FUN_08099cfe");
    int send() __asm__("FUN_08099b1a");
};

class CPEnhancedTestabilityDevImpl {
private:
    void onSendStart(const CMostMessage &message, CMostSendProperty *property) __asm__("FUN_087395c4");
    void sendError(int error) __asm__("FUN_08739594");
};

void CPEnhancedTestabilityDevImpl::onSendStart(const CMostMessage &message, CMostSendProperty *property)
{
    CHBTrace trace(&sendInfo);
    unsigned packetSize = property->packetSize();
    unsigned packets = property->packets();
    unsigned size = packets * packetSize;
    trace.info(msgPacketSize, packetSize, packets, size);
    if (size > 32767) {
        trace.info(msgTooLarge, size);
        sendError(11);
    } else {
        CHBMemoryStream stream(size);
        if (size) {
            for (unsigned short packet = 0; packet < packets; packet++) {
                for (unsigned char value = 0; value < packetSize; value++)
                    stream << value;
            }
        }
        trace.info(msgReady);
        switch (property->ackMode()) {
        case 1:
            if (property->connection() == 1) {
                property->setResult(17, 22);
                trace.info(msgBlockClose);
            } else {
                property->setResult(17, 0);
                trace.info(msgBlockHold);
            }
            break;
        case 2:
            if (property->connection() == 1) {
                property->setResult(18, 22);
                trace.info(msgSingleClose);
            } else {
                property->setResult(18, 0);
                trace.info(msgSingleHold);
            }
            break;
        default:
            property->setError(1);
            if (trace.isEnabled(64))
                trace.debug(msgDefault, property->packets(), property->packetSize());
            break;
        }
        if (size) {
            property->setSource(message.m_36);
            if (!property->setData(stream)) {
                trace.error(msgDataFailed);
                sendError(11);
            }
            if (!property->send()) {
                trace.error(msgSendFailed);
                sendError(11);
            }
        }
    }
}
