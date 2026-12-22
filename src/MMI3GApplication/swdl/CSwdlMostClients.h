#ifndef CSWDLMOSTCLIENTS_H
#define CSWDLMOSTCLIENTS_H

#pragma interface

class CSwdlMostControl {
public:
    CSwdlMostControl();
    ~CSwdlMostControl();
    void start() __asm__("FUN_086a9fd4");
    virtual void control0();
    virtual void control1();
    virtual void control2();
    int m_4[3];
};

class CSwdlMostClient {
public:
    CSwdlMostClient();
    ~CSwdlMostClient();
    virtual void client0();
    int m_4[3];
};

#endif
