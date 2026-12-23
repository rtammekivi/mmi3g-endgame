/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/swdl -fno-optimize-sibling-calls -fcheck-new */
/* asmtree-syms: _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN12CASWDLStringC1Ev=0x08609ac0 _ZN12CASWDLStringC1EPKc=0x08609af8 _ZN12CASWDLStringC1ERKS_=0x08609b84 _ZN12CASWDLStringD1Ev=0x08609ae0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZdlPv=0x0807e414 _ZdaPv=0x0807e79c _Znwj=0x0807e738 _Znaj=0x0807e760 __udivsi3_i4=0x0804a33c _ZN10CDSIStreamC1Essisii=0x08700b78 __sdivsi3_i4=0x08048e3c */
#include "CHBTrace.h"
#include "libcImports.h"

#pragma interface

extern const CHBTraceInfo s_sendTrace __asm__("d_09cf6070");
extern const char s_adapterFile[] __asm__("s_095d4d18");
extern const char s_sendingPart[] __asm__("s_095d5200");
extern const char s_sending[] __asm__("s_095d525c");

int elapsedTime(int start) __asm__("FUN_080966b0");

struct CDSIAddress {
    short m_type;
    short m_instance;
    int m_proxy;
    short m_function;
};

class CDSIStream {
public:
    CDSIStream(short type, short instance, int proxy, short function, int priority, int size);
    virtual ~CDSIStream();
    short type() const { return m_address.m_type; }
    short instance() const { return m_address.m_instance; }
    int proxy() const { return m_address.m_proxy; }
    short function() const { return m_address.m_function; }
    int capacity() const { return m_capacity; }
    char part() const { return m_part; }
    char parts() const { return m_parts; }
    long long time() const { return m_time; }
    int start() const { return m_start; }
    int headerSize() __asm__("FUN_086fcee4");
    int size() __asm__("FUN_08700ccc");
    static int priority() __asm__("FUN_08700ad0");
    char *buffer() __asm__("FUN_08700418");
    int length() __asm__("FUN_08700428");
    void write(const char *data, int size) __asm__("FUN_087003cc");
    void setLength(int length) __asm__("FUN_086ff930");
    int m_4[5];
    short m_18;
    short m_kind;
    CDSIAddress m_address;
    int m_28;
    char m_part;
    char m_parts;
    long long m_time;
    int m_38;
    int m_size;
    int m_40;
    int m_capacity;
    int m_48;
    int m_start;
};

class CDSIChannel {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual int send(CDSIStream *stream);
    int number() __asm__("FUN_086ff0fc");
};

struct CDSIServiceAdapter {
    int sendStream(CDSIStream *stream) __asm__("FUN_086fe934");
    void recordCall(int, short function, int size, int duration) __asm__("FUN_086fe4dc");
    int m_0[11];
    CDSIChannel *m_channel;
    int m_30[24];
    int m_isMeasuring;
};

int CDSIServiceAdapter::sendStream(CDSIStream *stream)
{
    CHBTrace trace(&s_sendTrace);
    short function;
    if (stream->m_kind == 258) {
        int capacity = stream->capacity();
        int space = capacity - stream->headerSize() - 2;
        int left = stream->size();
        if (left > space) {
            char parts;
            if (left != left / space * space)
                parts = left / space + 1;
            else
                parts = left / space;
            if (!parts)
                parts = 1;
            char part = 1;
            do {
                int chunk = left;
                if (left > space)
                    chunk = space;
                const int size = chunk;
                CDSIStream *packet = new CDSIStream(stream->type(), stream->instance(), stream->proxy(),
                                                    stream->function(), stream->priority(), size + 34);
                if (!packet)
                    hbAssertFailed(193, s_adapterFile);
                packet->m_part = part;
                packet->m_parts = parts;
                packet->m_size = size;
                packet->write(stream->buffer() + stream->headerSize() + (stream->size() - left), size);
                left -= size;
                packet->setLength(packet->length());
                part++;
                if (m_isMeasuring) {
                    function = packet->function();
                    int duration = elapsedTime(packet->start());
                    int length = packet->size();
                    do {
                        recordCall(0, function, length, duration);
                    } while (0);
                }
                if (!m_channel->send(packet)) {
                    if (packet)
                        delete packet;
                    return 0;
                }
            } while (left > 0);
            if (stream)
                delete stream;
            return 1;
        }
        stream->m_part = 1;
        stream->m_parts = 1;
        if (trace.isEnabled(64)) {
            do {
                trace.debug(s_sendingPart, stream->type(), stream->instance(),
                            stream->proxy(), stream->function(), stream->part(), stream->parts(),
                            stream->time(), m_channel->number());
            } while (0);
        }
    } else {
        if (trace.isEnabled(64)) {
            do {
                trace.debug(s_sending, stream->type(), stream->instance(),
                            stream->proxy(), stream->function(), m_channel->number());
            } while (0);
        }
    }
    if (m_isMeasuring) {
        function = stream->function();
        int duration = elapsedTime(stream->start());
        int length = stream->size();
        do {
            recordCall(0, function, length, duration);
        } while (0);
    }
    return m_channel->send(stream);
}
