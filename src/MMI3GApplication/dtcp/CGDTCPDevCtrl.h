#ifndef CGDTCPDEVCTRL_H
#define CGDTCPDEVCTRL_H

#pragma interface
#include "CGGeneralLogDevCtrl.h"

extern const CHBTraceInfo traceDTCPDevCtrl __asm__("d_09cdc23c");
extern const char sourceFileDTCPDevCtrl[] __asm__("s_0951805c");

enum AKEState {
    AKE_PENDING,
    AKE_DONE,
    AKE_FAILED
};

enum CKEState {
    CKE_IDLE,
    CKE_WAITING,
    CKE_WAIT_SINK,
    CKE_WAIT_SOURCE,
    CKE_REQUESTED,
    CKE_GRANTED
};

enum CKEJobState {
    JOB_GRANTED,
    JOB_DENIED_DELETED
};

struct CDTCPJob {
    CDTCPJob(int state, int handle, int sourceId, int sinkId);

    unsigned short source() const { return m_sourceFBlock << 8 | m_sourceInstance; }
    unsigned short sourceKey() const
    {
        unsigned key = m_sourceFBlock << 8;
        return key |= m_sourceInstance;
    }
    unsigned short sink() const { return m_sinkFBlock << 8 | m_sinkInstance; }

    int m_handle;
    int m_state;
    int m_sourceId;
    unsigned char m_sourceFBlock;
    unsigned char m_sourceInstance;
    unsigned char m_sourcePlug;
    int m_sinkId;
    unsigned char m_sinkFBlock;
    unsigned char m_sinkInstance;
    unsigned char m_sinkPlug;
    int m_packetFormat;
    unsigned char m_mediaType;
    unsigned short m_packetLength;
    unsigned short m_frameSize;
};

class CDTCPJobList {
public:
    CDTCPJobList();
    ~CDTCPJobList();
    int count() const { return m_count; }
    CDTCPJob *&operator[](int i) __asm__("FUN_0805f3e4");
    CDTCPJob *&last() __asm__("FUN_0805f418");
    void append(CDTCPJob *const &job) __asm__("FUN_0805f580");
    void remove(int first, int last) __asm__("FUN_080772e0");

private:
    int m_count;
    int m_capacity;
    CDTCPJob **m_data;
    CDTCPJob *m_default;
};

struct CLogDevEntry {
    unsigned short m_fblockKey;
    CGGeneralLogDevCtrl *m_logDev;
};

class CLogDevMap {
public:
    CLogDevMap();
    ~CLogDevMap();
    int count() const { return m_count; }
    int find(const unsigned short &fblockKey) __asm__("FUN_08438ff0");
    CLogDevEntry &at(int i) __asm__("FUN_08438174");
    int insert(const unsigned short &fblockKey, CGGeneralLogDevCtrl *const &logDev) __asm__("FUN_08439c58");
    void remove(int i) __asm__("FUN_0843963c");

private:
    int m_count;
    int m_4[6];
};

struct CAKEKey {
    CAKEKey(const unsigned short &source, const unsigned short &sink);
    ~CAKEKey();

    unsigned short m_source;
    unsigned short m_sink;
};

struct CAKEJob {
    CAKEJob(int state);

    int m_state;
};

struct CAKEEntry {
    int source() const { return m_source; }
    int sink() const { return m_sink; }

    unsigned short m_source;
    unsigned short m_sink;
    CAKEJob *m_job;
};

class CAKEMap {
public:
    CAKEMap();
    ~CAKEMap();
    int count() const { return m_count; }
    int find(const CAKEKey &key) __asm__("FUN_084399bc");
    CAKEEntry &at(int i) __asm__("FUN_084381c0");
    int insert(const CAKEKey &key, CAKEJob *const &job) __asm__("FUN_0843a208");
    void remove(int i) __asm__("FUN_08439d5c");

private:
    int m_count;
    int m_4[6];
};

struct CCKEKey {
    CCKEKey(const unsigned &source, const unsigned &sink);
    ~CCKEKey();

    unsigned m_source;
    unsigned m_sink;
};

struct CCKEEntry {
    unsigned short sourceFBlockKey() const { return m_source >> 16; }
    unsigned short sinkFBlockKey() const { return m_sink >> 16; }

    unsigned m_source;
    unsigned m_sink;
    CDTCPJob *m_job;
};

class CCKEMap {
public:
    CCKEMap();
    ~CCKEMap();
    int count() const { return m_count; }
    int find(const CCKEKey &key) __asm__("FUN_084397d8");
    CCKEEntry &at(int i) __asm__("FUN_084383f0");
    int insert(const CCKEKey &key, CDTCPJob *const &job) __asm__("FUN_0843bb68");
    int add(const CCKEKey &key, CDTCPJob *job) { return insert(key, job); }
    void remove(int i) __asm__("FUN_0843ac4c");

private:
    int m_count;
    int m_4[7];
};

struct CDTCPConnection {
    unsigned char sinkFBlock() const { return m_sink >> 8; }
    unsigned char sinkInstance() const { return m_sink; }
    unsigned char sourceFBlock() const { return m_source >> 8; }
    unsigned char sourceInstance() const { return m_source; }

    unsigned short m_sink;
    unsigned short m_source;
};

class CDTCPConnectionList {
public:
    CDTCPConnectionList();
    ~CDTCPConnectionList();
    CDTCPConnectionList &operator=(const CDTCPConnectionList &other) __asm__("FUN_084385d0");
    int count() const { return m_count; }
    CDTCPConnection &operator[](int i) __asm__("FUN_08437f84");

private:
    int m_count;
    int m_capacity;
    CDTCPConnection *m_data;
    CDTCPConnection *m_default;
};

class CFBlockIdList {
public:
    CFBlockIdList();
    ~CFBlockIdList();
    int find(const unsigned char &fblock) __asm__("FUN_08346f6c");

private:
    int m_0[4];
};

struct CRegistryEntry {
    unsigned short m_nodeId;
    unsigned short m_fblockKey;
};

class CFBlockRegistry {
public:
    CFBlockRegistry(const CFBlockRegistry &other);
    ~CFBlockRegistry();
    int count() const { return m_count; }
    CRegistryEntry &operator[](int i) __asm__("FUN_08085cd4");

private:
    int m_count;
    int m_4[7];
};

enum { REGISTRY_VALID = 2 };

class CRegistryListener;

struct CFBlockRegistryService {
    void request(unsigned id, CRegistryListener *listener) __asm__("FUN_0808a094");

    int m_0[25];
    CFBlockRegistry m_registry;
    int m_132[78];
    int m_state;
};

class CDTCPConfig {
public:
    virtual ~CDTCPConfig();
    virtual CDTCPConnectionList connections(CFBlockRegistry registry);
    virtual void vf0c();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1c();
    virtual int isAuthenticationKept();
    virtual int maxRetries();
    virtual int retryInterval();
    virtual int timeout();
};

class CDTCPTimers {
public:
    CDTCPTimers();
    CDTCPTimers(CDTCPConfig *config);
    ~CDTCPTimers();

private:
    int m_0[111];
};

struct CDTCPJobStatus {
    CDTCPJobStatus();
    ~CDTCPJobStatus();

    int m_handle;
    int m_state;
};

class CDTCPObject {
public:
    CDTCPObject();
    virtual ~CDTCPObject();
    virtual void vf08();
    virtual void vf0c();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1c();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2c();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3c();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4c();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5c();
    virtual void vf60();
    virtual void vf64();
    virtual void vf68();
    virtual void vf6c();
    virtual void vf70();
    virtual void vf74();
    virtual void vf78();
    virtual void vf7c();

private:
    int m_4[4];
};

class CDTCPStubBase {
public:
    CDTCPStubBase();
    virtual void vf00();
    virtual ~CDTCPStubBase();
    virtual void vf0c();
    virtual void updateJob(const CDTCPJobStatus &status);
    virtual void vf14();
    virtual void vf18();
    virtual void vf1c();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2c();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3c();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4c();

    void sendJobStatus(const CDTCPJobStatus &status) { updateJob(status); }

private:
    int m_4[29];
};

class CDTCPAdminStubBase {
public:
    CDTCPAdminStubBase();
    virtual ~CDTCPAdminStubBase();
    virtual void vf08();
    virtual void vf0c();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1c();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2c();
    virtual void vf30();
    virtual void vf34();

private:
    int m_4[26];
};

class CRegistryListener {
public:
    CRegistryListener();
    virtual ~CRegistryListener();
    virtual void vf08();

private:
    int m_4[3];
};

class CDTCPAudioClientBase0 {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0c();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1c();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2c();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3c();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4c();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5c();
    virtual void vf60();
    virtual void vf64();
    virtual void vf68();
    virtual void vf6c();
    virtual void vf70();
    virtual void vf74();
    virtual void vf78();
    virtual void vf7c();
    virtual void vf80();
    virtual void vf84();
    virtual void vf88();
    virtual void vf8c();
    virtual void vf90();
    virtual void vf94();
    virtual void vf98();
    virtual void vf9c();
    virtual void vfa0();
    virtual void vfa4();
    virtual void vfa8();
    virtual void vfac();
    virtual void vfb0();
    virtual void vfb4();
    virtual void vfb8();
    virtual void vfbc();
    virtual void vfc0();
    virtual void vfc4();
    virtual void vfc8();
    virtual void vfcc();
    virtual void vfd0();

private:
    int m_4[3];
};

class CDTCPAudioListener {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0c();

private:
    int m_4[2];
};

class CDTCPAudioClientBase : public CDTCPAudioClientBase0, public CDTCPAudioListener {
public:
    CDTCPAudioClientBase(void *service);
    virtual ~CDTCPAudioClientBase();
};

class CDTCPSetupClientBase0 {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0c();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1c();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2c();
    virtual void vf30();
    virtual void vf34();

private:
    int m_4[3];
};

class CDTCPSetupListener {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0c();

private:
    int m_4[2];
};

class CDTCPSetupClientBase : public CDTCPSetupClientBase0, public CDTCPSetupListener {
public:
    CDTCPSetupClientBase(void *service);
    virtual ~CDTCPSetupClientBase();
    int requestFlags(const struct SDTCPSetupFlags &flags) __asm__("FUN_08436de4");
};

class CDTCPServices {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual CFBlockIdList ignoredFBlocks();
    virtual void *audioManagementService();
    virtual void *registryService();
    virtual void vf18();
    virtual void *setupService();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2c();
    virtual int isRestricted();
    virtual CDTCPConfig *config();
};

CFBlockRegistryService *createRegistryProxy(void *service) __asm__("FUN_08089fc0");

struct CRegistryEvent {
    int m_0[7];
    unsigned m_reason;
};

enum { REGISTRY_CHANGED = 0xc0000000 };

class CGDTCPDevCtrl : public CDTCPObject, public CDTCPStubBase, public CDTCPAdminStubBase, public CRegistryListener, public CDTCPLogDevListener,
                      public CDTCPAudioClientBase, public CDTCPSetupClientBase {
public:
    CGDTCPDevCtrl(CDTCPServices *services);
    virtual ~CGDTCPDevCtrl();

    int isSourceMapped(unsigned short source) __asm__("FUN_08438610");
    int isConnectionAllowed(unsigned short source, unsigned short sink) __asm__("FUN_08437fb8");
    int isSinkOfPending(const unsigned short &source) __asm__("FUN_084381d4");
    int isNodeBusy(int node) __asm__("FUN_08439034");
    void startMapping(CDTCPJob *job) __asm__("FUN_08439188");
    void removeAuthentication(const unsigned short &source, const unsigned short &sink, int failed) __asm__("FUN_08439ec0");
    void initAuthentication(unsigned char sinkFBlock, unsigned char sinkInstance, unsigned char sourceFBlock,
        unsigned char sourceInstance) __asm__("FUN_0843a244");
    void triggerAuthentication() __asm__("FUN_0843a49c");
    void repDTCPCipherState(unsigned char sinkFBlock, unsigned char sinkInstance, unsigned char sinkPlug) __asm__("FUN_08438414");
    void handleContentKeyResult(unsigned sink, unsigned source, int success) __asm__("FUN_0843a66c");
    void processRegistryEvent(CRegistryEvent *event) __asm__("FUN_0843a894");
    void handleStartResult(unsigned short sink, unsigned sourceKey, int result) __asm__("FUN_0843adb0");
    void handleDisconnected(unsigned fblockKey) __asm__("FUN_0843b098");
    int requestContentKey(CDTCPJob *job) __asm__("FUN_0843bba4");
    void requestContentKeyWithKeys(const unsigned short &source, const unsigned char &sourcePlug, const unsigned short &sink,
        const unsigned char &sinkPlug, const int &packetFormat, const unsigned char &mediaType, const unsigned short &packetLength,
        const unsigned short &frameSize) __asm__("FUN_0843bfc4");
    void respondSourceMapping(const int &id, unsigned char fblock, unsigned char instance, unsigned char plug) __asm__("FUN_0843c4d0");
    void respondSinkMapping(const int &id, unsigned char fblock, unsigned char instance, unsigned char plug) __asm__("FUN_0843c6ac");

private:
    CDTCPConnectionList m_connections;
    int m_registryReady;
    CFBlockRegistryService *m_registry;
    CFBlockIdList m_ignoredFBlocks;
    CLogDevMap m_logDevs;
    CAKEMap m_authentications;
    CDTCPJobList m_jobs;
    CCKEMap m_contentKeys;
    int m_nextHandle;
    CDTCPConfig *m_config;
    CDTCPTimers m_timers;
    int m_isRestricted;
};

#endif
