/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-defer-pop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/swdl */
/* asmtree-syms: _ZN24CSPSwdlDevCtrlClientBaseC2EPv=0x086c070c _ZN24CSPSwdlDevCtrlClientBaseD2Ev=0x086c0778 _ZN24CSPSwdlDevCtrlClientBaseD1Ev=0x086c07f8 _ZN24CSPSwdlDevCtrlClientBaseD0Ev=0x086c0878 _ZThn16_N24CSPSwdlDevCtrlClientBaseD1Ev=0x086c07ec _ZThn16_N24CSPSwdlDevCtrlClientBaseD0Ev=0x086c086c _ZThn16_N24CSPSwdlDevCtrlClientBase7notify1Ev=0x086c0cd4 _ZThn16_N24CSPSwdlDevCtrlClientBase7notify2Ev=0x086c0cf0 _ZTV24CSPSwdlDevCtrlClientBase=0x095c6ae4 _ZN18CHBClient_086c3d20C2Ev=0x086c3d20 _ZN18CHBClient_086c3d20D2Ev=0x086c3d44 _ZN20CHBListener_093d4d2cC2Ev=0x08071044 _ZN20CHBListener_093d4d2cD2Ev=0x0807105c _ZdlPv=0x0807e414 */
#include "CSPSwdlDevCtrlClientBase.h"

class CHBMessage {
public:
    char m_0[24];
    unsigned m_type;
    unsigned m_id;
    int m_sequence;
};

extern const char sourceFile[] __asm__("s_095c6bd0");

CSPSwdlDevCtrlClientBase::CSPSwdlDevCtrlClientBase(void *context)
{
    m_broker = 0;
    m_24 = 0;
    m_broker = CSPSwdlDevCtrlProxy::attach(context, this);
    if (m_broker == 0)
        hbAssertFailed(41, sourceFile);
}

CSPSwdlDevCtrlClientBase::~CSPSwdlDevCtrlClientBase()
{
    if (m_broker == 0) {
        hbAssertFailed(48, sourceFile);
    } else {
        m_broker->detach(this);
        m_broker->removeListener(this);
        m_broker = 0;
    }
}

void CSPSwdlDevCtrlClientBase::request(int id, bool start)
{
    if (m_broker == 0) {
        hbAssertFailed(73, sourceFile);
        return;
    }
    if (start)
        m_broker->request(id, this);
    else
        m_broker->cancel(id, this);
}

void CSPSwdlDevCtrlClientBase::onState(const int &, const int &) { hbNotSupported(); }
void CSPSwdlDevCtrlClientBase::onMode(const int &, const int &) { hbNotSupported(); }
void CSPSwdlDevCtrlClientBase::onSource(const int &, const int &) { hbNotSupported(); }
void CSPSwdlDevCtrlClientBase::onProgress(const int &, const int &) { hbNotSupported(); }
void CSPSwdlDevCtrlClientBase::onDevices(const CSwdlNumberList &, const int &) { hbNotSupported(); }
void CSPSwdlDevCtrlClientBase::onModules(const CSwdlNumberList &, const int &) { hbNotSupported(); }
void CSPSwdlDevCtrlClientBase::onStep(const int &, const int &) { hbNotSupported(); }
void CSPSwdlDevCtrlClientBase::onError(const int &, const int &) { hbNotSupported(); }
void CSPSwdlDevCtrlClientBase::onMedia(const int &, const int &) { hbNotSupported(); }
void CSPSwdlDevCtrlClientBase::onResult(const int &, const int &) { hbNotSupported(); }
void CSPSwdlDevCtrlClientBase::onPhase(const int &, const int &) { hbNotSupported(); }
void CSPSwdlDevCtrlClientBase::onRequest5Failed(unsigned) { hbNotSupported(); }
void CSPSwdlDevCtrlClientBase::onRequest6Failed(unsigned) { hbNotSupported(); }
void CSPSwdlDevCtrlClientBase::onRequest7Failed(unsigned) { hbNotSupported(); }
void CSPSwdlDevCtrlClientBase::onRequest4Failed(unsigned) { hbNotSupported(); }
void CSPSwdlDevCtrlClientBase::onResponse0(const CSwdlNumberList &) { hbNotSupported(); }
void CSPSwdlDevCtrlClientBase::onRequest0Failed(unsigned) { hbNotSupported(); }
void CSPSwdlDevCtrlClientBase::onResponse1(const CSwdlNumberList &, const CSPByteVector &, unsigned char) { hbNotSupported(); }
void CSPSwdlDevCtrlClientBase::onRequest1Failed(unsigned) { hbNotSupported(); }
void CSPSwdlDevCtrlClientBase::onResponse2(int, unsigned char, unsigned char) { hbNotSupported(); }
void CSPSwdlDevCtrlClientBase::onRequest2Failed(unsigned) { hbNotSupported(); }
void CSPSwdlDevCtrlClientBase::onResponse3(const CSPVersionVector &, unsigned char, unsigned char) { hbNotSupported(); }
void CSPSwdlDevCtrlClientBase::onRequest3Failed(unsigned) { hbNotSupported(); }
void CSPSwdlDevCtrlClientBase::onResponse4(const CSwdlNumberList &, unsigned char, unsigned char) { hbNotSupported(); }
void CSPSwdlDevCtrlClientBase::onRequest8Failed(unsigned) { hbNotSupported(); }
void CSPSwdlDevCtrlClientBase::onResponse5(int) { hbNotSupported(); }
void CSPSwdlDevCtrlClientBase::onRequest9Failed(unsigned) { hbNotSupported(); }
void CSPSwdlDevCtrlClientBase::onResponse6(unsigned short) { hbNotSupported(); }
void CSPSwdlDevCtrlClientBase::onRequest10Failed(unsigned) { hbNotSupported(); }
void CSPSwdlDevCtrlClientBase::onResponse7(const CHBString &) { hbNotSupported(); }
void CSPSwdlDevCtrlClientBase::onRequest11Failed(unsigned) { hbNotSupported(); }
void CSPSwdlDevCtrlClientBase::onResponse8(int) { hbNotSupported(); }
void CSPSwdlDevCtrlClientBase::onRequest15Failed(unsigned) { hbNotSupported(); }
void CSPSwdlDevCtrlClientBase::onResponse9(unsigned short) { hbNotSupported(); }
void CSPSwdlDevCtrlClientBase::onRequest12Failed(unsigned) { hbNotSupported(); }
void CSPSwdlDevCtrlClientBase::onRequest13Failed(unsigned) { hbNotSupported(); }
void CSPSwdlDevCtrlClientBase::onRequest14Failed(unsigned) { hbNotSupported(); }
void CSPSwdlDevCtrlClientBase::onRequest16Failed(unsigned) { hbNotSupported(); }
void CSPSwdlDevCtrlClientBase::onRequest17Failed(unsigned) { hbNotSupported(); }
void CSPSwdlDevCtrlClientBase::onRequest18Failed(unsigned) { hbNotSupported(); }
void CSPSwdlDevCtrlClientBase::onResponse10(const CHBString &) { hbNotSupported(); }
void CSPSwdlDevCtrlClientBase::onRequest19Failed(unsigned) { hbNotSupported(); }
void CSPSwdlDevCtrlClientBase::onResponse11(const int &, const int &, const CSwdlNumberList &, const CSPVersionVector &, const CSPVersionVector &) { hbNotSupported(); }
void CSPSwdlDevCtrlClientBase::onRequest20Failed(unsigned) { hbNotSupported(); }
void CSPSwdlDevCtrlClientBase::onRequest21Failed(unsigned) { hbNotSupported(); }
void CSPSwdlDevCtrlClientBase::onUnhandled(unsigned) { hbNotSupported(); }
void CSPSwdlDevCtrlClientBase::notify1() {}
void CSPSwdlDevCtrlClientBase::notify2() {}

static inline int isValid(int valid, const int &validity)
{
    return valid && validity == 2;
}

void CSPSwdlDevCtrlClientBase::onMessage(CHBMessage *msg)
{
    if (m_broker == 0) {
        hbAssertFailed(392, sourceFile);
        return;
    }
    unsigned type = msg->m_type;
    unsigned id = msg->m_id;
    int sequence = msg->m_sequence;
    m_24 = sequence;
    int validity;
    switch (type) {
    case 514:
    case 515:
        switch (id) {
        case CSPSwdlDevCtrlStub::State:
            validity = m_broker->stateValidity();
            onState(m_broker->state(), validity);
            break;
        case CSPSwdlDevCtrlStub::Mode:
            validity = m_broker->modeValidity();
            onMode(m_broker->mode(), validity);
            break;
        case CSPSwdlDevCtrlStub::Source:
            validity = m_broker->sourceValidity();
            onSource(m_broker->source(), validity);
            break;
        case CSPSwdlDevCtrlStub::Progress:
            validity = m_broker->progressValidity();
            onProgress(m_broker->progress(), validity);
            break;
        case CSPSwdlDevCtrlStub::Devices:
            validity = m_broker->devicesValidity();
            onDevices(m_broker->devices(), validity);
            break;
        case CSPSwdlDevCtrlStub::Modules:
            validity = m_broker->modulesValidity();
            onModules(m_broker->modules(), validity);
            break;
        case CSPSwdlDevCtrlStub::Step:
            validity = m_broker->stepValidity();
            onStep(m_broker->step(), validity);
            break;
        case CSPSwdlDevCtrlStub::Error:
            validity = m_broker->errorValidity();
            onError(m_broker->error(), validity);
            break;
        case CSPSwdlDevCtrlStub::Media:
            validity = m_broker->mediaValidity();
            onMedia(m_broker->media(), validity);
            break;
        case CSPSwdlDevCtrlStub::Result:
            validity = m_broker->resultValidity();
            onResult(m_broker->result(), validity);
            break;
        case CSPSwdlDevCtrlStub::Phase:
            validity = m_broker->phaseValidity();
            onPhase(m_broker->phase(), validity);
            break;
        }
        break;
    case 516:
    case 517:
        switch (id) {
        case 13:
            onRequest13Failed(type);
            break;
        case 9:
            onRequest9Failed(type);
            break;
        case 18:
            onRequest18Failed(type);
            break;
        case 4:
            onRequest4Failed(type);
            break;
        case 3:
            onRequest3Failed(type);
            break;
        case 15:
            onRequest15Failed(type);
            break;
        case 10:
            onRequest10Failed(type);
            break;
        case 0:
            onRequest0Failed(type);
            break;
        case 2:
            onRequest2Failed(type);
            break;
        case 19:
            onRequest19Failed(type);
            break;
        case 12:
            onRequest12Failed(type);
            break;
        case 1:
            onRequest1Failed(type);
            break;
        case 11:
            onRequest11Failed(type);
            break;
        case 8:
            onRequest8Failed(type);
            break;
        case 6:
            onRequest6Failed(type);
            break;
        case 7:
            onRequest7Failed(type);
            break;
        case 5:
            onRequest5Failed(type);
            break;
        case 20:
            onRequest20Failed(type);
            break;
        case 14:
            onRequest14Failed(type);
            break;
        case 21:
            onRequest21Failed(type);
            break;
        case 16:
            onRequest16Failed(type);
            break;
        case 17:
            onRequest17Failed(type);
            break;
        }
        break;
    case 512:
    case 513: {
        switch (id) {
        case 0x80000006:
            if (type == 512) {
                int kindValidity = m_broker->kindValidity();
                const unsigned short &kind = m_broker->kind();
                if (isValid(1, kindValidity)) {
                    onResponse6(kind);
                    return;
                }
            }
            break;
        case 0x8000000a:
            if (type == 512) {
                int pathValidity = m_broker->pathValidity();
                const CHBString &path = m_broker->path();
                if (isValid(1, pathValidity)) {
                    onResponse10(path);
                    return;
                }
            }
            break;
        case 0x80000000:
            if (type == 512) {
                int namesValidity = m_broker->namesValidity();
                const CSwdlNumberList &names = m_broker->names();
                if (isValid(1, namesValidity)) {
                    onResponse0(names);
                    return;
                }
            }
            break;
        case 0x80000004:
            if (type == 512) {
                int moduleNamesValidity = m_broker->moduleNamesValidity();
                const CSwdlNumberList &moduleNames = m_broker->moduleNames();
                int valid1 = isValid(1, moduleNamesValidity);
                int numberValidity = m_broker->numberValidity();
                const unsigned char &number = m_broker->number();
                int valid2 = isValid(valid1, numberValidity);
                int isLameValidity = m_broker->isLameValidity();
                const unsigned char &isLame = m_broker->isLame();
                if (isValid(valid2, isLameValidity)) {
                    onResponse4(moduleNames, number, isLame);
                    return;
                }
            }
            break;
        case 0x80000009:
            if (type == 512) {
                int actionValidity = m_broker->actionValidity();
                const unsigned short &action = m_broker->action();
                if (isValid(1, actionValidity)) {
                    onResponse9(action);
                    return;
                }
            }
            break;
        case 0x80000007:
            if (type == 512) {
                int nameValidity = m_broker->nameValidity();
                const CHBString &name = m_broker->name();
                if (isValid(1, nameValidity)) {
                    onResponse7(name);
                    return;
                }
            }
            break;
        case 0x80000001:
            if (type == 512) {
                int typesValidity = m_broker->typesValidity();
                const CSwdlNumberList &types = m_broker->types();
                int valid1 = isValid(1, typesValidity);
                int flagsValidity = m_broker->flagsValidity();
                const CSPByteVector &flags = m_broker->flags();
                int valid2 = isValid(valid1, flagsValidity);
                int numberValidity = m_broker->numberValidity();
                const unsigned char &number = m_broker->number();
                if (isValid(valid2, numberValidity)) {
                    onResponse1(types, flags, number);
                    return;
                }
            }
            break;
        case 0x80000003:
            if (type == 512) {
                int moduleVersionsValidity = m_broker->moduleVersionsValidity();
                const CSPVersionVector &moduleVersions = m_broker->moduleVersions();
                int valid1 = isValid(1, moduleVersionsValidity);
                int numberValidity = m_broker->numberValidity();
                const unsigned char &number = m_broker->number();
                int valid2 = isValid(valid1, numberValidity);
                int isLameValidity = m_broker->isLameValidity();
                const unsigned char &isLame = m_broker->isLame();
                if (isValid(valid2, isLameValidity)) {
                    onResponse3(moduleVersions, number, isLame);
                    return;
                }
            }
            break;
        case 0x8000000b:
            if (type == 512) {
                int positionValidity = m_broker->positionValidity();
                const int &position = m_broker->position();
                int valid1 = isValid(1, positionValidity);
                int sizeValidity = m_broker->sizeValidity();
                const int &size = m_broker->size();
                int valid2 = isValid(valid1, sizeValidity);
                int typesValidity = m_broker->typesValidity();
                const CSwdlNumberList &types = m_broker->types();
                int valid3 = isValid(valid2, typesValidity);
                int moduleSizesValidity = m_broker->moduleSizesValidity();
                const CSPVersionVector &moduleSizes = m_broker->moduleSizes();
                int valid4 = isValid(valid3, moduleSizesValidity);
                int moduleChecksumsValidity = m_broker->moduleChecksumsValidity();
                const CSPVersionVector &moduleChecksums = m_broker->moduleChecksums();
                if (isValid(valid4, moduleChecksumsValidity)) {
                    onResponse11(position, size, types, moduleSizes, moduleChecksums);
                    return;
                }
            }
            break;
        case 0x80000002:
            if (type == 512) {
                int blockSizeValidity = m_broker->blockSizeValidity();
                const int &blockSize = m_broker->blockSize();
                int valid1 = isValid(1, blockSizeValidity);
                int numberValidity = m_broker->numberValidity();
                const unsigned char &number = m_broker->number();
                int valid2 = isValid(valid1, numberValidity);
                int isLameValidity = m_broker->isLameValidity();
                const unsigned char &isLame = m_broker->isLame();
                if (isValid(valid2, isLameValidity)) {
                    onResponse2(blockSize, number, isLame);
                    return;
                }
            }
            break;
        case 0x80000008:
            if (type == 512) {
                int codeValidity = m_broker->codeValidity();
                const int &code = m_broker->code();
                if (isValid(1, codeValidity)) {
                    onResponse8(code);
                    return;
                }
            }
            break;
        case 0x80000005:
            if (type == 512) {
                int codeValidity = m_broker->codeValidity();
                const int &code = m_broker->code();
                if (isValid(1, codeValidity)) {
                    onResponse5(code);
                    return;
                }
            }
            break;
        }
        onUnhandled(id);
        break;
    }
    }
}
