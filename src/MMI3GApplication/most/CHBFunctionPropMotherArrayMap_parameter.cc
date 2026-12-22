/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN16CHBMessageStreamC1Ev=0x0807dd08 _ZN16CHBMessageStreamC1ERKS_=0x0807d454 _ZN16CHBMessageStreamD1Ev=0x0807d524 _ZN17CHBParameterArrayC1ERKS_=0x080994dc _ZN17CHBParameterArrayD1Ev=0x08099528 */
#include "CHBLogFuncPropDynamicArrayOfRecord.h"

struct CArrayWindow {
    unsigned short m_functionId;
    int m_receiver;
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
    void sendError(unsigned short functionId, unsigned char code, CHBMessageStream info, int receiver)
        __asm__("FUN_0809803c");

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
    virtual void vf78();
    virtual void vf7c();
    virtual void vf80();
    virtual void vf84();
    virtual void vf88();
    virtual void vf8c();
    virtual void vf90();
    virtual void vf94();
    virtual void vf98();
    virtual void vf9c();
    virtual void vfa0();
    virtual void vfa4();
    virtual void vfa8();
    virtual void vfac();
    virtual void vfb0();
    virtual void vfb4();
    virtual void vfb8();
    virtual void sendWindow(CArrayWindow *window);

    void sendParameterStatus(CArrayWindow *window, unsigned short tag, unsigned char position) __asm__("FUN_0923c244");

private:
    int isVisible(unsigned short tag, int index, CArrayWindow *window) __asm__("FUN_0923ba48");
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

void CHBFunctionPropMotherArrayMap::sendParameterStatus(CArrayWindow *window, unsigned short tag,
                                                        unsigned char position)
{
    CHBTrace trace(&traceWindowStatus);
    bool wholeWindow = tag == 0 && position == 0;
    if (wholeWindow) {
        sendWindow(window);
    } else if (!window) {
        hbAssertFailed(1659, sCHBFunctionPropMotherArrayMapCpp);
    } else if (isVisible(tag, -1, window)) {
        CHBMessageStream stream;
        stream.writeByte(tag >> 8);
        stream.writeByte(tag);
        stream.writeByte(position);
        unsigned count = recordCount();
        stream.writeByte(count >> 8);
        stream.writeByte(count);
        unsigned short first = indexOf(window->m_tag);
        stream.writeByte(first >> 8);
        stream.writeByte(first);
        int index = indexOf(tag);
        CHBParameterArray parameters = m_records[index].parameters();
        if (position == 0) {
            for (int column = 0; column < parameters.count(); column++) {
                if (!parameters[column]->writeToStream(&stream))
                    trace.error(sErrorWritingParamD, column);
            }
            sender().send(window, &stream, 12);
        } else if (position <= parameters.count()) {
            if (!parameters[position - 1]->writeToStream(&stream))
                trace.error(sErrorWritingParamD, position - 1);
            sender().send(window, &stream, 12);
        } else {
            CHBMessageStream info;
            unsigned char field = 2;
            info.writeByte(field);
            info.writeByte(tag >> 8);
            info.writeByte(tag);
            m_sender.sendError(window->m_functionId, 6, info, window->m_receiver);
        }
    } else {
        CHBMessageStream info;
        unsigned char field = 1;
        info.writeByte(field);
        info.writeByte(tag >> 8);
        info.writeByte(tag);
        m_sender.sendError(window->m_functionId, 6, info, window->m_receiver);
    }
}
