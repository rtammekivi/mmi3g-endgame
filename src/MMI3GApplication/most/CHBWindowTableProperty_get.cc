/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most -fno-omit-frame-pointer */
/* asmtree-syms: _ZN16CHBMessageStreamC1Ev=0x0807dd08 _ZN16CHBMessageStreamC1ERKS_=0x0807d454 _ZN16CHBMessageStreamD1Ev=0x0807d524 */
#include "CHBFunctionPropSingle.h"

extern const unsigned char opTypeGet __asm__("d_093d8374");

class CHBArrayProperty {
public:
    virtual ~CHBArrayProperty();
    virtual void vf08();
    virtual void vf0c();
    virtual void vf10();
    virtual void vf14();
    virtual int functionId();

    int windowCount() __asm__("FUN_08096bcc");
    int client(int index) __asm__("FUN_08096c44");
    int windowId(int index) __asm__("FUN_08096c28");
};

class CHBArrayPropertyList {
public:
    int count() __asm__("FUN_0808ed20");
    CHBArrayProperty *at(int index) __asm__("FUN_0808ed98");
};

class CHBWindowTableProperty : public CHBFunctionBase {
public:
    void readGETMessage(CHBMessageStream *stream, int receiver) __asm__("FUN_08098c70");
    int setFunction(unsigned char position, int functionId) __asm__("FUN_08098ab4");
    int setClient(unsigned char position, int client) __asm__("FUN_08098a24");
    int setWindow(unsigned char position, int windowId) __asm__("FUN_08098994");
    void setReceiver(int receiver) __asm__("FUN_08099c64");
    CHBArrayPropertyList *arrays() { return (CHBArrayPropertyList *)m_block; }
};

void CHBWindowTableProperty::readGETMessage(CHBMessageStream *stream, const int receiver)
{
    unsigned char entry = 0;
    unsigned char column = 0;
    int valid = 1;

    if (stream->m_size != 2) {
        if (m_repliesToSender) {
            CHBMessageStream info;
            sendError(ERROR_INVALID_LENGTH, info, receiver);
        } else {
            storeError(ERROR_FUNCTION_SPECIFIC, opTypeGet);
            sendStoredError(OPTYPE_ERROR, receiver);
        }
    } else {
        stream->read(&entry, 1);
        stream->read(&column, 1);
        if (arrays()) {
            unsigned char position = 0;
            int i;
            int j;
            unsigned short windowId = 0;
            int client = 0;
            int functionId = 0;
            if (entry == 0) {
                for (i = 0; i < arrays()->count(); i++) {
                    CHBArrayProperty *array = arrays()->at(i);
                    functionId = array->functionId();
                    for (j = 0; j < array->windowCount(); j++) {
                        client = array->client(j);
                        windowId = array->windowId(j);
                        if (column == 0) {
                            valid = valid && setFunction(position, functionId);
                            valid = valid && setClient(position, client);
                            valid = valid && setWindow(position, windowId);
                        } else if (column == 1) {
                            valid = valid && setFunction(position, functionId);
                        } else if (column == 2) {
                            valid = valid && setClient(position, client);
                        } else if (column == 3) {
                            valid = valid && setWindow(position, windowId);
                        }
                        position++;
                    }
                }
            } else {
                for (i = 0; i < arrays()->count(); i++) {
                    CHBArrayProperty *array = arrays()->at(i);
                    functionId = array->functionId();
                    for (j = 0; j < array->windowCount(); j++) {
                        client = array->client(j);
                        windowId = array->windowId(j);
                        if (position == entry - 1)
                            break;
                        position++;
                    }
                    if (position == entry - 1)
                        break;
                }
                if (column == 0) {
                    valid = valid && setFunction(position, functionId);
                    valid = valid && setClient(position, client);
                    valid = valid && setWindow(position, windowId);
                } else if (column == 1) {
                    valid = valid && setFunction(position, functionId);
                } else if (column == 2) {
                    valid = valid && setClient(position, client);
                } else if (column == 3) {
                    valid = valid && setWindow(position, windowId);
                }
            }
        }
        setReceiver(receiver);
        if (valid)
            send();
    }
}
