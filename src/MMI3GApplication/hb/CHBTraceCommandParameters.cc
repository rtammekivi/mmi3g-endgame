/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN15CHBMemoryStreamC1Ej=0x0807dc60 _ZN15CHBMemoryStreamC1Ev=0x0807dd08 _ZN16CHBParameterListC1Ev=0x0807b748 _ZN15CHBTraceMessageC1Eiij=0x08079f84 _ZN15CHBTraceMessageD1Ev=0x08079f68 _Znwj=0x0807e738 memset=0x0804b7cc */
#pragma interface
#include "CHBTraceStream.h"

extern "C" void *memset(void *to, int value, unsigned size);
void *operator new(__SIZE_TYPE__ size) throw();
int hbProcessId() __asm__("FUN_0808085c");

class CHBInputStream {
public:
    virtual ~CHBInputStream();
    virtual int hasData(int timeout);
    virtual void vf12();
    virtual void vf16();
    virtual int read(void *data, unsigned size);
};

CHBInputStream &operator>>(CHBInputStream &stream, unsigned short &value) __asm__("FUN_0805e99c");
CHBInputStream &operator>>(CHBInputStream &stream, int &value) __asm__("FUN_08062310");

class CHBMemoryStream {
public:
    CHBMemoryStream();
    CHBMemoryStream(unsigned capacity);
    const char *data() const __asm__("FUN_0807d964");
    void append(CHBInputStream &stream, unsigned size) __asm__("FUN_0807db64");
    unsigned size() const { return m_written; }
    void clear()
    {
        m_read = 0;
        m_written = 0;
    }

    int m_0[4];
    unsigned m_written;
    unsigned m_read;
};

struct CHBParameterValue {
    unsigned short m_id;
    unsigned m_offset;
    unsigned short m_size;
};

class CHBParameterList {
public:
    CHBParameterList();
    CHBParameterValue &at(int i) __asm__("FUN_0807b7dc");
    void append(const CHBParameterValue &value) __asm__("FUN_0807bcb0");
    void resize(int count, const CHBParameterValue &fill) __asm__("FUN_0807bacc");
    int count() const { return m_count; }

private:
    int m_count;
    int m_4[5];
};

class CHBTraceParameter {
public:
    int find(int id, const char **data, unsigned short *size) __asm__("FUN_0807b814");
    void clear() __asm__("FUN_0807bb48");
    void read(CHBInputStream &stream, unsigned short id) __asm__("FUN_0807bccc");

    CHBMemoryStream *m_data;
    CHBParameterList *m_values;
    const char *m_name;
    unsigned char m_type;
};

int CHBTraceParameter::find(int id, const char **data, unsigned short *size)
{
    int found = 0;
    *data = 0;
    *size = 0;
    if (m_values && m_data) {
        for (int i = 0; i < m_values->count(); i++) {
            if (m_values->at(i).m_id == id) {
                *data = m_data->data() + m_values->at(i).m_offset;
                *size = m_values->at(i).m_size;
                found = 1;
                break;
            }
        }
    }
    return found;
}

void CHBTraceParameter::clear()
{
    if (m_values)
        m_values->resize(0, CHBParameterValue());
    if (m_data) {
        m_data->m_read = 0;
        m_data->m_written = 0;
    }
}

void CHBTraceParameter::read(CHBInputStream &stream, unsigned short id)
{
    if (!m_values)
        m_values = new CHBParameterList;
    if (!m_data)
        m_data = new CHBMemoryStream;
    CHBParameterValue value;
    value.m_id = id;
    value.m_offset = m_data->size();
    switch (m_type) {
    case 1:
        value.m_size = 4;
        m_data->append(stream, 4);
        break;
    case 2:
    case 3: {
        unsigned short size = 0;
        stream >> size;
        value.m_size = size;
        m_data->append(stream, size);
        break;
    }
    }
    m_values->append(value);
}

class CHBTraceResult {
public:
    const char *m_name;
    unsigned char m_type;
};

class CHBTraceParameterList {
public:
    CHBTraceParameter *&at(int i) __asm__("FUN_0805f3e4");
    int count() const { return m_count; }

private:
    int m_count;
};

class CHBTraceResultList {
public:
    CHBTraceResult *&at(int i) __asm__("FUN_0805f3e4");
};

class CHBTracer {
public:
    void send(CHBTraceMessage *message) __asm__("FUN_0807a1b0");
};

CHBTracer *hbTracer() __asm__("FUN_0807a430");
extern const char defaultParameterName[] __asm__("s_093d57d4");

class CHBTraceCommand {
public:
    unsigned char hasParameters() const __asm__("FUN_0807c100");
    unsigned char resultCount() const __asm__("FUN_0807c11a");
    void sendResults(unsigned short index) __asm__("FUN_0807c350");
    void sendParameters(unsigned short index) __asm__("FUN_0807c41c");
    void readParameters(CHBInputStream &stream) __asm__("FUN_0807c54c");

    int (*m_handler)(int value);
    const char *m_name;
    const char *m_help;
    CHBTraceParameterList *m_parameters;
    CHBTraceResultList *m_results;
    int m_20;
    unsigned short m_valueCount;
};

static inline void setLength(CHBTraceMessage &message)
{
    unsigned short length = message.m_stream.m_size;
    message.m_header[2] = length;
    message.m_header[3] = length >> 8;
}

void CHBTraceCommand::sendResults(unsigned short index)
{
    for (unsigned char i = 0; i < resultCount(); i++) {
        CHBTraceResult *result = m_results->at(i);
        CHBTraceMessage message(28, result->m_type, 0);
        message.m_stream.writeLong(hbProcessId());
        message.m_stream.writeShort(index);
        message.m_stream.writeString(result->m_name, 40, 0);
        setLength(message);
        hbTracer()->send(&message);
    }
}

void CHBTraceCommand::sendParameters(unsigned short index)
{
    if (hasParameters()) {
        for (unsigned char i = 0; i < m_parameters->count(); i++) {
            CHBTraceParameter *parameter = m_parameters->at(i);
            CHBTraceMessage message(27, parameter->m_type, 0);
            message.m_stream.writeLong(hbProcessId());
            message.m_stream.writeShort(index);
            message.m_stream.writeString(parameter->m_name, 40, 0);
            setLength(message);
            hbTracer()->send(&message);
        }
    } else {
        CHBTraceMessage message(27, 1, 0);
        message.m_stream.writeLong(hbProcessId());
        message.m_stream.writeShort(index);
        message.m_stream.writeString(defaultParameterName, 40, 0);
        setLength(message);
        hbTracer()->send(&message);
    }
}

void CHBTraceCommand::readParameters(CHBInputStream &stream)
{
    if (m_parameters) {
        m_valueCount = 0;
        unsigned char index;
        for (index = 0; index < m_parameters->count(); index++)
            m_parameters->at(index)->clear();
        index = 0xff;
        while (stream.read(&index, 1)) {
            if (index < m_parameters->count()) {
                unsigned short id = 0xffff;
                stream >> id;
                m_parameters->at(index)->read(stream, id);
                m_valueCount = id + 1;
            }
        }
    }
}

class CHBTraceCommandRunner {
public:
    int run(CHBTraceCommand *command, CHBInputStream &stream) __asm__("FUN_0807c710");
    void lock() __asm__("FUN_0807c6b4");
    void unlock() __asm__("FUN_0807c6cc");
};

int CHBTraceCommandRunner::run(CHBTraceCommand *command, CHBInputStream &stream)
{
    int result = 0;
    lock();
    if (command->m_handler) {
        int value = 0;
        stream >> value;
        if (command->hasParameters()) {
            command->readParameters(stream);
        } else if (stream.hasData(0)) {
            stream.read(&value, 3);
            stream >> value;
        }
        result = command->m_handler(value);
    }
    unlock();
    return result;
}

