/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN17CInterfaceVersionD1Ev=0x0805b37e */
extern "C" void *memcpy(void *to, const void *from, unsigned size);

class CInterfaceVersion {
public:
    ~CInterfaceVersion();
    CInterfaceVersion &operator=(const CInterfaceVersion &version) __asm__("FUN_08048af0");

private:
    short m_0;
    short m_2;
    short m_4;
};

struct CSPLoaderInfo {
    char m_0[268];
};

struct CSPDriveInfo {
    char m_0[380];
};

struct CSPLoaderControlData {
    const CSPLoaderInfo &loader() const { return m_loader; }
    const CSPDriveInfo &drive() const { return m_drive; }
    const int &connection() const { return m_connection; }

    CSPLoaderInfo m_loader;
    CSPDriveInfo m_drive;
    int m_connection;
};

class CSPLoaderControlResponse {
public:
    CInterfaceVersion interfaceVersion() const __asm__("FUN_08071200");
    const CSPLoaderControlData &data() const { return m_data; }

    char m_0[32];
    unsigned m_type;
    unsigned m_id;
    int m_sequence;
    char m_44[12];

private:
    CSPLoaderControlData m_data;
};

class CSPLoaderControlProxy {
public:
    enum { Response = 0x200, RequestError, Attribute, AttributeError };
    enum { InterfaceVersion = 0xfffffffe, LoaderInfo = 0xc0000000, DriveInfo, Connection };

    void onResponse(const CSPLoaderControlResponse &response) __asm__("FUN_08073e38");

private:
    void setAttributeState(unsigned id, int state) __asm__("FUN_08071bd8");
    void dispatch(unsigned id, unsigned request, unsigned type, int sequence) __asm__("FUN_0807254c");

    char m_0[36];
    CInterfaceVersion m_version;
    char m_42[58];
    CSPLoaderInfo m_loader;
    CSPDriveInfo m_drive;
    int m_connection;
};

void CSPLoaderControlProxy::onResponse(const CSPLoaderControlResponse &response)
{
    unsigned id = response.m_id;
    unsigned request = id;
    unsigned type = response.m_type;
    int valid = 0;
    switch (type) {
    case Attribute:
        valid = 1;
    case AttributeError:
        setAttributeState(id, valid ? 2 : 1);
        if (valid) {
            switch (id) {
            case InterfaceVersion:
                m_version = response.interfaceVersion();
                break;
            case LoaderInfo:
                memcpy(&m_loader, &response.data().loader(), sizeof m_loader);
                break;
            case DriveInfo:
                memcpy(&m_drive, &response.data().drive(), sizeof m_drive);
                break;
            case Connection:
                m_connection = response.data().connection();
                break;
            }
        }
        break;
    }
    dispatch(id, request, type, response.m_sequence);
}
