#ifndef CMIXERCONTROL_H
#define CMIXERCONTROL_H

#include "CHBTrace.h"

struct CMixerOutput {
    CMixerOutput();
    int m_input;
    int m_output;
    int m_handle;
};

struct CMixerInput {
    CMixerInput(int id, int pin);
    ~CMixerInput();
    int m_id;
    int m_handle;
    int m_pin;
};

class CMixerGraph {
public:
    CMixerGraph();
    virtual ~CMixerGraph();
    int open(int index) __asm__("FUN_087f3874");
    int setInput(const CMixerInput &input) __asm__("FUN_087f3ac4");
    int start() __asm__("FUN_087f39fc");
    int stop() __asm__("FUN_087f3a60");
    int attach(CMixerOutput *out) __asm__("FUN_087f3b70");
    int detach(CMixerOutput *out) __asm__("FUN_087f3c28");
    int setDelay(int ms) __asm__("FUN_087f3cc4");

    int m_handle;
    int m_8;
    int m_c;
    int m_10;
};

class CMixerControl {
public:
    CMixerControl();
    virtual ~CMixerControl();
    int setDelay(unsigned input, int delay) __asm__("FUN_087edac4");
    int connect(unsigned int input, int output, int delay, int d) __asm__("FUN_087ed8c4");
    int disconnect(int output) __asm__("FUN_087eda18");

    CMixerGraph m_graphs[5];
    CMixerOutput m_outputs[5];
};

#endif
