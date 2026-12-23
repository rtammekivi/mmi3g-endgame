#ifndef CSGROUTETREEEXTENSIONINTERFACE_H
#define CSGROUTETREEEXTENSIONINTERFACE_H

#pragma interface

#include "CHBNetServiceInterfaces.h"

class CHBClient_08dd320c;
class CHBListener_093d4d2c;

class CNavSelection {
public:
    CNavSelection &operator=(const CNavSelection &other) __asm__("FUN_08d66e9c");

private:
    int m_data[184];
};

class CNavSegmentCards {
public:
    CNavSegmentCards &operator=(const CNavSegmentCards &other) __asm__("FUN_08164038");

private:
    int m_data[23];
};

struct CSGRouteTreeExtensionData {
    const int &treeState() const { return m_treeState; }
    const int &treeId() const { return m_treeId; }
    const int &branchCount() const { return m_branchCount; }
    const int &branchIndex() const { return m_branchIndex; }
    const int &selectionState() const { return m_selectionState; }
    const CNavSelection &selection() const { return m_selection; }
    const int &segmentState() const { return m_segmentState; }
    const CNavSegmentCards &segmentCards() const { return m_segmentCards; }
    const int &calculationState() const { return m_calculationState; }
    const int &update() const { return m_update; }
    const int &requestedBranch() const { return m_requestedBranch; }
    const int &firstSegment() const { return m_firstSegment; }
    const int &lastSegment() const { return m_lastSegment; }
    const int &segmentResult() const { return m_segmentResult; }
    const int &extensionBranch() const { return m_extensionBranch; }
    const int &extensionSegment() const { return m_extensionSegment; }
    const int &extensionResult() const { return m_extensionResult; }
    const int &releaseResult() const { return m_releaseResult; }

    int m_treeState;
    int m_treeId;
    int m_branchCount;
    int m_branchIndex;
    int m_selectionState;
    CNavSelection m_selection;
    int m_segmentState;
    CNavSegmentCards m_segmentCards;
    int m_calculationState;
    int m_update;
    int m_requestedBranch;
    int m_firstSegment;
    int m_lastSegment;
    int m_segmentResult;
    int m_extensionBranch;
    int m_extensionSegment;
    int m_extensionResult;
    int m_releaseResult;
};

struct CSGRouteTreeExtensionMessage : public CHBInterfaceMessage {
    const CSGRouteTreeExtensionData &data() const { return m_data; }

    CSGRouteTreeExtensionData m_data;
};

struct CSGRouteTreeExtensionParameters {
    void setSegments(int branch, int firstSegment, int lastSegment)
    {
        m_branch = branch;
        m_firstSegment = firstSegment;
        m_lastSegment = lastSegment;
    }

    int m_0[10];
    int m_branch;
    int m_firstSegment;
    int m_lastSegment;
};

struct CSGRouteTreeExtensionRequest : public CHBInterfaceMessage {
    CSGRouteTreeExtensionParameters m_parameters;
};

class CSGRouteTreeExtensionProxy : public CHBInterfaceProxy {
public:
    static CSGRouteTreeExtensionProxy *attach(void *context, CHBListener_093d4d2c *listener) __asm__("FUN_08dd27bc");
    void detach(CHBClient_08dd320c *client) __asm__("FUN_08dd285c");
    void removeListener(CHBListener_093d4d2c *listener) __asm__("FUN_08dd27ec");
    void request(int id, CHBClient_08dd320c *client) __asm__("FUN_08dd2834");
    void cancel(int id, CHBClient_08dd320c *client) __asm__("FUN_08dd2848");

    void handleMessage(const CSGRouteTreeExtensionMessage &message) __asm__("FUN_08dd2d50");
    int requestSegments(void *listener, int branch, int firstSegment, int lastSegment) __asm__("FUN_08dd2964");
    int requestExtension(void *listener, int branch, int firstSegment, int lastSegment) __asm__("FUN_08dd29c8");

    const int &treeState(int &state) const { state = m_treeStateState; return m_treeState; }
    const int &treeId(int &state) const { state = m_treeIdState; return m_treeId; }
    const int &branchCount(int &state) const { state = m_branchCountState; return m_branchCount; }
    const int &branchIndex(int &state) const { state = m_branchIndexState; return m_branchIndex; }
    const int &selectionState(int &state) const { state = m_selectionStateState; return m_selectionState; }
    const CNavSelection &selection(int &state) const { state = m_selectionValueState; return m_selection; }
    const int &segmentState(int &state) const { state = m_segmentStateState; return m_segmentState; }
    const CNavSegmentCards &segmentCards(int &state) const { state = m_segmentCardsState; return m_segmentCards; }
    const int &calculationState(int &state) const { state = m_calculationStateState; return m_calculationState; }
    const int &update(int &state) const { state = m_updateState; return m_update; }
    const int &requestedBranch() const { return m_requestedBranch; }
    int requestedBranchState() const { return m_requestedBranchState; }
    const int &firstSegment() const { return m_firstSegment; }
    int firstSegmentState() const { return m_firstSegmentState; }
    const int &lastSegment() const { return m_lastSegment; }
    int lastSegmentState() const { return m_lastSegmentState; }
    const int &segmentResult() const { return m_segmentResult; }
    int segmentResultState() const { return m_segmentResultState; }
    const int &extensionBranch() const { return m_extensionBranch; }
    int extensionBranchState() const { return m_extensionBranchState; }
    const int &extensionSegment() const { return m_extensionSegment; }
    int extensionSegmentState() const { return m_extensionSegmentState; }
    const int &extensionResult() const { return m_extensionResult; }
    int extensionResultState() const { return m_extensionResultState; }
    const int &releaseResult() const { return m_releaseResult; }
    int releaseResultState() const { return m_releaseResultState; }

private:
    CSGRouteTreeExtensionRequest *createRequest(int id) __asm__("FUN_08dd2874");

    int m_treeState;
    int m_treeId;
    int m_branchCount;
    int m_branchIndex;
    int m_selectionState;
    CNavSelection m_selection;
    int m_segmentState;
    CNavSegmentCards m_segmentCards;
    int m_calculationState;
    int m_update;
    int m_selectionValueState;
    int m_segmentCardsState;
    int m_updateState;
    int m_selectionStateState;
    int m_branchCountState;
    int m_calculationStateState;
    int m_treeStateState;
    int m_treeIdState;
    int m_branchIndexState;
    int m_segmentStateState;
    int m_requestedBranchState;
    int m_lastSegmentState;
    int m_firstSegmentState;
    int m_segmentResultState;
    int m_extensionSegmentState;
    int m_extensionResultState;
    int m_extensionBranchState;
    int m_releaseResultState;
    int m_requestedBranch;
    int m_firstSegment;
    int m_lastSegment;
    int m_segmentResult;
    int m_extensionBranch;
    int m_extensionSegment;
    int m_extensionResult;
    int m_releaseResult;
};

#endif
