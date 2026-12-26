#ifndef CGDBCONVROUTE_H
#define CGDBCONVROUTE_H

#include "CGdbLineRef.h"
#include "CGdbRawRoute.h"
#include "CHeapObject.h"

#pragma interface

class CGdbMissingBlocks;
struct TGdbConversionInfo;

class CGdbConvRoute : public CHeapObject {
public:
    CGdbConvRoute(int size);
    virtual ~CGdbConvRoute();
    virtual void getDescription(char *description) __asm__("FUN_08cc21dc");

    static CGdbConvRoutePointer create(int size, CGdb *gdb) __asm__("FUN_08cc1278");
    int isForRawRoute(int rawRouteId) const __asm__("FUN_08cb8a6a");
    void clear() __asm__("FUN_08cc11a0");
    void createIndex() __asm__("FUN_08cc20f0");
    void copyFrom(const CGdbConvRoute &other) __asm__("FUN_08cc12c4");

    int convertVectors(const CGdbRawRoutePointer &rawRoute, int count, TGdbConversionInfo &conversion, int loadAndWait,
                       CGdb *gdb, CGdbMissingBlocks *missingBlocks) __asm__("FUN_08cc148c");

    const CGdbLineRef *getUnsorted(int position) const __asm__("FUN_08cc1474");
    const CGdbLineRef *getSorted(int index) const __asm__("FUN_08cc21fc");
    CGdbLineRef *getWritableSorted(int index) __asm__("FUN_08cc2274");
    int getUnsortedPosition(const CGdbLineRef *reference) const __asm__("FUN_08cc22ec");
    const CGdbLineRef *getUnsortedPredecessor(const CGdbLineRef *reference) const __asm__("FUN_08cc23b8");
    const CGdbLineRef *getUnsortedSuccessor(const CGdbLineRef *reference) const __asm__("FUN_08cc2464");
    int getEndRawPos() const __asm__("FUN_08cc2500");
    int findRoutePosForRawPos(int rawPos, int startAt) const __asm__("FUN_08cc1374");
    int findReferencesForRawPos(int rawPos, int &first, int &last) const __asm__("FUN_08cc252c");
    void getReferencesForRawVector(int rawPos, const CGdbLineRef *&first, int &amount, int startIndex) const
        __asm__("FUN_08cc2668");
    int findNextGap(int rawPos, int &position, int &gapRawPos) const __asm__("FUN_08cc258c");
    int getTotalNumberOfReferences() const { return m_numberOfLineRefs; }

    int m_vectorSize;
    int m_numberOfLineRefs;
    int m_36;
    int m_isComplete;
    int m_44;
    CGdbLineRef *m_references;
    CGdbLineRef **m_sorted;
};

#endif
