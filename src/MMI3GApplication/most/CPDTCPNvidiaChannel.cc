/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

class CNvidiaIPCMessage {
public:
    void addChecksum() __asm__("FUN_0873a0ee");

    unsigned char m_0;
    char m_4[256] __attribute__((aligned(4)));
};

class CPDTCPNvidiaDSPCommunicationChannel {
public:
    int write(const void *data, unsigned char size) __asm__("FUN_08739e6c");

private:
    int m_0[12];
};

class CPDTCPCommunicationNvidiaDSP {
public:
    void send(CNvidiaIPCMessage *message) __asm__("FUN_0873cf1c");

private:
    char m_0[92];
    CPDTCPNvidiaDSPCommunicationChannel m_92;
};

void CPDTCPCommunicationNvidiaDSP::send(CNvidiaIPCMessage *message)
{
    message->addChecksum();
    m_92.write(message->m_4, message->m_0 * 4);
}
