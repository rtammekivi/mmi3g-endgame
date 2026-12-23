/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN15CHBMemoryStreamC1Ev=0x080546d4 _ZN16CHBParameterListC1Ev=0x0805257c _ZN15CHBTraceMessageC1Eiij=0x08050d38 _ZN15CHBTraceMessageD1Ev=0x08050d1c _Znwj=0x080550a0 */
void hbAssertFailed(int line, const char *file) __asm__("FUN_0805b30c");

#pragma interface
#include "CHBString.h"
#include "CHBTraceStream.h"
extern const CHBString noText __asm__("d_08080614");
int hbProcessId() __asm__("FUN_080571a0");

class CHBInputStream {
public:
    virtual ~CHBInputStream();
    virtual int hasData(int timeout);
    virtual void vf12();
    virtual void vf16();
    virtual int read(void *data, unsigned size);
};

CHBInputStream &operator>>(CHBInputStream &stream, unsigned short &value) __asm__("FUN_08047860");
CHBInputStream &operator>>(CHBInputStream &stream, int &value) __asm__("FUN_08047d00");

class CHBMemoryStream {
public:
    CHBMemoryStream();
    CHBMemoryStream(unsigned capacity);
    const char *data() const __asm__("FUN_080543f4");
    void append(CHBInputStream &stream, unsigned size) __asm__("FUN_08054584");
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
    CHBParameterValue &at(int i) __asm__("FUN_08052610");
    void append(const CHBParameterValue &value) __asm__("FUN_08052a7c");
    void resize(int count, const CHBParameterValue &fill) __asm__("FUN_08052898");
    int count() const { return m_count; }

private:
    int m_count;
    int m_4[5];
};

class CHBTraceParameter {
public:
    void text(int id, CHBString &text) __asm__("FUN_080526dc");
    void value(int id, int *value) __asm__("FUN_0805275c");
    int find(int id, const char **data, unsigned short *size) __asm__("FUN_08052648");
    void clear() __asm__("FUN_08052914");
    void read(CHBInputStream &stream, unsigned short id) __asm__("FUN_08052a98");

    CHBMemoryStream *m_data;
    CHBParameterList *m_values;
    const char *m_name;
    unsigned char m_type;
};

void CHBTraceParameter::text(int id, CHBString &text)
{
    text = noText;
    if (m_type != 2) {
        hbAssertFailed(132, "CHBTraceCallbackParam.cpp");
    } else {
        const char *data = 0;
        unsigned short size = 0;
        if (find(id, &data, &size))
            text = data;
    }
}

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
    CHBTraceParameter *&at(int i) __asm__("FUN_0804b394");
    int count() const { return m_count; }

private:
    int m_count;
};

class CHBTraceResultList {
public:
    CHBTraceResult *&at(int i) __asm__("FUN_0804b394");
};

class CHBTracer {
public:
    void send(CHBTraceMessage *message) __asm__("FUN_08050f64");
};

CHBTracer *hbTracer() __asm__("FUN_08051204");
extern const char defaultParameterName[] __asm__("s_08076ee4");

class CHBTraceCommand {
public:
    unsigned char hasParameters() const __asm__("FUN_08052ed8");
    unsigned char resultCount() const __asm__("FUN_08052ef2");
    void sendResults(unsigned short index) __asm__("FUN_08053128");
    void sendParameters(unsigned short index) __asm__("FUN_080531f4");
    void readParameters(CHBInputStream &stream) __asm__("FUN_08053324");
    void setGroup(unsigned short group) __asm__("FUN_08052e64");
    void value(CHBTraceParameter *parameter, int *value) const __asm__("FUN_08052e78");
    void text(CHBTraceParameter *parameter, CHBString &text) const __asm__("FUN_08052e98");

    int (*m_handler)(int value);
    const char *m_name;
    const char *m_help;
    CHBTraceParameterList *m_parameters;
    CHBTraceResultList *m_results;
    unsigned short m_callId;
    unsigned short m_group;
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
    int run(CHBTraceCommand *command, CHBInputStream &stream) __asm__("FUN_080534e8");
    void lock() __asm__("FUN_0805348c");
    void unlock() __asm__("FUN_080534a4");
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

void CHBTraceCommand::setGroup(unsigned short group)
{
    m_group = group;
}

void CHBTraceCommand::value(CHBTraceParameter *parameter, int *value) const
{
    *value = 0;
    parameter->value(m_callId, value);
}

void CHBTraceCommand::text(CHBTraceParameter *parameter, CHBString &text) const
{
    text = noText;
    parameter->text(m_callId, text);
}
