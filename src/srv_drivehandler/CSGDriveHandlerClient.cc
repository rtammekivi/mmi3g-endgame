/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN16CHBEventReceiverD2Ev=0x0804ddcc _ZTV21CSGDriveHandlerClient=0x0807b298 _ZN21CSGDriveHandlerClientD2Ev=0x080690ac _ZN21CSGDriveHandlerClientD1Ev=0x080690e4 _ZN22CSGDriveHandlerMessageC2EiRKS_=0x08070fb8 _ZTV23CSGDriveHandlerResponse=0x0807b2fc _ZN23CSGDriveHandlerResponseC1EiRKS_=0x080692e4 _ZN14CHBStubMessageC2EiRKS_=0x08070fb8 */
class CHBEventReceiver {
public:
    virtual ~CHBEventReceiver();

private:
    int m_4[3];
};

class CSGDriveHandlerClient : public CHBEventReceiver {
public:
    virtual ~CSGDriveHandlerClient();
};

void hbRemoveProxyClient(const char *interface, CHBEventReceiver *client) __asm__("FUN_0804b544");
extern const char driveHandlerInterface[] __asm__("s_0807b2c8");

CSGDriveHandlerClient::~CSGDriveHandlerClient()
{
    hbRemoveProxyClient(driveHandlerInterface, this);
}

class CHBStubMessage {
public:
    CHBStubMessage(int receiver, const CHBStubMessage &other);
    virtual ~CHBStubMessage();
};

class CSGDriveHandlerResponse : public CHBStubMessage {
public:
    CSGDriveHandlerResponse(int receiver, const CSGDriveHandlerResponse &other);
    virtual ~CSGDriveHandlerResponse();
};

CSGDriveHandlerResponse::CSGDriveHandlerResponse(int receiver, const CSGDriveHandlerResponse &other)
    : CHBStubMessage(receiver, other)
{
}

class CHBStream;

struct CSGDriveHandlerData {
    void write(CHBStream &stream) const;
};

class CSGDriveHandlerRequest {
public:
    CHBStream &write(CHBStream &stream) const __asm__("FUN_080696e4");
    CHBStream &writeHeader(CHBStream &stream) const __asm__("FUN_08049b80");

private:
    char m_0[56];
    CSGDriveHandlerData m_data;
};

CHBStream &operator<<(CHBStream &stream, const CSGDriveHandlerData &data) __asm__("FUN_08069568");

CHBStream &CSGDriveHandlerRequest::write(CHBStream &stream) const
{
    writeHeader(stream);
    stream << m_data;
    return stream;
}
