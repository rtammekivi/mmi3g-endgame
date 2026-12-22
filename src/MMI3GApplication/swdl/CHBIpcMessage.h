#ifndef CHBIPCMESSAGE_H
#define CHBIPCMESSAGE_H

class CHBIpcMessage {
public:
    CHBIpcMessage();
    CHBIpcMessage(const CHBIpcMessage &message);
    ~CHBIpcMessage();
    void set(const void *data, unsigned char size, int offset) __asm__("FUN_08f9ea1c");

    unsigned char m_length;
    unsigned char m_data[255];
};

struct CHBIpcCommand {
    const char *m_data;
    int m_code;
    unsigned char m_result;
};

enum {
    ReceiverReady = 25,
    DeviceName = 27,
    StartDiagnosisSession = 31,
    SignatureOk,
    ChecksumOk,
    ModuleActivated,
    SignatureFailed,
    ChecksumFailed,
    UnknownRoutine = 42,
    RequestDownload,
    TransferData,
    TransferExit,
    ECUReset,
    TransferDataRejected = 49,
    ChecksumRejected,
    Rejected
};

extern const CHBIpcCommand ipcCommands[] __asm__("d_0994d488");

#endif
