#ifndef CHBFUNCTIONARRAYWINDOWS_H
#define CHBFUNCTIONARRAYWINDOWS_H

#pragma interface
#include "CHBFunctionWindowMethod.h"

class CHBDynArrayFunction {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0c();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1c();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2c();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3c();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4c();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5c();
    virtual void vf60();
    virtual void vf64();
    virtual void vf68();
    virtual void vf6c();
    virtual void vf70();
    virtual void vf74();
    virtual void vf78();
    virtual void vf7c();
    virtual void insertRows(long long handle, unsigned short tag, unsigned short count, const CHBMessageStream &records);
    virtual void removeRows(long long handle, unsigned short tag, unsigned short count, int withAck);

    void createWindow(long long handle, int receiver, unsigned short size, unsigned char mode) __asm__("FUN_080976a0");
    void destroyWindow(long long handle, unsigned short window) __asm__("FUN_08097bc4");
};

class CHBArrayFunctionBlock : public CHBFunctionBlock {
public:
    CHBDynArrayFunction *findDynArray(unsigned short functionId) __asm__("FUN_08090388");
    CHBDynArrayFunction *findArray(unsigned short functionId) __asm__("FUN_08090140");
    CHBDynArrayFunction *findWindow(unsigned short window) __asm__("FUN_0808edb4");
};

class CHBFunctionDynArrayIns : public CHBFunctionWindowMethod {
public:
    virtual void sendErrorAck(long long handle, int code, const CHBMessageStream &info) __asm__("FUN_09240cc0");
    void readSTARTRESULTACKMessage(CHBMessageStream *stream, int receiver) __asm__("FUN_09240b00");

private:
    unsigned short functionId(long long handle) __asm__("FUN_09240988");
    unsigned short tag(long long handle) __asm__("FUN_092409dc");
    unsigned short count(long long handle) __asm__("FUN_09240a30");
    CHBMessageStream records(long long handle) __asm__("FUN_09240a84");
};

class CHBFunctionDynArrayDel : public CHBFunctionWindowMethod {
public:
    void readSTARTRESULTACKMessage(CHBMessageStream *stream, int receiver) __asm__("FUN_092411bc");
    void readSTARTACKMessage(CHBMessageStream *stream, int receiver) __asm__("FUN_092413ac");

private:
    unsigned short functionId(long long handle) __asm__("FUN_092410c0");
    unsigned short tag(long long handle) __asm__("FUN_09241114");
    unsigned short count(long long handle) __asm__("FUN_09241168");
};

class CHBFunctionDestroyArrayWindow : public CHBFunctionWindowMethod {
public:
    virtual void sendErrorAck(long long handle, int code, const CHBMessageStream &info) __asm__("FUN_09241aac");
    void readSTARTRESULTACKMessage(CHBMessageStream *stream, int receiver) __asm__("FUN_09241934");

private:
    unsigned short windowId(long long handle) __asm__("FUN_092418e0");
};

class CHBFunctionCreateArrayWindow : public CHBFunctionWindowMethod {
public:
    virtual void sendErrorAck(long long handle, int code, const CHBMessageStream &info) __asm__("FUN_092422d8");
    void readSTARTRESULTACKMessage(CHBMessageStream *stream, int receiver) __asm__("FUN_092420a0");

private:
    unsigned short functionId(long long handle) __asm__("FUN_09241f0c");
    unsigned short windowSize(long long handle) __asm__("FUN_09241f60");
    unsigned char mode(long long handle) __asm__("FUN_09241fb4");
};

#endif
