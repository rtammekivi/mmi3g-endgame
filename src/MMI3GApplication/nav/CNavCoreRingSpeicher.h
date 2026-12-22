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

class CNavCoreRingSpeicher {
public:
    int isInitAndStoreIsOk(unsigned size) __asm__("FUN_08e46048");
    int isReadOk() __asm__("FUN_08e460b8");
    int storeData(const void *data, unsigned size) __asm__("FUN_08e461f8");
    const SNavCoreMessage *peekData(int *size, int *source) __asm__("FUN_08e463a0");
    int peek(void *data, unsigned size, int *length) __asm__("FUN_08e462e8");
    int readDone() __asm__("FUN_08e462fc");
    int nextAuftragsnummer() __asm__("FUN_08e46434");
    int navCoreFreeSize() __asm__("FUN_08e48d6c");
    int freeSize() __asm__("FUN_08e46de4");

private:
    int m_0[4];
};

template <class T> inline unsigned messageSize(const void *message, const T &payload)
{
    return (const char *)&payload - (const char *)message + sizeof(T);
}

#endif
