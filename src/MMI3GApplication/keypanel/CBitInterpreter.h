#ifndef CBITINTERPRETER_H
#define CBITINTERPRETER_H

#pragma interface
#include "CKeyPanelDevCtrl.h"

class CKeyPanelBuffer {
public:
    CKeyPanelBuffer();
    ~CKeyPanelBuffer();
    CKeyPanelBuffer &operator=(const CKeyPanelBuffer &other) __asm__("FUN_085fd084");
    unsigned char get(int index) const __asm__("FUN_085fbff4");

private:
    unsigned char m_bytes[256];
};

struct CKeyPanelMessage {
    int m_data[5];
    CKeyPanelBuffer m_buffer;
};

class CBitInterpreter {
public:
    virtual ~CBitInterpreter();
    void process(const CKeyPanelMessage &message) __asm__("FUN_085fcc2c");
    void processBinaryKeys(const CKeyPanelBuffer &buffer) __asm__("FUN_085fc624");
    void processSlider1(const CKeyPanelBuffer &buffer) __asm__("FUN_085fc730");
    void processSlider2(const CKeyPanelBuffer &buffer) __asm__("FUN_085fc804");
    void processMFLKeys(const CKeyPanelBuffer &buffer) __asm__("FUN_085fc8d8");
    void processMFLRoller(const CKeyPanelBuffer &buffer) __asm__("FUN_085fca18");
    void processJoystick(const CKeyPanelBuffer &buffer) __asm__("FUN_085fcb28");

private:
    int m_data[3];
    CKeyPanelDevCtrl *m_devCtrl;
    CKeyPanelBuffer m_previous;
};

#endif
