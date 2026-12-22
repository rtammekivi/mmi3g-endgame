/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN11CIconBitmapD1Ev=0x08c74f10 */
#include "CIconrendererImpl.h"
#include "CHBTrace.h"

extern const CHBTraceInfo traceDevctl __asm__("d_09ce0300");

extern const char s_devctl[] __asm__("s_0955c91c");
extern const char s_readBytes[] __asm__("s_0955c948");
extern const char s_readOk[] __asm__("s_0955c964");
extern const char s_fetchObject[] __asm__("s_0955c980");
extern const char s_foundObject[] __asm__("s_0955c994");
extern const char s_alloc[] __asm__("s_0955c9a4");
extern const char s_noMemory[] __asm__("s_0955c9c4");
extern const char s_noObject[] __asm__("s_0955c9d0");
extern const char s_foundNoObject[] __asm__("s_0955ca00");
extern const char s_unknownCommand[] __asm__("s_0955ca14");
extern const char s_readFailed[] __asm__("s_0955ca28");
extern const char s_wrapperBroken[] __asm__("s_0955ca60");

void *allocate(unsigned size) __asm__("FUN_0805e5e0");
void release(void *data) __asm__("FUN_0805e7a0");
int lastError() __asm__("FUN_08080a04");
int *errorNumber() __asm__("FUN_0804acc0");

struct CIconImageHeader {
    unsigned short m_width;
    unsigned short m_height;
    int m_format;
};

void CIconrendererDevice::devctl(CHBPOSIXDevice *device, int request, const CIconDeviceCommand *command)
{
    CHBTrace trace(&traceDevctl);
    trace.info(s_devctl, command->m_bytesToRead, command->m_bytesToWrite);
    if (command->m_bytesToRead > 3) {
        int id;
        int count = device->readFromClient(request, &id, 4);
        trace.info(s_readBytes, count);
        if (count == 4) {
            trace.info(s_readOk);
            switch (command->m_command) {
            case 0xfffc0501: {
                CIconBitmap bitmap;
                trace.info(s_fetchObject, id);
                int format = 0;
                int found = m_archive->load(id, bitmap, format);
                if (found == 1 && format == 7) {
                    trace.info(s_foundObject);
                    CIconImageHeader header;
                    header.m_width = bitmap.width();
                    header.m_height = bitmap.height();
                    header.m_format = 1;
                    int size = header.m_width * header.m_height * 4 + 8;
                    if (trace.isEnabled(64))
                        trace.debug(s_alloc, header.m_width, header.m_height, 8, size);
                    CIconImageHeader *image = (CIconImageHeader *)allocate(size);
                    if (image) {
                        *image = header;
                        int offset = 0;
                        void *pixels = image + 1;
                        int lines = 1;
                        m_archive->convert(bitmap, format, 5, &pixels, &offset, &lines);
                        device->writeToClient(request, image, size, size);
                        release(image);
                    } else {
                        trace.info(s_noMemory);
                        device->replyError(request, -1);
                    }
                } else {
                    trace.info(s_noObject, found, format);
                    device->replyError(request, -1);
                }
                break;
            }
            case 0xfffc0505: {
                CIconBitmap bitmap;
                if (m_archive->load(id, bitmap)) {
                    trace.info(s_foundObject);
                    int size = bitmap.width() * bitmap.height() * 4 + 8;
                    device->writeToClient(request, &size, 4, 4);
                } else {
                    trace.info(s_foundNoObject);
                    device->replyError(request, -1);
                }
                break;
            }
            default:
                trace.info(s_unknownCommand, command->m_command);
                device->replyError(request, -1);
                break;
            }
        } else {
            if (trace.isEnabled(64))
                trace.debug(s_readFailed, lastError(), *errorNumber());
            device->replyError(request, -1);
        }
    } else {
        trace.info(s_wrapperBroken);
        device->replyError(request, -1);
    }
}
