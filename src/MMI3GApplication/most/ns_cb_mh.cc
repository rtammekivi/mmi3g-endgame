/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-implicit-templates -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _Znwj=0x0807e738 _ZdaPv=0x0807e79c sprintf=0x0804bf58 _ZN12CGNalMessageC1Ev=0x0808cd14 _ZN20CGNalTransmitMessageC1ERK12CGNalAddressRK15CGNalDataStreamii=0x0808cd48 _ZN12CGNalAddressC1Etiiiii=0x0808d18c _ZN12CGNalAddressD1Ev=0x0808d21c _ZN15CGNalDataStreamC1Ei=0x0807dc60 _ZN15CGNalDataStreamD1Ev=0x0807d524 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "HBNal.h"
#include "CHBTrace.h"

enum {
    TRANSMITTED = 0x10,
    TRANSMIT_FAILED = 0x11,
    KILLED = 0x12,
    RECEIVE_FAILED = 0x13,
    RECEIVED = 0xff
};

struct MhpHeader {
    unsigned short m_address;
    unsigned char m_fblock;
    unsigned char m_instance;
    unsigned short m_function;
    unsigned char m_operation;
};

struct MhpConnection {
    unsigned short m_address;
    unsigned char m_fblock;
    unsigned char m_instance;
    unsigned short m_function;
    unsigned char m_operation;
};

struct MhpTransmitTelegram {
    char m_0[46];
    MhpHeader m_header;
    unsigned short m_length;
    unsigned char *m_data;
    unsigned char m_type;
};

struct MhpReceiveTelegram {
    char m_0[27];
    unsigned char m_segment;
    char m_28[6];
    MhpHeader m_header;
    unsigned short m_length;
    unsigned char *m_data;
};

struct MhpTransmitFrame {
    char m_0[2];
    unsigned short m_size;
    unsigned char m_target[2];
    unsigned char m_source[2];
    unsigned char m_control;
    unsigned char m_sequence;
    char m_10[2];
    unsigned char m_data[1010];
    unsigned char m_type;
};

struct MhpReceiveFrame {
    char m_0[4];
    unsigned short m_size;
    char m_6[2];
    unsigned char m_target[2];
    unsigned char m_source[2];
    unsigned char m_control;
    unsigned char m_sequence;
    char m_14[2];
    unsigned char m_data[1010];
    unsigned char m_type;
};

struct CGNalCallbacks {
    int (*m_0)(int event);
    void (*m_onReceived)(CGNalMessage *message);
    void (*m_onTransmitted)(CGNalMessage *message);
};

class CGNalAddress {
public:
    CGNalAddress(unsigned short address, int fblock, int instance, int function, int operation, int length);
    ~CGNalAddress();

private:
    int m_0[3];
};

class CGNalDataStream {
public:
    CGNalDataStream(int size);
    ~CGNalDataStream();

private:
    int m_0[6];
};

class CGNalTransmitMessage : public CGNalMessage {
public:
    CGNalTransmitMessage(const CGNalAddress &address, const CGNalDataStream &data, int type, int status);
};

extern "C" int sprintf(char *text, const char *format, ...);

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
int closeMhpConnection(MhpConnection *header, int mode) __asm__("FUN_093b91d8");

extern const CGNalCallbacks *nalCallbacks __asm__("d_09a5f9b8");
extern char traceBuffer[] __asm__("d_09da9dc8");
extern const CHBTraceInfo traceReceiveFrame __asm__("d_09da9d74");
extern const CHBTraceInfo traceTransmitFrame __asm__("d_09da9d80");
extern const CHBTraceInfo traceTransmitStatus __asm__("d_09da9d98");
extern const CHBTraceInfo traceReceiveConnection __asm__("d_09da9da4");
extern const CHBTraceInfo traceReceiveComplete __asm__("d_09da9db0");
extern const CHBTraceInfo traceTransmitConnection __asm__("d_09da9dbc");
extern const char fileName[] __asm__("s_09a27ec0");
extern const char textTransmitStatus[] __asm__("s_09a27ed0");
extern const char textTransmitSuccess[] __asm__("s_09a27f48");
extern const char textTransmitNotAcknowledged[] __asm__("s_09a27f80");
extern const char textTransmitKilled[] __asm__("s_09a27fb8");
extern const char textTransmitNoConnection[] __asm__("s_09a27ff4");
extern const char textTransmitPriority[] __asm__("s_09a28030");
extern const char textTransmitScale[] __asm__("s_09a28068");
extern const char textTransmitNoBuffer[] __asm__("s_09a280a4");
extern const char textTransmitToken[] __asm__("s_09a280e0");
extern const char textTransmitNoFunction[] __asm__("s_09a2811c");
extern const char textTransmitLengthZero[] __asm__("s_09a28154");
extern const char textTransmitEndReady[] __asm__("s_09a2818c");
extern const char textTransmitKilledByReceiver[] __asm__("s_09a281c4");
extern const char textTransmitBusy[] __asm__("s_09a281fc");
extern const char textTransmitKilledByTransmitter[] __asm__("s_09a28234");
extern const char textTransmitUnknownStatus[] __asm__("s_09a2826c");
extern const char textTransmitted[] __asm__("s_09a282a4");
extern const char textCloseFailed[] __asm__("s_09a28304");
extern const char textClosed[] __asm__("s_09a28370");
extern const char textTransmitFailed[] __asm__("s_09a283b4");
extern const char textTransmitConnectionBuildStart[] __asm__("s_09a28420");
extern const char textTransmitConnectionBuildReady[] __asm__("s_09a2848c");
extern const char textTransmitConnectionBuildError[] __asm__("s_09a284f8");
extern const char textTransmitConnectionEndStart[] __asm__("s_09a28564");
extern const char textTransmitConnectionEndReady[] __asm__("s_09a285d0");
extern const char textTransmitConnectionKilled[] __asm__("s_09a2863c");
extern const char textTransmitConnectionError[] __asm__("s_09a286a4");
extern const char textTransmitConnectionNoBuffer[] __asm__("s_09a2870c");
extern const char textTransmitConnectionTokenError[] __asm__("s_09a28778");
extern const char textTransmitConnectionLengthZero[] __asm__("s_09a287e4");
extern const char textTransmitConnectionBusy[] __asm__("s_09a28850");
extern const char textTransmitConnectionHoldActive[] __asm__("s_09a288b8");
extern const char textTransmitConnectionHoldPassive[] __asm__("s_09a28924");
extern const char textTransmitConnectionContinue[] __asm__("s_09a28990");
extern const char textTransmitConnectionProgress[] __asm__("s_09a289fc");
extern const char textTransmitConnectionUnknown[] __asm__("s_09a28a68");
extern const char textFirstSegment[] __asm__("s_09a28ac8");
extern const char textMiddleSegment[] __asm__("s_09a28b04");
extern const char textLastSegment[] __asm__("s_09a28b44");
extern const char textUnsegmented[] __asm__("s_09a28b80");
extern const char textReceiveClosed[] __asm__("s_09a28bbc");
extern const char textReceiveNoNullFrame[] __asm__("s_09a28bec");
extern const char textReceiveDataMissed[] __asm__("s_09a28c60");
extern const char textReceiveNotReady[] __asm__("s_09a28cd4");
extern const char textReceiveKilledByTransmitter[] __asm__("s_09a28d48");
extern const char textReceiveNoTelegramBuffer[] __asm__("s_09a28dc0");
extern const char textReceiveCanceled[] __asm__("s_09a28e3c");
extern const char textReceiveUnknownStatus[] __asm__("s_09a28ed4");
extern const char textReceiveConnectionBuffer[] __asm__("s_09a28f18");
extern const char textReceiveConnectionTable[] __asm__("s_09a28f7c");
extern const char textReceiveConnectionPriority[] __asm__("s_09a28fe4");
extern const char textReceiveConnectionBuildStart[] __asm__("s_09a2904c");
extern const char textReceiveConnectionBuildReady[] __asm__("s_09a290b8");
extern const char textReceiveConnectionError[] __asm__("s_09a29124");
extern const char textReceiveConnectionKilled[] __asm__("s_09a2918c");
extern const char textReceiveConnectionEnd[] __asm__("s_09a291f4");
extern const char textReceiveConnectionNoBuffer[] __asm__("s_09a2925c");
extern const char textReceiveConnectionHoldActive[] __asm__("s_09a292c8");
extern const char textReceiveConnectionHoldPassive[] __asm__("s_09a29334");
extern const char textReceiveConnectionContinue[] __asm__("s_09a293a0");
extern const char textReceiveConnectionProgress[] __asm__("s_09a2940c");
extern const char textReceiveConnectionUnknown[] __asm__("s_09a29478");
extern const char textTelegram[] __asm__("s_09a294e8");
extern const char textTransmitTelegram[] __asm__("s_09a29518");
extern const char textByte[] __asm__("s_09a2954c");
extern const char textBytes[] __asm__("s_09a29554");
extern const char textReceiveTelegram[] __asm__("s_09a2955c");

static inline bool isPresent(const void *data)
{
    return data != 0;
}

int mhpTxStatus(unsigned status, MhpTransmitTelegram *telegram) __asm__("FUN_093c8aec");
int mhpTxStatus(unsigned status, MhpTransmitTelegram *telegram)
{
    CHBTrace trace(&traceTransmitStatus);
    if (!telegram) {
        hbAssertFailed(73, fileName);
    } else {
        trace.info(textTransmitStatus, status, telegram->m_header.m_address, telegram->m_header.m_fblock, telegram->m_header.m_instance, telegram->m_header.m_function, telegram->m_header.m_operation, telegram->m_length);
        CGNalAddress address(telegram->m_header.m_address, telegram->m_header.m_fblock, telegram->m_header.m_instance, telegram->m_header.m_function, telegram->m_header.m_operation, 0);
        int result = TRANSMIT_FAILED;
        switch (status) {
        case 0x0:
            trace.info(textTransmitSuccess);
            result = TRANSMITTED;
            break;
        case 0x1:
            trace.error(textTransmitNotAcknowledged);
            break;
        case 0x2:
            trace.error(textTransmitKilled);
            break;
        case 0x3:
            trace.error(textTransmitNoConnection);
            break;
        case 0x4:
            trace.info(textTransmitPriority);
            break;
        case 0x5:
            trace.error(textTransmitScale);
            break;
        case 0x6:
            trace.error(textTransmitNoBuffer);
            break;
        case 0x7:
            trace.error(textTransmitToken);
            break;
        case 0x9:
            trace.error(textTransmitNoFunction);
            break;
        case 0x21:
            trace.error(textTransmitLengthZero);
            break;
        case 0x22:
            result = TRANSMITTED;
            trace.info(textTransmitEndReady);
            break;
        case 0x23:
            result = KILLED;
            trace.info(textTransmitKilledByReceiver);
            break;
        case 0x24:
            trace.error(textTransmitBusy);
            break;
        case 0x8:
            trace.info(textTransmitKilledByTransmitter);
            result = KILLED;
            break;
        default:
            trace.error(textTransmitUnknownStatus);
            break;
        }
        if (result == TRANSMITTED) {
            if (telegram->m_type == 0) {
                telegram->m_type = 0xff;
                CGNalMessage *message = new CGNalTransmitMessage(address, CGNalDataStream(0), 1, result);
                trace.info(textTransmitted);
                nalCallbacks->m_onTransmitted(message);
            } else if (telegram->m_type == 0x16) {
                telegram->m_type = 0xff;
                MhpConnection header;
                header.m_address = telegram->m_header.m_address;
                header.m_fblock = telegram->m_header.m_fblock;
                header.m_instance = telegram->m_header.m_instance;
                header.m_function = telegram->m_header.m_function;
                header.m_operation = telegram->m_header.m_operation;
                if (closeMhpConnection(&header, 0))
                    trace.error(textCloseFailed, telegram->m_header.m_fblock);
                else
                    trace.info(textClosed, telegram->m_header.m_fblock);
            }
        } else {
            CGNalMessage *message = new CGNalTransmitMessage(address, CGNalDataStream(0), 1, result);
            trace.info(textTransmitFailed);
            nalCallbacks->m_onTransmitted(message);
        }
        if (isPresent(telegram->m_data) & 1) {
            delete[] telegram->m_data;
            telegram->m_data = 0;
        }
    }
    return 0;
}

int mhpTxConStatus(int status, const MhpTransmitTelegram *telegram) __asm__("FUN_093c8e7c");
int mhpTxConStatus(int status, const MhpTransmitTelegram *telegram)
{
    CHBTrace trace(&traceTransmitConnection);
    switch (status) {
    case 0x10:
        trace.info(textTransmitConnectionBuildStart, telegram->m_header.m_fblock, telegram->m_header.m_instance, telegram->m_header.m_function, telegram->m_header.m_operation);
        break;
    case 0x11:
        trace.info(textTransmitConnectionBuildReady, telegram->m_header.m_fblock, telegram->m_header.m_instance, telegram->m_header.m_function, telegram->m_header.m_operation);
        break;
    case 0x12:
        trace.error(textTransmitConnectionBuildError, telegram->m_header.m_fblock, telegram->m_header.m_instance, telegram->m_header.m_function, telegram->m_header.m_operation);
        break;
    case 0x21:
        trace.info(textTransmitConnectionEndStart, telegram->m_header.m_fblock, telegram->m_header.m_instance, telegram->m_header.m_function, telegram->m_header.m_operation);
        break;
    case 0x22:
        trace.info(textTransmitConnectionEndReady, telegram->m_header.m_fblock, telegram->m_header.m_instance, telegram->m_header.m_function, telegram->m_header.m_operation);
        break;
    case 0x30:
        trace.info(textTransmitConnectionKilled, telegram->m_header.m_fblock, telegram->m_header.m_instance, telegram->m_header.m_function, telegram->m_header.m_operation);
        break;
    case 0x40:
        trace.error(textTransmitConnectionError, telegram->m_header.m_fblock, telegram->m_header.m_instance, telegram->m_header.m_function, telegram->m_header.m_operation);
        break;
    case 0x50:
        trace.error(textTransmitConnectionNoBuffer, telegram->m_header.m_fblock, telegram->m_header.m_instance, telegram->m_header.m_function, telegram->m_header.m_operation);
        break;
    case 0x60:
        trace.error(textTransmitConnectionTokenError, telegram->m_header.m_fblock, telegram->m_header.m_instance, telegram->m_header.m_function, telegram->m_header.m_operation);
        break;
    case 0x70:
        trace.error(textTransmitConnectionLengthZero, telegram->m_header.m_fblock, telegram->m_header.m_instance, telegram->m_header.m_function, telegram->m_header.m_operation);
        break;
    case 0x71:
        trace.error(textTransmitConnectionBusy, telegram->m_header.m_fblock, telegram->m_header.m_instance, telegram->m_header.m_function, telegram->m_header.m_operation);
        break;
    case 1:
        trace.info(textTransmitConnectionHoldActive, telegram->m_header.m_fblock, telegram->m_header.m_instance, telegram->m_header.m_function, telegram->m_header.m_operation);
        break;
    case 2:
        trace.info(textTransmitConnectionHoldPassive, telegram->m_header.m_fblock, telegram->m_header.m_instance, telegram->m_header.m_function, telegram->m_header.m_operation);
        break;
    case 3:
        trace.info(textTransmitConnectionContinue, telegram->m_header.m_fblock, telegram->m_header.m_instance, telegram->m_header.m_function, telegram->m_header.m_operation);
        break;
    case 4:
        trace.info(textTransmitConnectionProgress, telegram->m_header.m_fblock, telegram->m_header.m_instance, telegram->m_header.m_function, telegram->m_header.m_operation);
        break;
    default:
        trace.error(textTransmitConnectionUnknown, telegram->m_header.m_fblock, telegram->m_header.m_instance, telegram->m_header.m_function, telegram->m_header.m_operation);
        break;
    }
    return 0;
}

void mhpRxComplete(unsigned status, MhpReceiveTelegram *telegram) __asm__("FUN_093c91dc");
void mhpRxComplete(unsigned status, MhpReceiveTelegram *telegram)
{
    CHBTrace trace(&traceReceiveComplete);
    if (!telegram) {
        hbAssertFailed(285, fileName);
    } else {
        CGNalMessage *message = new CGNalMessage;
        if (!message) {
            hbAssertFailed(305, fileName);
        } else {
            CGNalStream &data = message->m_data;
            message->setDeviceId(telegram->m_header.m_address);
            message->setFblock(telegram->m_header.m_fblock);
            message->setInstance(telegram->m_header.m_instance);
            message->setFunctionId(telegram->m_header.m_function);
            message->setOperation(telegram->m_header.m_operation);
            message->m_type = 2;
            switch (status) {
            case 0:
                message->m_retries = RECEIVED;
                switch (telegram->m_segment) {
                case 1:
                    trace.info(textFirstSegment);
                    message->m_type = 3;
                    break;
                case 2:
                    trace.info(textMiddleSegment);
                    message->m_type = 4;
                    break;
                case 3:
                    trace.info(textLastSegment);
                    message->m_type = 5;
                    break;
                default:
                    trace.info(textUnsegmented);
                    break;
                }
                message->setLength(telegram->m_length);
                if (telegram->m_length)
                    data.append(telegram->m_data, telegram->m_length);
                break;
            case 0x10:
                message->m_retries = KILLED;
                trace.info(textReceiveClosed);
                break;
            case 0x1:
                message->m_retries = RECEIVE_FAILED;
                trace.error(textReceiveNoNullFrame);
                break;
            case 0x2:
                message->m_retries = RECEIVE_FAILED;
                trace.error(textReceiveDataMissed);
                break;
            case 0x3:
                message->m_retries = RECEIVE_FAILED;
                trace.error(textReceiveNotReady);
                break;
            case 0x4:
                message->m_retries = RECEIVE_FAILED;
                trace.error(textReceiveKilledByTransmitter);
                break;
            case 0x5:
                message->m_retries = RECEIVE_FAILED;
                trace.error(textReceiveNoTelegramBuffer);
                break;
            case 0x6:
                message->m_retries = RECEIVE_FAILED;
                trace.error(textReceiveCanceled);
                break;
            default:
                message->m_retries = RECEIVE_FAILED;
                trace.error(textReceiveUnknownStatus, status);
                break;
            }
            nalCallbacks->m_onReceived(message);
        }
        if (telegram->m_data) {
            delete[] telegram->m_data;
            telegram->m_data = 0;
        }
    }
}

int mhpRxConStatus(int status, const MhpReceiveTelegram *telegram) __asm__("FUN_093c9454");
int mhpRxConStatus(int status, const MhpReceiveTelegram *telegram)
{
    CHBTrace trace(&traceReceiveConnection);
    switch (status) {
    case 0x20:
        trace.info(textReceiveConnectionBuffer, telegram->m_header.m_fblock, telegram->m_header.m_instance, telegram->m_header.m_function, telegram->m_header.m_operation);
        break;
    case 0x21:
        trace.info(textReceiveConnectionTable, telegram->m_header.m_fblock, telegram->m_header.m_instance, telegram->m_header.m_function, telegram->m_header.m_operation);
        break;
    case 0x22:
        trace.info(textReceiveConnectionPriority, telegram->m_header.m_fblock, telegram->m_header.m_instance, telegram->m_header.m_function, telegram->m_header.m_operation);
        break;
    case 0x10:
        trace.info(textReceiveConnectionBuildStart, telegram->m_header.m_fblock, telegram->m_header.m_instance, telegram->m_header.m_function, telegram->m_header.m_operation);
        break;
    case 0x11:
        trace.info(textReceiveConnectionBuildReady, telegram->m_header.m_fblock, telegram->m_header.m_instance, telegram->m_header.m_function, telegram->m_header.m_operation);
        break;
    case 0x40:
        trace.error(textReceiveConnectionError, telegram->m_header.m_fblock, telegram->m_header.m_instance, telegram->m_header.m_function, telegram->m_header.m_operation);
        break;
    case 0x30:
        trace.error(textReceiveConnectionKilled, telegram->m_header.m_fblock, telegram->m_header.m_instance, telegram->m_header.m_function, telegram->m_header.m_operation);
        break;
    case 0x50:
        trace.info(textReceiveConnectionEnd, telegram->m_header.m_fblock, telegram->m_header.m_instance, telegram->m_header.m_function, telegram->m_header.m_operation);
        break;
    case 0x60:
        trace.error(textReceiveConnectionNoBuffer, telegram->m_header.m_fblock, telegram->m_header.m_instance, telegram->m_header.m_function, telegram->m_header.m_operation);
        break;
    case 1:
        trace.info(textReceiveConnectionHoldActive, telegram->m_header.m_fblock, telegram->m_header.m_instance, telegram->m_header.m_function, telegram->m_header.m_operation);
        break;
    case 2:
        trace.info(textReceiveConnectionHoldPassive, telegram->m_header.m_fblock, telegram->m_header.m_instance, telegram->m_header.m_function, telegram->m_header.m_operation);
        break;
    case 3:
        trace.info(textReceiveConnectionContinue, telegram->m_header.m_fblock, telegram->m_header.m_instance, telegram->m_header.m_function, telegram->m_header.m_operation);
        break;
    case 4:
        trace.info(textReceiveConnectionProgress, telegram->m_header.m_fblock, telegram->m_header.m_instance, telegram->m_header.m_function, telegram->m_header.m_operation);
        break;
    default:
        trace.error(textReceiveConnectionUnknown, status, telegram->m_header.m_fblock, telegram->m_header.m_instance, telegram->m_header.m_function, telegram->m_header.m_operation);
        break;
    }
    return 0;
}

void mhpTraceTransmitFrame(int channel, const MhpTransmitFrame *telegram) __asm__("FUN_093c983c");
void mhpTraceTransmitFrame(int channel, const MhpTransmitFrame *telegram)
{
    CHBTrace trace(&traceTransmitFrame);
    if (trace.isEnabled(8)) {
        char *position = traceBuffer;
        int count = 0;
        if (!telegram) {
            hbAssertFailed(749, fileName);
        } else {
            sprintf(traceBuffer, textTelegram, telegram->m_target[0], telegram->m_target[1], telegram->m_source[0], telegram->m_source[1], telegram->m_control, telegram->m_sequence >> 4, telegram->m_sequence & 0xf, telegram->m_size);
            trace.info(textTransmitTelegram, telegram->m_type, traceBuffer);
            for (unsigned i = 0; i < telegram->m_size; i++) {
                position += sprintf(position, textByte, telegram->m_data[i]);
                count++;
                if (count == 20) {
                    trace.info(textBytes, traceBuffer);
                    count = 0;
                    position = traceBuffer;
                }
            }
            if (count)
                trace.info(textBytes, traceBuffer);
        }
    }
}

void mhpTraceReceiveFrame(const MhpReceiveFrame *telegram) __asm__("FUN_093c997c");
void mhpTraceReceiveFrame(const MhpReceiveFrame *telegram)
{
    CHBTrace trace(&traceReceiveFrame);
    if (trace.isEnabled(8)) {
        char *position = traceBuffer;
        int count = 0;
        if (!telegram) {
            hbAssertFailed(790, fileName);
        } else {
            sprintf(traceBuffer, textTelegram, telegram->m_target[0], telegram->m_target[1], telegram->m_source[0], telegram->m_source[1], telegram->m_control, telegram->m_sequence >> 4, telegram->m_sequence & 0xf, telegram->m_size);
            trace.info(textReceiveTelegram, telegram->m_type, traceBuffer);
            for (unsigned i = 0; i < telegram->m_size; i++) {
                position += sprintf(position, textByte, telegram->m_data[i]);
                count++;
                if (count == 20) {
                    trace.info(textBytes, traceBuffer);
                    count = 0;
                    position = traceBuffer;
                }
            }
            if (count)
                trace.info(textBytes, traceBuffer);
        }
    }
}
