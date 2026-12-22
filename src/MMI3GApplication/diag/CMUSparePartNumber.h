#ifndef DIAG_CMUSPAREPARTNUMBER_H
#define DIAG_CMUSPAREPARTNUMBER_H

#pragma interface

#include "CHBTrace.h"
#include "CHBString.h"

enum {
    PERSISTENCE_SPARE_PART_NUMBER = 0x110006,
    PERSISTENCE_HARDWARE_NUMBER = 0x110010,
    DIAG_KEY_SPARE_PART_NUMBER = 0x5002e
};

extern "C" int hbListAssert(int condition, int line) __asm__("FUN_08c7b6ec");
extern "C" int atomic_sub_value(volatile unsigned *value, unsigned amount) __asm__("FUN_0804aac8");

void traceFatal(CHBTrace &trace, const char *format, ...) __asm__("FUN_08079a2c");
int trim(CHBString &text) __asm__("FUN_08078b58");
void toUpper(CHBString &text) __asm__("FUN_08c79a3c");
CHBString left(const CHBString &text, const CHBStringIterator &end) __asm__("FUN_080792ec");
CHBStringIterator operator+(const CHBStringIterator &position, int count) __asm__("FUN_083be230");

class CPersistenceRequest {
public:
    CPersistenceRequest(long long key);
    CPersistenceRequest *next() const __asm__("FUN_089541b2");
    void setNext(CPersistenceRequest *next) __asm__("FUN_089541c2");

    long long m_key;
    CPersistenceRequest *m_next;
};

class CPersistenceRequestQueue {
public:
    void append(CPersistenceRequest *request) __asm__("FUN_08954348");
    CPersistenceRequest *removeFirst() __asm__("FUN_08954214");
    CPersistenceRequest *first() const { return m_first; }
    int count() const { return m_count; }

private:
    int m_count;
    CPersistenceRequest *m_first;
    CPersistenceRequest *m_last;
};

class CByteArray {
public:
    CByteArray(int size);
    ~CByteArray();
    int size() const __asm__("FUN_08c7aa4c");
    int write(const char *data, int size, int position) __asm__("FUN_08c7ab14");
    char *data() const { return m_block->m_data; }

private:
    struct Block {
        int m_0[2];
        char *m_data;
    };
    Block *m_block;
};

class CByteList {
public:
    const char &operator[](int i) const __asm__("FUN_0832be04");
    int count() const { return m_count; }

private:
    int m_count;
};

class CMUSparePartNumberEvent {
public:
    CMUSparePartNumberEvent(int found);
    CMUSparePartNumberEvent(int found, const CHBString &number);
    ~CMUSparePartNumberEvent() {}
    void send() __asm__("FUN_089554ec");

private:
    int m_found;
    CHBString m_number;
};

class CFileIO {
public:
    int open(const char *name, int flags) __asm__("FUN_08955178");
};

class CMUSparePartNumberFileReader {
public:
    CMUSparePartNumberFileReader();
    ~CMUSparePartNumberFileReader();
    void read(const CHBString &number) __asm__("FUN_08955a7c");

private:
    CFileIO *file() const __asm__("FUN_089552a4");
    int parseLine(const CHBString &line, const CHBString &number) __asm__("FUN_0895550c");
    void parse(const CHBString &number) __asm__("FUN_08955694");

    void *m_file;
};

class CMUSparePartNumberHandler {
public:
    ~CMUSparePartNumberHandler();
};

template <class T> static inline void dispose(T *object)
{
    delete object;
}

void dispose(CFileIO *file) __asm__("FUN_089550fc");

template <class T> class CReferenceCounter {
public:
    ~CReferenceCounter();
    void release();

private:
    int isShared() { return atomic_sub_value(&m_count, 1) != 1; }

    unsigned m_count;
    T *m_object;
};

class CReaderPointer {
public:
    CReaderPointer(CMUSparePartNumberFileReader *reader);
    CMUSparePartNumberFileReader *get() const __asm__("FUN_089545e4");

private:
    void *m_counter;
};

class CDiagResponse {
public:
    void operator()(const long long &key, const CHBString &value, const int &status) __asm__("FUN_08943ee8");
};

class CDiagResponsePointer {
public:
    CDiagResponsePointer(CDiagResponse *response);
    CDiagResponse &operator*() const __asm__("FUN_08943f58");

private:
    void *m_counter;
};

class CSparePartNumberData {
public:
    const CHBString &number() const { return m_number; }
    int isKnown() const { return m_known; }

private:
    int m_0[5];
    int m_known;
    CHBString m_number;
};

class CSPHPersistenceClient {
public:
    virtual ~CSPHPersistenceClient();
    void notify(unsigned id, int enable) __asm__("FUN_08718b30");
    void requestReadArray(int device, long long key) __asm__("FUN_0858904c");
    void requestReadString(int device, long long key) __asm__("FUN_08623808");

private:
    int m_0[6];
};

class CSparePartNumberListener {
public:
    CSparePartNumberListener();
};

class CSparePartNumbers {
public:
    CSparePartNumbers();

protected:
    CHBString m_hardwareNumber;
    CHBString m_sparePartNumber;
};

class CSparePartNumberResult : public CSparePartNumberListener, public CSparePartNumbers {
public:
    CSparePartNumberResult(CDiagResponse *response);

protected:
    CReaderPointer m_reader;
    CDiagResponsePointer m_response;
};

class CSparePartEventHandler {
public:
    virtual ~CSparePartEventHandler();

private:
    int m_0[3];
};

class CMUSparePartNumber : public CSparePartNumberResult,
                           public CSPHPersistenceClient,
                           public CSparePartEventHandler {
public:
    CMUSparePartNumber();
    void requestNumbers() __asm__("FUN_089543cc");
    void numberReceived(const CSparePartNumberData &data) __asm__("FUN_089544b0");
    void responseReadString(int device, long long key, const CHBString &value, const int &error)
        __asm__("FUN_08954608");
    void responseReadArray(int device, long long key, const CByteList &value, const int &error)
        __asm__("FUN_089548a4");

private:
    void toString(const CByteList &value, CHBString &text) __asm__("FUN_08954808");

    CPersistenceRequestQueue m_requests;
    int m_failed;
};

#endif
