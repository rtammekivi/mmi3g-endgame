#ifndef CTMCTRACESTREAM_H
#define CTMCTRACESTREAM_H

#pragma interface

class CTmcTraceRecord {
public:
    virtual ~CTmcTraceRecord();

protected:
    char m_4[32];
};

struct STmcTracedGroup {
    unsigned short m_code;
    unsigned char m_table;
    unsigned char m_service;
    unsigned char m_kind;
    char m_data[5];
};

class CTmcGroupRecord : public CTmcTraceRecord {
public:
    CTmcGroupRecord(const STmcTracedGroup *group);
    virtual ~CTmcGroupRecord();
};

class CTmcSdtpRecord : public CTmcTraceRecord {
public:
    CTmcSdtpRecord(int kind, int service, const char *data, unsigned size);
    virtual ~CTmcSdtpRecord();

private:
    char m_36[12];
};

class CTmcTraceStream {
public:
    CTmcTraceStream(void *context, char *buffer, unsigned size);
    int write(const CTmcTraceRecord *record);

private:
    int m_0[3];
};

extern char tmcTraceContext[] __asm__("d_09a5b674");
int navTraceEnabled(void *context) __asm__("FUN_08e8319c");

#endif
