#ifndef CGRMMOSTMSG_H
#define CGRMMOSTMSG_H

#pragma interface

#include "CGrmCommunication.h"

class CMostMsgBuffer {
public:
    CMostMsgBuffer(char *data, int size);

private:
    int m_0;
    char *m_data;
    int m_size;
};

class CNetworkShort;
class CNetworkLong;

class CMostMsgStream {
public:
    CMostMsgStream(CMostMsgBuffer *buffer);

    void clear() __asm__("FUN_0820410c");
    int position() const __asm__("FUN_08204130");
    void setPosition(int position) __asm__("FUN_08204570");
    void advance(int size) __asm__("FUN_08204140");
    char *data() const __asm__("FUN_08204154");
    int size() const __asm__("FUN_082046ac");
    unsigned available() const __asm__("FUN_082046bc");
    int hasSpace(unsigned size) const { return available() >= size; }
    int writeByte(const char &value) __asm__("FUN_08204a44");
    int writeCount(const int &value) __asm__("FUN_082041b0");
    int writeLong(const int &value) __asm__("FUN_082041d4");
    int writeNetworkShort(const CNetworkShort &value) __asm__("FUN_08204778");
    int writeNetworkLong(const CNetworkLong &value) __asm__("FUN_08204594");
    void replaceNetworkLong(const CNetworkLong &value, int position) __asm__("FUN_082045b4");

private:
    int m_0;
    CMostMsgBuffer *m_buffer;
    int m_position;
};

struct SGrmNodeInfo {
    char m_0[3856];
    int m_hasMore;
    char m_3860[260];
    unsigned short m_id;
    char m_4122[1710];
    int m_selection[1];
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
    virtual void pad6() = 0;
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

class CGrmFieldWriter {
public:
    void init(CMostMsgStream *stream, const int *selection) __asm__("FUN_08204f5c");
    int count() const __asm__("FUN_082050ac");

private:
    CMostMsgStream *m_stream;
    const int *m_selection;
    int m_count;
    int m_isWritten;
};

class CGrmMostMsgNodes : public CGrmMostMsg {
public:
    CGrmMostMsgNodes(const char *name);
    virtual ~CGrmMostMsgNodes();

protected:
    int writeNode(CMostMsgStream *stream, const SGrmNodeInfo *node, int *isRaw) __asm__("FUN_08207014");
    int writeRawNode(CMostMsgStream *stream, const SGrmNodeInfo *node) __asm__("FUN_0820546c");
    int writeFields(CGrmFieldWriter *writer, const SGrmNodeInfo *node) __asm__("FUN_0820693c");
    void setFieldCountData(char *data) __asm__("FUN_082052ac");
    void setFieldCount(int count) __asm__("FUN_082052c0");

    CGrmRawNodes m_rawNodes;
    char *m_fieldCountData;
};

class CGrmMostMsgMRD : public CGrmMostMsgNodes {
public:
    CGrmMostMsgMRD();
    virtual ~CGrmMostMsgMRD();

    int add(const SGrmNodeInfo *node) __asm__("FUN_08204afc");

private:
    void begin() __asm__("FUN_08204a68");

    int m_optionPosition;
    int m_countPosition;
};

class CGrmMostMsgHRI : public CGrmMostMsgNodes {
public:
    CGrmMostMsgHRI();
    virtual ~CGrmMostMsgHRI();

    int add(const SGrmNodeInfo *node) __asm__("FUN_08204e54");

private:
    void begin() __asm__("FUN_08204d2c");
    int writeEntry(CMostMsgStream *stream, const SGrmNodeInfo *node) __asm__("FUN_08204de4");

    int m_optionPosition;
    int m_nodePosition;
    int m_countPosition;
};

#endif
