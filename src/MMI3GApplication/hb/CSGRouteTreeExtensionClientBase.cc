/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-defer-pop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN31CSGRouteTreeExtensionClientBaseC2EPv=0x08dd1fe4 _ZN31CSGRouteTreeExtensionClientBaseD2Ev=0x08dd2050 _ZN31CSGRouteTreeExtensionClientBaseD1Ev=0x08dd20d0 _ZN31CSGRouteTreeExtensionClientBaseD0Ev=0x08dd2150 _ZThn16_N31CSGRouteTreeExtensionClientBaseD1Ev=0x08dd20c4 _ZThn16_N31CSGRouteTreeExtensionClientBaseD0Ev=0x08dd2144 _ZThn16_N31CSGRouteTreeExtensionClientBase7notify1Ev=0x08dd241c _ZThn16_N31CSGRouteTreeExtensionClientBase7notify2Ev=0x08dd2438 _ZTV31CSGRouteTreeExtensionClientBase=0x09852100 _ZN18CHBClient_08dd320cC2Ev=0x08dd320c _ZN18CHBClient_08dd320cD2Ev=0x08dd3230 _ZN20CHBListener_093d4d2cC2Ev=0x08071044 _ZN20CHBListener_093d4d2cD2Ev=0x0807105c _ZdlPv=0x0807e414 */
#include "CSGRouteTreeExtensionClientBase.h"

struct CHBMessage {
    char m_0[24];
    int m_type;
    unsigned m_id;
    int m_sequence;
};

extern const char sourceFile[] __asm__("s_0985219c");

CSGRouteTreeExtensionClientBase::CSGRouteTreeExtensionClientBase(void *context)
{
    m_broker = 0;
    m_sequence = 0;
    m_broker = CSGRouteTreeExtensionProxy::attach(context, this);
    if (m_broker == 0)
        hbAssertFailed(41, sourceFile);
}

CSGRouteTreeExtensionClientBase::~CSGRouteTreeExtensionClientBase()
{
    if (m_broker == 0) {
        hbAssertFailed(48, sourceFile);
    } else {
        m_broker->detach(this);
        m_broker->removeListener(this);
        m_broker = 0;
    }
}

void CSGRouteTreeExtensionClientBase::request(int id, bool start)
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

void CSGRouteTreeExtensionClientBase::onTreeState(const int &, const int &) { hbNotSupported(); }
void CSGRouteTreeExtensionClientBase::onTreeId(const int &, const int &) { hbNotSupported(); }
void CSGRouteTreeExtensionClientBase::onBranchCount(const int &, const int &) { hbNotSupported(); }
void CSGRouteTreeExtensionClientBase::onBranchIndex(const int &, const int &) { hbNotSupported(); }
void CSGRouteTreeExtensionClientBase::onSelectionState(const int &, const int &) { hbNotSupported(); }
void CSGRouteTreeExtensionClientBase::onSelection(const CNavSelection &, const int &) { hbNotSupported(); }
void CSGRouteTreeExtensionClientBase::onSegmentState(const int &, const int &) { hbNotSupported(); }
void CSGRouteTreeExtensionClientBase::onSegmentCards(const CNavSegmentCards &, const int &) { hbNotSupported(); }
void CSGRouteTreeExtensionClientBase::onCalculationState(const int &, const int &) { hbNotSupported(); }
void CSGRouteTreeExtensionClientBase::onUpdate(const int &, const int &) { hbNotSupported(); }
void CSGRouteTreeExtensionClientBase::onRequest5Error(int) { hbNotSupported(); }
void CSGRouteTreeExtensionClientBase::onRequest3Error(int) { hbNotSupported(); }
void CSGRouteTreeExtensionClientBase::onRequest11Error(int) { hbNotSupported(); }
void CSGRouteTreeExtensionClientBase::onSegments(int, const int &, const int &, int) { hbNotSupported(); }
void CSGRouteTreeExtensionClientBase::onRequest0Error(int) { hbNotSupported(); }
void CSGRouteTreeExtensionClientBase::onRequestSegmentsError(int) { hbNotSupported(); }
void CSGRouteTreeExtensionClientBase::onRequestExtensionError(int) { hbNotSupported(); }
void CSGRouteTreeExtensionClientBase::onExtension(int, int, int) { hbNotSupported(); }
void CSGRouteTreeExtensionClientBase::onRequest4Error(int) { hbNotSupported(); }
void CSGRouteTreeExtensionClientBase::onRequest6Error(int) { hbNotSupported(); }
void CSGRouteTreeExtensionClientBase::onRequest9Error(int) { hbNotSupported(); }
void CSGRouteTreeExtensionClientBase::onRequest7Error(int) { hbNotSupported(); }
void CSGRouteTreeExtensionClientBase::onRequest8Error(int) { hbNotSupported(); }
void CSGRouteTreeExtensionClientBase::onRelease(int) { hbNotSupported(); }
void CSGRouteTreeExtensionClientBase::onRequest10Error(int) { hbNotSupported(); }
void CSGRouteTreeExtensionClientBase::onUnknownResponse(unsigned) { hbNotSupported(); }
void CSGRouteTreeExtensionClientBase::notify1() {}
void CSGRouteTreeExtensionClientBase::notify2() {}

enum {
    RESPONSE_SEGMENTS = 0x80000000,
    RESPONSE_EXTENSION,
    RESPONSE_RELEASE,
    ATTRIBUTE_SELECTION = 0xc0000000,
    ATTRIBUTE_SEGMENT_CARDS,
    ATTRIBUTE_UPDATE,
    ATTRIBUTE_SELECTION_STATE,
    ATTRIBUTE_BRANCH_COUNT,
    ATTRIBUTE_CALCULATION_STATE,
    ATTRIBUTE_TREE_STATE,
    ATTRIBUTE_TREE_ID,
    ATTRIBUTE_BRANCH_INDEX,
    ATTRIBUTE_SEGMENT_STATE
};

static inline int isStillValid(int isValid, const int &state) { return isValid && state == 2; }

void CSGRouteTreeExtensionClientBase::onMessage(CHBMessage *msg)
{
    if (m_broker == 0) {
        hbAssertFailed(271, sourceFile);
        return;
    }
    CHBMessage &message = *msg;
    int type = message.m_type;
    unsigned id = message.m_id;
    int state;
    m_sequence = message.m_sequence;
    switch (type) {
    case CHBInterfaceMessage::ATTRIBUTE:
    case CHBInterfaceMessage::ATTRIBUTE_ERROR:
        switch (id) {
        case ATTRIBUTE_TREE_STATE: {
            const int &treeState = m_broker->treeState(state);
            onTreeState(treeState, state);
            break;
        }
        case ATTRIBUTE_TREE_ID: {
            const int &treeId = m_broker->treeId(state);
            onTreeId(treeId, state);
            break;
        }
        case ATTRIBUTE_BRANCH_COUNT: {
            const int &branchCount = m_broker->branchCount(state);
            onBranchCount(branchCount, state);
            break;
        }
        case ATTRIBUTE_BRANCH_INDEX: {
            const int &branchIndex = m_broker->branchIndex(state);
            onBranchIndex(branchIndex, state);
            break;
        }
        case ATTRIBUTE_SELECTION_STATE: {
            const int &selectionState = m_broker->selectionState(state);
            onSelectionState(selectionState, state);
            break;
        }
        case ATTRIBUTE_SELECTION: {
            const CNavSelection &selection = m_broker->selection(state);
            onSelection(selection, state);
            break;
        }
        case ATTRIBUTE_SEGMENT_STATE: {
            const int &segmentState = m_broker->segmentState(state);
            onSegmentState(segmentState, state);
            break;
        }
        case ATTRIBUTE_SEGMENT_CARDS: {
            const CNavSegmentCards &segmentCards = m_broker->segmentCards(state);
            onSegmentCards(segmentCards, state);
            break;
        }
        case ATTRIBUTE_CALCULATION_STATE: {
            const int &calculationState = m_broker->calculationState(state);
            onCalculationState(calculationState, state);
            break;
        }
        case ATTRIBUTE_UPDATE: {
            const int &update = m_broker->update(state);
            onUpdate(update, state);
            break;
        }
        }
        break;
    case CHBInterfaceMessage::REQUEST_REJECTED:
    case CHBInterfaceMessage::REQUEST_FAILED:
        switch (id) {
        case 8:
            onRequest8Error(type);
            break;
        case 6:
            onRequest6Error(type);
            break;
        case 10:
            onRequest10Error(type);
            break;
        case 7:
            onRequest7Error(type);
            break;
        case 9:
            onRequest9Error(type);
            break;
        case 4:
            onRequest4Error(type);
            break;
        case 5:
            onRequest5Error(type);
            break;
        case 1:
            onRequestSegmentsError(type);
            break;
        case 2:
            onRequestExtensionError(type);
            break;
        case 0:
            onRequest0Error(type);
            break;
        case 3:
            onRequest3Error(type);
            break;
        case 11:
            onRequest11Error(type);
            break;
        }
        break;
    case CHBInterfaceMessage::RESPONSE:
    case CHBInterfaceMessage::RESPONSE_ERROR:
        switch (id) {
        case RESPONSE_RELEASE:
            if (type == CHBInterfaceMessage::RESPONSE) {
                const int &result = m_broker->releaseResult();
                if (m_broker->releaseResultState() == 2) {
                    onRelease(result);
                    return;
                }
            }
            break;
        case RESPONSE_EXTENSION:
            if (type == CHBInterfaceMessage::RESPONSE) {
                const int &branchState = m_broker->extensionBranchState();
                const int &branch = m_broker->extensionBranch();
                int isExtensionBranchValid = isStillValid(1, branchState);
                const int &segmentState = m_broker->extensionSegmentState();
                const int &segment = m_broker->extensionSegment();
                int isExtensionSegmentValid = isStillValid(isExtensionBranchValid, segmentState);
                const int &resultState = m_broker->extensionResultState();
                const int &result = m_broker->extensionResult();
                if (isStillValid(isExtensionSegmentValid, resultState)) {
                    onExtension(branch, segment, result);
                    return;
                }
            }
            break;
        case RESPONSE_SEGMENTS:
            if (type == CHBInterfaceMessage::RESPONSE) {
                const int &branchState = m_broker->requestedBranchState();
                const int &branch = m_broker->requestedBranch();
                int isRequestedBranchValid = isStillValid(1, branchState);
                const int &firstSegmentState = m_broker->firstSegmentState();
                const int &firstSegment = m_broker->firstSegment();
                int isFirstSegmentValid = isStillValid(isRequestedBranchValid, firstSegmentState);
                const int &lastSegmentState = m_broker->lastSegmentState();
                const int &lastSegment = m_broker->lastSegment();
                int isLastSegmentValid = isStillValid(isFirstSegmentValid, lastSegmentState);
                const int &resultState = m_broker->segmentResultState();
                const int &result = m_broker->segmentResult();
                if (isStillValid(isLastSegmentValid, resultState)) {
                    onSegments(branch, firstSegment, lastSegment, result);
                    return;
                }
            }
            break;
        }
        onUnknownResponse(id);
        break;
    }
}
