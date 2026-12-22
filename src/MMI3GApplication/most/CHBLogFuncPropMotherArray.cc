/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most -fno-omit-frame-pointer */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN16CHBMessageStreamC1Ev=0x0807dd08 _ZN16CHBMessageStreamC1ERKS_=0x0807d454 _ZN16CHBMessageStreamD1Ev=0x0807d524 _ZN15CHBLogFuncEventC1Ei=0x0808e734 _ZN15CHBLogFuncEventD1Ev=0x0808e7ba _Znaj=0x0807e760 _ZdaPv=0x0807e79c _Znwj=0x0807e738 _ZdlPv=0x0807e414 _ZN10CHBParaTagC1Ei=0x0809cbd0 _ZN10CHBParaTagD1Ev=0x0809cfb4 _ZN10CHBParaTagC1EiPKv=0x0809cc98 _ZN28CHBLogFuncMethodUnclassifiedC2EP16CHBLogFuncConfig=0x08c64c20 _ZN28CHBLogFuncMethodUnclassifiedD2Ev=0x08c64c44 _ZN11CHBParaByteC1EiPKv=0x0809ca50 memset=0x0804b7cc _ZN14CHBLogFuncBase9sendErrorEih16CHBMessageStream=0x08c6df84 */
#include "CHBLogFuncArrayWindow.h"

extern const CHBTraceInfo traceDestroyWindow __asm__("d_09d0ae70");
extern const char fileName[] __asm__("s_09808650");
extern const char msgNoWindow[] __asm__("s_098086b4");

void CHBLogFuncPropMotherArray::sendViewError(int opType, unsigned short functionId, unsigned char code,
    CHBMessageStream info)
{
    CHBMessageStream stream;
    unsigned char high = functionId >> 8;
    unsigned char low = functionId;
    stream.write(&high, 1);
    stream.write(&low, 1);
    int size = info.m_size;
    if (size > 0) {
        char *data = new char[size];
        if (data) {
            int count = info.read(data, size);
            if (count)
                stream.write(data, count);
            delete[] data;
        }
    }
    CHBLogFuncBase::sendError(opType, code, stream);
}

CHBArrayWindow *CHBLogFuncPropMotherArray::window(unsigned short functionId)
{
    CHBArrayWindow *result = 0;
    for (int i = 0; i < m_windows.count(); i++) {
        CHBArrayWindow *window = m_windows.at(i).m_window;
        if (window->m_functionId == functionId) {
            result = window;
            break;
        }
    }
    return result;
}

void CHBLogFuncPropMotherArray::notifySearched(unsigned short functionId)
{
    CHBArrayWindow *window = this->window(functionId);
    if (window) {
        CHBLogFuncEvent event(21);
        unsigned short device = this->device()->address();
        event.m_device = device;
        event.m_functionId = m_functionId;
        event.m_8 = -1;
        event.m_12 = -1;
        event.m_16 = window->m_windowId;
        notify(&event);
    }
}

void CHBLogFuncPropMotherArray::notifyMoved(unsigned short functionId, unsigned char, unsigned short, unsigned short)
{
    CHBArrayWindow *window = this->window(functionId);
    if (window) {
        CHBLogFuncEvent event(19);
        unsigned short device = this->device()->address();
        event.m_device = device;
        event.m_functionId = m_functionId;
        event.m_8 = -1;
        event.m_12 = -1;
        event.m_16 = window->m_windowId;
        notify(&event);
    }
}

void CHBLogFuncPropMotherArray::removeWindow(unsigned short functionId)
{
    CHBTrace trace(&traceDestroyWindow);
    CHBArrayWindow *window = this->window(functionId);
    if (!m_device) {
        hbAssertFailed(116, fileName);
    } else if (window) {
        unsigned short windowId = window->m_windowId;
        m_windows.remove(window->m_windowId);
        m_device->m_functions.remove(window->m_functionId);
        delete window->m_function;
        delete window;
        CHBLogFuncEvent event(18);
        unsigned short device = this->device()->address();
        event.m_device = device;
        event.m_functionId = m_functionId;
        event.m_8 = -1;
        event.m_12 = -1;
        event.m_16 = windowId;
        notify(&event);
    } else {
        trace.error(msgNoWindow);
    }
}

void CHBLogFuncPropMotherArray::addWindow(unsigned short windowId, unsigned short functionId, unsigned short size,
    unsigned short position)
{
    CHBLogFuncProperty *function = createView(functionId);
    if (!function || !m_device) {
        hbAssertFailed(76, fileName);
    } else {
        CHBArrayWindow *window = new CHBArrayWindow();
        window->m_windowId = windowId;
        window->m_function = function;
        window->m_functionId = functionId;
        window->m_size = size;
        window->m_position = position;
        window->m_16 = 0;
        m_windows.insert(windowId, window);
        m_device->m_functions.insert(functionId, function);
        CHBLogFuncEvent event(17);
        unsigned short device = this->device()->address();
        event.m_device = device;
        event.m_functionId = m_functionId;
        event.m_8 = -1;
        event.m_12 = -1;
        event.m_16 = windowId;
        notify(&event);
    }
}
