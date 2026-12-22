/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/swdl -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN12CASWDLStringC1Ev=0x08609ac0 _ZN12CASWDLStringC1EPKc=0x08609af8 _ZN12CASWDLStringC1ERKS_=0x08609b84 _ZN12CASWDLStringD1Ev=0x08609ae0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZdlPv=0x0807e414 _ZdaPv=0x0807e79c _Znwj=0x0807e738 _Znaj=0x0807e760 __udivsi3_i4=0x0804a33c  */
#include "CHBString.h"
#include "CHBTrace.h"

#pragma interface

extern const CHBTraceInfo s_receiveTrace __asm__("d_09cf60e0");
extern const char s_channelFile[] __asm__("s_095d560c");
extern const char s_receivingPart[] __asm__("s_095d5684");
extern const char s_indexInvalid[] __asm__("s_095d56e4");
extern const char s_countInvalid[] __asm__("s_095d571c");
extern const char s_noPacket[] __asm__("s_095d5760");
extern const char s_receiving[] __asm__("s_095d5778");
extern const char s_noAdapter[] __asm__("s_095d57bc");
extern const char s_adapterMissing[] __asm__("s_095d57e8");
extern int s_channelState __asm__("d_09cf5e04");

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
int waitForState(int *state) __asm__("FUN_086fb6d4");

class CDSIStream {
public:
    virtual void v0();
    virtual void release();
    int size() __asm__("FUN_08701638");
    const char *data() __asm__("FUN_08701680");
    void append(const char *data, int size) __asm__("FUN_087016c4");
    CHBString text(int isFull) __asm__("FUN_08701228");
    short type() const { return m_type; }
    short instance() const { return m_instance; }
    int packetType() const { return m_packetType; }
    short serial() const { return m_serial; }
    char index() const { return m_index; }
    char count() const { return m_count; }
    long long time() const { return m_time; }
    int m_4[5];
    short m_18;
    short m_format;
    short m_type;
    short m_instance;
    int m_packetType;
    short m_serial;
    short m_26;
    int m_28;
    char m_index;
    char m_count;
    long long m_time;
    int m_38;
    int m_size;
};

class CDSIServiceAdapter {
public:
    virtual void process(CDSIStream *stream);
    virtual int accepts(CDSIStream *stream);
};

struct CDSIStreamList {
    void append(CDSIStream *const &stream) __asm__("FUN_0805f580");
    CDSIStream *&operator[](int index) __asm__("FUN_0805f3e4");
    void remove(int first, int last) __asm__("FUN_080772e0");
    int count() const { return m_count; }
    int m_count;
    int m_4[3];
};

struct CDSIAdapterList {
    CDSIServiceAdapter *&operator[](int index) __asm__("FUN_0805f3e4");
    int count() const { return m_count; }
    int m_count;
    int m_4[3];
};

class CDSIChannel {
public:
    virtual void v0();
    int receive(CDSIStream *stream) __asm__("FUN_086ff2f4");
    int sendAsyncException(int type, int id, int code, const CHBString &text, int serial) __asm__("FUN_086fef64");
    void addPart(CDSIStream *part) { m_parts.append(part); }
    CDSIAdapterList m_adapters;
    CDSIStreamList m_parts;
    int m_24;
    int m_number;
};

int CDSIChannel::receive(CDSIStream *stream)
{
    CHBTrace trace(&s_receiveTrace);
    if (!stream)
        hbAssertFailed(103, s_channelFile);
    CDSIStream *packet = 0;
    if (stream->m_format == 258) {
        char index = stream->index();
        int count = stream->count();
        if (trace.isEnabled(64)) {
            do {
                trace.debug(s_receivingPart, stream->type(), stream->instance(), stream->packetType(), stream->serial(), stream->index(), stream->count(), stream->time(), m_number);
            } while (0);
        }
        if (index <= 0) {
            trace.info(s_indexInvalid, index);
            return 1;
        }
        if (count <= 0) {
            trace.info(s_countInvalid, count);
            return 1;
        }
        if (index != count) {
            addPart(stream);
            return 0;
        }
        if (count != 1) {
            char next = 1;
            int size = 0;
            addPart(stream);
            for (int i = 0; i < m_parts.count(); i++) {
                CDSIStream *part = m_parts[i];
                int partIndex = part->m_index;
                int partCount = part->m_count;
                if (part->type() == stream->type() && part->instance() == stream->instance() && part->packetType() == stream->packetType() && part->serial() == stream->serial() && ((partCount == count) & (partIndex == next))) {
                    int partSize;
                    if (partIndex == 1) {
                        packet = part;
                        partSize = part->size();
                    } else {
                        if (!packet) {
                            trace.error(s_noPacket);
                            return 1;
                        }
                        partSize = part->size();
                        const char *data = part->data();
                        packet->append(data, part->size());
                    }
                    next++;
                    size += partSize;
                    m_parts.remove(i, i);
                    int isNotFirst = partIndex != 1;
                    int isNotLast = partIndex != count;
                    if (isNotFirst & isNotLast) {
                        if (part)
                            part->release();
                    }
                    i--;
                }
            }
            if (!packet) {
                trace.error(s_noPacket);
                return 1;
            }
            packet->m_size = size;
            stream = packet;
        }
    } else if (trace.isEnabled(64)) {
        do {
            trace.debug(s_receiving, stream->type(), stream->instance(), stream->packetType(), stream->serial(), m_number);
        } while (0);
    }
    for (int i = 0; i < m_adapters.count(); i++) {
        CDSIServiceAdapter *adapter = m_adapters[i];
        if (adapter->accepts(stream)) {
            adapter->process(stream);
            if (packet)
                packet->release();
            return 1;
        }
    }
    if (trace.isEnabled(64))
        trace.debug(s_noAdapter, stream->text(0).c_str());
    CHBString text;
    text.format(s_adapterMissing, stream->type(), stream->instance());
    sendAsyncException(-1, 0, -1, CHBString(text), stream->serial());
    if (packet)
        packet->release();
    if (waitForState(&s_channelState) != -1)
        return 1;
    return 1;
}
