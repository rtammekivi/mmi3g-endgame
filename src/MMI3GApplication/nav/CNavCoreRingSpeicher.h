#ifndef CNAVCORERINGSPEICHER_H
#define CNAVCORERINGSPEICHER_H

struct SNavCoreMessage {
    int m_auftragsnummer;
    int m_auftragstyp;
};

struct SNavCoreError : public SNavCoreMessage {
    int m_client;
    int m_error;
    int m_failedTyp;
    char m_text[1];
};

class CNavOrderTypeList {
public:
    CNavOrderTypeList(int capacity);
    ~CNavOrderTypeList();
    void append(const int &order) __asm__("FUN_0806dfe8");
    void insert(int index, int count, const int *orders) __asm__("FUN_0806dee8");
    void resize(int count, const int &order) __asm__("FUN_0806de7c");

private:
    int m_0[4];
};

struct SNavRing {
    int m_0[3];
    int m_first;
    int m_last;
    int m_count;
    int m_slotSize;
    const int *m_sizes;
    const int *m_sources;
    const char *m_data;
};

struct SNavDataQueue;

class CNavCoreRingSpeicher {
public:
    int isInitAndStoreIsOk(unsigned size) __asm__("FUN_08e46048");
    int isReadOk() __asm__("FUN_08e460b8");
    int storeData(const void *data, unsigned size) __asm__("FUN_08e461f8");
    const SNavCoreMessage *peekData(int *size, int *source) __asm__("FUN_08e463a0");
    int peek(void *data, unsigned size, int *length) __asm__("FUN_08e462e8");
    int readDone() __asm__("FUN_08e462fc");
    int nextAuftragsnummer() __asm__("FUN_08e46434");
    int openOutputChannel() __asm__("FUN_08e48d6c");
    int setNotificationOn(const CNavOrderTypeList &orders, void *reader) __asm__("FUN_08e46494");
    int setNotificationOff(const CNavOrderTypeList &orders, void *reader) __asm__("FUN_08e464d4");
    int isInit() __asm__("FUN_08e45fe0");
    int openRouteDisplayChannel() __asm__("FUN_08e49264");
    int openPositioningChannel() __asm__("FUN_08e4975c");
    int openNewTripChannel() __asm__("FUN_08e48874");
    int openControlChannel() __asm__("FUN_08e4837c");
    int openDistanceTimeChannel() __asm__("FUN_08e49c54");
    int openServiceChannel() __asm__("FUN_08e46de4");

    int isReadInit() __asm__("FUN_08e45f98");
    int store(const void *data, unsigned size) __asm__("FUN_08e46124");
    int copy(void *data, unsigned size, int *length) __asm__("FUN_08e4620c");

private:
    SNavRing *(*m_writeRing)();
    SNavRing *(*m_readRing)();
    SNavDataQueue *(*m_writeQueue)();
    SNavDataQueue *(*m_readQueue)();
};

inline unsigned dataOffset(const void *message, const void *data)
{
    return (const char *)data - (const char *)message;
}

template <class T> inline unsigned messageSize(const void *message, const T &payload)
{
    return (const char *)&payload - (const char *)message + sizeof(T);
}

#endif
