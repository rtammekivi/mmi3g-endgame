/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN16CHBMessageStreamC1Ev=0x0807dd08 _ZN16CHBMessageStreamD1Ev=0x0807d524 _ZN17CHBParameterArrayC1ERKS_=0x080994dc _ZN17CHBParameterArrayD1Ev=0x08099528 */
#include "CHBLogFuncPropDynamicArrayOfRecord.h"

struct CArrayWindow {
    int m_0[2];
    unsigned short m_tag;
    unsigned short m_size;
};

class CArrayWindowSender {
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
    virtual void send(CArrayWindow *window, CHBMessageStream *stream, int opType);

private:
    int m_4[7];
};

class CHBFunctionPropMotherArrayMap {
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
    virtual unsigned recordCount();

    void sendWindowStatus(CArrayWindow *window) __asm__("FUN_0923c05c");

private:
    CArrayWindowSender &sender() { return m_sender; }
    int indexOf(unsigned short tag) __asm__("FUN_080a19b0");

    char m_4[228];
    unsigned char m_columns;
    char m_233[187];
    CHBParameterRecords m_records;
    char m_452[64];
    CArrayWindowSender m_sender;
    int m_548[15];
    int m_allowsEmpty;
};

extern const CHBTraceInfo traceWindowStatus __asm__("d_09d835d8");
extern const char sCHBFunctionPropMotherArrayMapCpp[] __asm__("s_099ef264");
extern const char sErrorWritingParamD[] __asm__("s_099ef288");
extern const char sInvalidStartingTag[] __asm__("s_099ef2a0");

void CHBFunctionPropMotherArrayMap::sendWindowStatus(CArrayWindow *window)
{
    CHBTrace trace(&traceWindowStatus);
    if (!window) {
        hbAssertFailed(1740, sCHBFunctionPropMotherArrayMapCpp);
    } else {
    CHBMessageStream stream;
    stream.writeByte(0);
    stream.writeByte(0);
    stream.writeByte(0);
    unsigned count = recordCount();
    stream.writeByte(count >> 8);
    stream.writeByte(count);
    int first = indexOf(window->m_tag);
    if (first == -1 && m_allowsEmpty && !window->m_tag)
        first = 0;
    if (first != -1) {
        unsigned short start = first;
        stream.writeByte(start >> 8);
        stream.writeByte(start);
        unsigned short end = start + window->m_size < m_records.count() ? start + window->m_size : m_records.count();
        for (unsigned short row = start; row < end; row++) {
            CHBParameterArray parameters = m_records[row].parameters();
            for (int column = 0; column < m_columns; column++) {
                if (!parameters[column]->writeToStream(&stream))
                    trace.error(sErrorWritingParamD, column);
            }
        }
        sender().send(window, &stream, 12);
    } else {
        trace.error(sInvalidStartingTag);
    }
    }
}
