/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN17CInterfaceVersionD1Ev=0x08084da2 */
#include "CSGRouteTreeExtensionInterface.h"

extern const CHBInterfaceEvents events __asm__("d_09d0fb50");

enum {
    RESPONSE_SEGMENTS = 0x80000000,
    RESPONSE_EXTENSION,
    RESPONSE_RELEASE,
    FIRST_ATTRIBUTE = 0xc0000000,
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

enum { REQUEST_SEGMENTS = 1, REQUEST_EXTENSION };

int CSGRouteTreeExtensionProxy::requestSegments(void *listener, int branch, int firstSegment, const int lastSegment)
{
    subscribe(RESPONSE_EXTENSION, ++m_sequence, listener);
    CSGRouteTreeExtensionRequest *request = createRequest(REQUEST_SEGMENTS);
    request->m_parameters.setSegments(branch, firstSegment, lastSegment);
    request->m_requestSequence = m_sequence;
    post(request);
    return m_sequence;
}

int CSGRouteTreeExtensionProxy::requestExtension(void *listener, int branch, int firstSegment, const int lastSegment)
{
    subscribe(RESPONSE_EXTENSION, ++m_sequence, listener);
    CSGRouteTreeExtensionRequest *request = createRequest(REQUEST_EXTENSION);
    request->m_parameters.setSegments(branch, firstSegment, lastSegment);
    request->m_requestSequence = m_sequence;
    post(request);
    return m_sequence;
}

void CSGRouteTreeExtensionProxy::handleMessage(const CSGRouteTreeExtensionMessage &message)
{
    unsigned id = message.m_id;
    unsigned attribute = id;
    unsigned type = message.m_type;
    int valid = 0;
    switch (type) {
    case CHBInterfaceMessage::ATTRIBUTE:
        valid = 1;
    case CHBInterfaceMessage::ATTRIBUTE_ERROR:
        setAttributeState(id, valid ? 2 : 1);
        if (valid) {
            switch (id) {
            case CHBInterfaceMessage::INTERFACE_VERSION:
                m_version = message.interfaceVersion();
                break;
            case ATTRIBUTE_TREE_STATE:
                m_treeState = message.data().treeState();
                break;
            case ATTRIBUTE_TREE_ID:
                m_treeId = message.data().treeId();
                break;
            case ATTRIBUTE_BRANCH_COUNT:
                m_branchCount = message.data().branchCount();
                break;
            case ATTRIBUTE_BRANCH_INDEX:
                m_branchIndex = message.data().branchIndex();
                break;
            case ATTRIBUTE_SELECTION_STATE:
                m_selectionState = message.data().selectionState();
                break;
            case ATTRIBUTE_SELECTION:
                m_selection = message.data().selection();
                break;
            case ATTRIBUTE_SEGMENT_STATE:
                m_segmentState = message.data().segmentState();
                break;
            case ATTRIBUTE_SEGMENT_CARDS:
                m_segmentCards = message.data().segmentCards();
                break;
            case ATTRIBUTE_CALCULATION_STATE:
                m_calculationState = message.data().calculationState();
                break;
            case ATTRIBUTE_UPDATE:
                m_update = message.data().update();
                break;
            }
        }
        break;
    case CHBInterfaceMessage::RESPONSE:
        valid = 1;
    case CHBInterfaceMessage::RESPONSE_ERROR:
        setAttributeState(id, valid ? 2 : 1);
        if (valid) {
            switch (id) {
            case RESPONSE_SEGMENTS:
                m_requestedBranch = message.data().requestedBranch();
                m_firstSegment = message.data().firstSegment();
                m_lastSegment = message.data().lastSegment();
                m_segmentResult = message.data().segmentResult();
                break;
            case RESPONSE_EXTENSION:
                m_extensionBranch = message.data().extensionBranch();
                m_extensionSegment = message.data().extensionSegment();
                m_extensionResult = message.data().extensionResult();
                break;
            case RESPONSE_RELEASE:
                m_releaseResult = message.data().releaseResult();
                break;
            }
        }
        break;
    case CHBInterfaceMessage::REQUEST_REJECTED:
    case CHBInterfaceMessage::REQUEST_FAILED: {
        unsigned response = events.m_responses[id];
        if (response < FIRST_ATTRIBUTE) {
            setAttributeState(response, 1);
            attribute = response;
        }
        break;
    }
    }
    dispatch(attribute, id, type, message.m_sequence);
}
