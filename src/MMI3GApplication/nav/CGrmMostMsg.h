#ifndef CGRMMOSTMSG_H
#define CGRMMOSTMSG_H

#pragma interface

#include "CGrmCommunication.h"
#include "CGrmNodeInfo.h"

class CHRINode;
class CHRIGuidedTour;

class CMostMsgBuffer {
public:
    CMostMsgBuffer(char *data, int size);

    int m_0;
    char *m_data;
    int m_size;
};

class CNetworkShort;
class CNetworkLong;

class CMostMsgStream {
public:
    int writeOption(const int &option) __asm__("FUN_08204f78");
    int writePlainText(SFieldText text) __asm__("FUN_08204f30");
    int writeText(const SFieldText &text) __asm__("FUN_08204fe8");
    CMostMsgStream(CMostMsgBuffer *buffer);

    void clear() __asm__("FUN_0820410c");
    int position() const __asm__("FUN_08204130");
    void setPosition(int position) __asm__("FUN_08204570");
    void advance(int size) __asm__("FUN_08204140");
    char *data() const __asm__("FUN_08204154");
    unsigned short size() const __asm__("FUN_082046ac");
    int isEmpty() const { return isZero(size()); }
    unsigned available() const __asm__("FUN_082046bc");
    int hasSpace(unsigned size) const { return available() >= size; }
    int writeByte(const char &value) __asm__("FUN_08204a44");
    int writeCount(const int &value) __asm__("FUN_082041b0");
    int writeLong(const int &value) __asm__("FUN_082041d4");
    int writeNetworkShort(const CNetworkShort &value) __asm__("FUN_08204778");
    int writeNetworkLong(const CNetworkLong &value) __asm__("FUN_08204594");
    void replaceNetworkLong(const CNetworkLong &value, int position) __asm__("FUN_082045b4");

private:
    static int isZero(const unsigned short &value) { return value == 0; }

    int m_0;
    CMostMsgBuffer *m_buffer;
    int m_position;
};

typedef int (*GrmMostCallback)(const SGrmSender *sender, const char *data, int size);

class CGrmMostMsg {
public:
    CGrmMostMsg(const char *name);
    virtual ~CGrmMostMsg();
    virtual void pad2();
    virtual int isFinished() const;
    virtual void setResultOption(int option);
    virtual void pad5();
    virtual int addNode(const CGrmNodeInfo *node) = 0;
    virtual void setEntryCount(int count) = 0;
    virtual void pad8();
    virtual void setNode(unsigned short id);

    void sendError() __asm__("FUN_08207370");
    void send() __asm__("FUN_08207488");

protected:
    enum { eData = 4020 };

    int resultType(int orderType) const __asm__("FUN_0820733e");

    int m_count;
    int m_isWritable;
    CMostMsgBuffer m_buffer;
    CMostMsgStream m_stream;
    const char *m_name;
    int m_orderNumber;
    int m_orderType;
    SGrmSender m_sender;
    GrmMostCallback m_callback;
    int m_60;
    int m_resultOption;
    char m_data[eData];
};

class CGrmMostMsgRouteInfo : public CGrmMostMsg {
public:
    CGrmMostMsgRouteInfo();
    virtual ~CGrmMostMsgRouteInfo();

    int add(int route, int number) __asm__("FUN_08204414");

private:
    struct SEntry {
        unsigned short m_length;
        short m_previousLength;
        int m_route;
        int m_8;
        int m_12;
        int m_16;
        char m_text[128];
    };

    void begin() __asm__("FUN_082041f4");
    void writeEntryCount(int count) __asm__("FUN_08204348");
    unsigned short addEntry(int route, int number, unsigned short previousLength) __asm__("FUN_08204370");

    unsigned short m_length;
    int m_countPosition;
    int m_startPosition;
};

class CGrmMostMsgReorder : public CGrmMostMsg {
public:
    CGrmMostMsgReorder();
    virtual ~CGrmMostMsgReorder();

    int add(short segment) __asm__("FUN_08204838");

private:
    void begin() __asm__("FUN_08204798");
    void writeEntryCount(int count) __asm__("FUN_0820470c");

    int m_startPosition;
    int m_countPosition;
};

class CGrmRawNodes {
public:
    void clear() __asm__("FUN_082295c8");

private:
    int m_0[10];
};

class CNavFieldText {
public:
    int size() const __asm__("FUN_08ea0cd8");
    int pack(char *to, unsigned size) const __asm__("FUN_08ea0d14");
};

class CFieldText;
struct SManeuverSymbol;

class CGrmFieldWriter {
public:
    int writeText(int option, const CNavFieldText *text) __asm__("FUN_082051d4");
    int writeText(int option, int isPlain, SFieldText text) __asm__("FUN_08205014");
    void init(CMostMsgStream *stream, const CGrmNodeOptions *selection) __asm__("FUN_08204f5c");
    int count() const __asm__("FUN_082050ac");

    int writeText(int option, const CFieldText &text) __asm__("FUN_08205cb0");
    int writeInt(int option, const int &value) __asm__("FUN_08205308");
    int writeByte(int option, const char &value) __asm__("FUN_08205c4c");
    int writeShort(int option, const short &value) __asm__("FUN_08205d78");
    int writeNumber(int option, const int &value) __asm__("FUN_08205e64");
    int writeState(int option, const int &state) __asm__("FUN_08205e00");
    int writePosition(int option, const CNavPointValue &position) __asm__("FUN_08205d14");
    int writePositionPair(int option, const CNavPointPair &position) __asm__("FUN_08206074");
    int writeRectangle(int option, const SWgsRectangle &rectangle) __asm__("FUN_08205ee8");
    int writeSymbol(int option, const SManeuverSymbol &symbol) __asm__("FUN_08205f6c");
    int writeTrail(int option, int trail) __asm__("FUN_08205150");
    int writeLanes(int option, const int *lanes) __asm__("FUN_08205ff0");
    int writeSegment(int option, const CHRISegmentId &id) __asm__("FUN_082055fc");
    int writeRoute(int option, const int &route) __asm__("FUN_082060fc");
    int writeFlag(int option) __asm__("FUN_08204f9c");
    int isWritten() const __asm__("FUN_082050bc");

private:
    CMostMsgStream *m_stream;
    const CGrmNodeOptions *m_selection;
    int m_count;
    int m_isWritten;
};

class CGrmMostMsgHRIBase : public CGrmMostMsg {
public:
    CGrmMostMsgHRIBase(const char *name);
    virtual ~CGrmMostMsgHRIBase();

    int addTourDestination(CHRIGuidedTour *node, const void *selection) __asm__("FUN_08205668");
    int addTourSegment(CHRIGuidedTour *node, const void *selection) __asm__("FUN_082056d0");
    int addTrailSegment(CHRINode *node, const void *selection) __asm__("FUN_082058e4");
    int addSpecialSegment(const CHRISegmentId *id, const void *selection, int isActive, int length)
        __asm__("FUN_08205aa8");

protected:
    int trailPosition(int trail, int isEnd, SNavPosition *position) __asm__("FUN_082054e8");
    int writeNode(CMostMsgStream *stream, const CGrmNodeInfo *node, int *isRaw) __asm__("FUN_08207014");
    int writeRawNode(CMostMsgStream *stream, const CGrmNodeInfo *node) __asm__("FUN_0820546c");
    int writeFields(CGrmFieldWriter *writer, const CGrmNodeInfo *node) __asm__("FUN_0820693c");
    void readSymbol(const int *maneuver, SManeuverSymbol *symbol) __asm__("FUN_08205398");
    void traceNode(const CGrmNodeInfo *node) __asm__("FUN_08206170");
    void setFieldCountData(char *data) __asm__("FUN_082052ac");
    void setFieldCount(int count) __asm__("FUN_082052c0");

    CGrmRawNodes m_rawNodes;
    char *m_fieldCountData;
};

class CGrmMostMsgMRD : public CGrmMostMsgHRIBase {
public:
    CGrmMostMsgMRD();
    virtual ~CGrmMostMsgMRD();

    virtual int addNode(const CGrmNodeInfo *node) __asm__("FUN_08204afc");

private:
    void begin() __asm__("FUN_08204a68");

    int m_optionPosition;
    int m_countPosition;
};

class CGrmMostMsgHRI : public CGrmMostMsgHRIBase {
public:
    CGrmMostMsgHRI();
    virtual ~CGrmMostMsgHRI();

    virtual int addNode(const CGrmNodeInfo *node) __asm__("FUN_08204e54");

private:
    void begin() __asm__("FUN_08204d2c");
    int writeEntry(CMostMsgStream *stream, const CGrmNodeInfo *node) __asm__("FUN_08204de4");

    int m_optionPosition;
    int m_nodePosition;
    int m_countPosition;
};

#endif
