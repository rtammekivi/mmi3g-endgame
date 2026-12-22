#ifndef CTMCTEXTOUTPUT_H
#define CTMCTEXTOUTPUT_H

#pragma interface

struct STmcTextRequest {
    int m_0[2];
    int m_status;
    int m_12;
    int m_16;
    int m_kind;
    int m_24[65];
};

class CTmcTextSink {
public:
    virtual int write(STmcTextRequest *request, int *remaining, int size, const char *text, int kind);
};

struct STmcTextOutput {
    CTmcTextSink *m_sink;
    int m_size;
    int m_request[4];
};

#endif
