#ifndef CHBMOSTOVERIPPROTOCOL_H
#define CHBMOSTOVERIPPROTOCOL_H

#pragma interface

class CTcpConnection;

class CMoipSocketInput {
public:
    virtual ~CMoipSocketInput();
    virtual void r2();
    virtual void r3();
    virtual void r4();
    virtual unsigned read(void *data, unsigned size);
};

class CMoipSocketOutput {
public:
    virtual ~CMoipSocketOutput();
    virtual void w2();
    virtual void w3();
    virtual void w4();
    virtual int write(const void *data, int size);
    bool writeAll(const void *data, int size) { return write(data, size) == size; }
};

class CMoipSocketStream : public CMoipSocketInput, public CMoipSocketOutput {
public:
    CMoipSocketStream(CTcpConnection &connection);
    virtual ~CMoipSocketStream();

private:
    CTcpConnection &m_connection;
};

class IMoipServerSocket {
public:
    virtual ~IMoipServerSocket();
    virtual int connect();
    virtual CMoipSocketStream *stream();
    virtual void disconnect(int lock);
    virtual int port();
};

class IMoipSpyConfiguration {
public:
    virtual int isEnabled();
    virtual const char *logName();
};

enum EMoipMessageType {
    MOIP_CONFIGURATION = 1,
    MOIP_MOST_MESSAGE,
    MOIP_NETWORK_STATUS,
    MOIP_DEVICE_ID,
    MOIP_SYNC_CHANNEL,
    MOIP_PROTOCOL_VERSION,
    MOIP_SHUTDOWN
};

enum EMoipNetworkStatus { MOIP_NET_ON = 1, MOIP_NET_OFF, MOIP_VIRTUAL_ZERO };

enum EMoipSyncChannel {
    MOIP_ALLOCATE_REQUEST = 1,
    MOIP_ALLOCATE_SUCCESS,
    MOIP_ALLOCATE_FAILED,
    MOIP_DEALLOCATE_REQUEST,
    MOIP_DEALLOCATE_SUCCESS,
    MOIP_DEALLOCATE_FAILED
};

enum EMoipShutdown {
    MOIP_SHUTDOWN_QUERY = 1,
    MOIP_SHUTDOWN_QUERY_RESULT,
    MOIP_SHUTDOWN_CANCEL,
    MOIP_SHUTDOWN_CANCEL_RESULT,
    MOIP_SHUTDOWN_EXECUTE,
    MOIP_SHUTDOWN_EXECUTE_RESULT
};

enum { MOIP_NO_SUBTYPE = 0xdb };
enum { MOIP_MAX_CHANNELS = 8, MOIP_MAX_MESSAGE_SIZE = 0x1068, MOIP_INLINE_DATA_SIZE = 500 };

struct CMoipHeader {
    void setLength(int length)
    {
        lengthLow = length;
        lengthHigh = length >> 8;
    }

    unsigned char lengthHigh;
    unsigned char lengthLow;
    unsigned char type;
    unsigned char subtype;
};

struct CMoipDeviceIdPacket {
    void setLength(int length)
    {
        lengthLow = length;
        lengthHigh = length >> 8;
    }
    void setDeviceId(unsigned short id)
    {
        deviceLow = id;
        deviceHigh = id >> 8;
    }

    unsigned char lengthHigh;
    unsigned char lengthLow;
    unsigned char type;
    unsigned char subtype;
    unsigned char deviceHigh;
    unsigned char deviceLow;
};

struct CMoipChannelsPacket : public CMoipHeader {
    unsigned char fblockId;
    unsigned char instanceId;
    unsigned char count;
    unsigned char channels[MOIP_MAX_CHANNELS];
};

struct CMoipChannelErrorPacket : public CMoipHeader {
    void setError(unsigned short error)
    {
        errorLow = error;
        errorHigh = error >> 8;
    }

    unsigned char fblockId;
    unsigned char instanceId;
    unsigned char errorHigh;
    unsigned char errorLow;
};

struct CMoipMostPacket {
    enum { HEADER_SIZE = 12 };

    void setLength(int length)
    {
        lengthLow = length;
        lengthHigh = length >> 8;
    }
    void setDeviceId(unsigned short id)
    {
        deviceLow = id;
        deviceHigh = id >> 8;
    }
    void setFunctionId(unsigned short id)
    {
        functionLow = id;
        functionHigh = id >> 8;
    }

    unsigned char lengthHigh;
    unsigned char lengthLow;
    unsigned char type;
    unsigned char subtype;
    unsigned char deviceHigh;
    unsigned char deviceLow;
    unsigned char fblockId;
    unsigned char instanceId;
    unsigned char functionHigh;
    unsigned char functionLow;
    unsigned char opType;
    unsigned char flags;
    unsigned char data[MOIP_INLINE_DATA_SIZE];
};

struct CMoipCounter {
    int session;
    int total;
};

struct CMoipStatistics {
    int configurations;
    int totalConfigurations;
    int mostMessages;
    int totalMostMessages;
    int networkStatus;
    int totalNetworkStatus;
    int deviceIds;
    int totalDeviceIds;
    int syncChannels;
    int totalSyncChannels;
    int protocolVersions;
    int totalProtocolVersions;
    int shutdowns;
    int totalShutdowns;
    int resets;
};

#endif
