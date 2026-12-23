#pragma interface

#include "CHBClientBase.h"
#include "CSGRouteTreeExtensionInterface.h"

class CHBClient_08dd320c {
public:
    CHBClient_08dd320c();
    virtual ~CHBClient_08dd320c();
    virtual void onMessage(CHBMessage *msg) = 0;

private:
    int m_4;
    int m_8;
    int m_12;
};

class CSGRouteTreeExtensionClientBase : public CHBClient_08dd320c, public CHBListener_093d4d2c {
public:
    CSGRouteTreeExtensionClientBase(void *context);
    virtual ~CSGRouteTreeExtensionClientBase();
    virtual void onMessage(CHBMessage *msg) __asm__("FUN_08dd2454");
    virtual void onTreeState(const int &treeState, const int &state) __asm__("FUN_08dd2214");
    virtual void onTreeId(const int &treeId, const int &state) __asm__("FUN_08dd2228");
    virtual void onBranchCount(const int &count, const int &state) __asm__("FUN_08dd223c");
    virtual void onBranchIndex(const int &index, const int &state) __asm__("FUN_08dd2250");
    virtual void onSelectionState(const int &selectionState, const int &state) __asm__("FUN_08dd2264");
    virtual void onSelection(const CNavSelection &selection, const int &state) __asm__("FUN_08dd2278");
    virtual void onSegmentState(const int &segmentState, const int &state) __asm__("FUN_08dd228c");
    virtual void onSegmentCards(const CNavSegmentCards &cards, const int &state) __asm__("FUN_08dd22a0");
    virtual void onCalculationState(const int &calculationState, const int &state) __asm__("FUN_08dd22b4");
    virtual void onUpdate(const int &update, const int &state) __asm__("FUN_08dd22c8");
    virtual void onRequest5Error(int error) __asm__("FUN_08dd22dc");
    virtual void onRequest3Error(int error) __asm__("FUN_08dd22f0");
    virtual void onRequest11Error(int error) __asm__("FUN_08dd2304");
    virtual void onSegments(int branch, const int &firstSegment, const int &lastSegment, int result) __asm__("FUN_08dd2318");
    virtual void onRequest0Error(int error) __asm__("FUN_08dd232c");
    virtual void onRequestSegmentsError(int error) __asm__("FUN_08dd2340");
    virtual void onRequestExtensionError(int error) __asm__("FUN_08dd2354");
    virtual void onExtension(int branch, int segment, int result) __asm__("FUN_08dd2368");
    virtual void onRequest4Error(int error) __asm__("FUN_08dd237c");
    virtual void onRequest6Error(int error) __asm__("FUN_08dd2390");
    virtual void onRequest9Error(int error) __asm__("FUN_08dd23a4");
    virtual void onRequest7Error(int error) __asm__("FUN_08dd23b8");
    virtual void onRequest8Error(int error) __asm__("FUN_08dd23cc");
    virtual void onRelease(int result) __asm__("FUN_08dd23e0");
    virtual void onRequest10Error(int error) __asm__("FUN_08dd23f4");
    virtual void onUnknownResponse(unsigned id) __asm__("FUN_08dd2408");
    virtual void notify1() __asm__("FUN_08dd2428");
    virtual void notify2() __asm__("FUN_08dd2444");

    void request(int id, bool start) __asm__("FUN_08dd21cc");

private:
    CSGRouteTreeExtensionProxy *m_broker;
    int m_sequence;
};
