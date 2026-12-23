/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/nav */
/* asmtree-syms: memset=0x0804b7cc */
#include "SotTrace.h"
#include "CCISSotGpsMost.h"

extern const char s_notReadable[] __asm__("s_09928488");
extern const char s_badSize[] __asm__("s_099284c0");
extern const char s_badOrder[] __asm__("s_099284fc");
extern const char s_frequencySet[] __asm__("s_0992854c");
extern const char s_outputFull[] __asm__("s_0992857c");
extern const char s_notWritten[] __asm__("s_099285b0");

int CCISSotGpsMost::checkFrequency()
{
    int frequency = 0;
    int isValid = 1;
    CGpsRingQueue *queue = CGpsRingQueue::requests();
    if (!queue || queue->isEmpty())
        return 0;
    SFrequencyRequest request;
    unsigned int size;
    if (queue->peek(&request, sizeof(request), &size, 0)) {
        sotTrace(&sotWarning, s_notReadable);
        return 0;
    }
    if (size != sizeof(request)) {
        queue->pop();
        isValid = 0;
        sotTrace(&sotWarning, s_badSize, size, sizeof(request));
    } else if (request.m_id == SGpsMessage::SetFrequency) {
        frequency = request.m_frequency;
        if (frequency < 10)
            frequency = 10;
        if (frequency > 60000)
            frequency = 60000;
    } else {
        sotTrace(&sotWarning, s_badOrder);
        isValid = 0;
    }
    queue->pop();
    if (!isValid)
        return 0;
    sotTrace(&sotDebug, s_frequencySet, frequency);
    m_frequency = frequency;
    queue = CGpsRingQueue::instance();
    if (!queue || queue->readerCount() <= 0) {
        sotTrace(&sotWarning, s_outputFull);
        return 0;
    }
    SGpsMessage message;
    memset(&message, 0, sizeof(message));
    message.m_type = request.m_type;
    message.m_id = SGpsMessage::FrequencySet;
    message.m_size = 0;
    *(SGpsRequester *)message.m_values = request.m_requester;
    message.m_values[2] = m_frequency;
    if (queue->put(&message, sizeof(message), 0))
        sotTrace(&sotWarning, s_notWritten);
    return 1;
}
