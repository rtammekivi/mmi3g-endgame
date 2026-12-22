/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN15CHBFormatStringC1EPKcz=0x0806dd60 _ZN15CHBFormatStringD1Ev=0x0806da00 _ZN15CHBTraceMessageC1Eiij=0x08079f84 _ZN15CHBTraceMessageD1Ev=0x08079f68 _ZN15CHBTraceVersionC1ERKS_=0x08084d7e _ZN13CHBStringListC1Ev=0x080642b0 _ZN9CHBTracerC1EP20CHBTraceInfoRegistryP23CHBTraceCommandRegistry=0x0807a324 _Znaj=0x0807e760 _ZdaPv=0x0807e79c __sdivsi3_i4=0x08048e3c strlen=0x0804cc08 strcpy=0x08048cd0 memset=0x0804b7cc sscanf=0x0804b4d8 fprintf=0x0804a7f0 */
#include "CHBString.h"
#include "CHBTraceStream.h"

extern "C" unsigned strlen(const char *text);
extern "C" char *strcpy(char *to, const char *from);
extern "C" void *memset(void *to, int value, unsigned size);
int hbCompareText(const char *a, const char *b, unsigned size) __asm__("FUN_0804b0cc");
extern "C" int sscanf(const char *text, const char *format, ...);
extern "C" int fprintf(void *file, const char *format, ...);
void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
int hbProcessId() __asm__("FUN_0808085c");
int hbKernelTrace(unsigned short code, const char *text) __asm__("FUN_0807f7f0");

extern const char traceHelperFile[] __asm__("s_093d555c");
extern const char clientSinkName[] __asm__("s_093d5570");
extern const char kernelSinkName[] __asm__("s_093d5580");
extern const char systemLogSinkName[] __asm__("s_093d5590");
extern const char consoleSinkName[] __asm__("s_093d5598");
extern const char emptyName[] __asm__("d_093d55a0");
extern const char levelIn[] __asm__("s_093d5610");
extern const char levelError[] __asm__("s_093d5614");
extern const char levelOut[] __asm__("s_093d5618");
extern const char levelWarning[] __asm__("s_093d561c");
extern const char levelMessage[] __asm__("s_093d5620");
extern const char levelUnknown[] __asm__("s_093d5624");
extern const char consoleFormat[] __asm__("s_093d5628");
extern const char kernelFormat[] __asm__("s_093d5654");
extern const char tracePathOption[] __asm__("s_093d565c");
extern const char pathFormat[] __asm__("s_093d5664");
extern const char bootPersistentOption[] __asm__("s_093d566c");
extern char standardOutput[] __asm__("d_09a61098");
extern char standardError[] __asm__("d_09a61720");

struct CHBTraceVersion {
    CHBTraceVersion(const CHBTraceVersion &version);
    int isSet() const __asm__("FUN_0807a160");
    bool isCompatible(const CHBTraceVersion &required) const __asm__("FUN_0807a182");
    unsigned short majorNumber() const { return m_major; }
    unsigned short minorNumber() const { return m_minor; }
    unsigned short patchNumber() const { return m_patch; }

    unsigned short m_major;
    unsigned short m_minor;
    unsigned short m_patch;
};

extern const CHBTraceVersion noVersion __asm__("d_09a6b5e8");

struct CHBTraceInfo {
    const char *m_name;
    unsigned char m_levels;
    unsigned char m_sinks;
    unsigned char m_kernelCode;
    short m_id;
};

struct CHBTraceRecord {
    unsigned char m_level;
    const char *m_text;
    unsigned m_time;
    int m_process;
    int m_thread;
    const CHBTraceInfo *m_info;
};

typedef void (*CHBTraceWriter)(CHBTraceRecord *record);

struct CHBTraceSink {
    CHBTraceWriter m_write;
    const char *m_name;
};

struct CHBTraceLink {
    virtual void vf0();
    virtual void vf1();
    virtual void send(CHBTraceMessage *message);
    virtual int connect();
    virtual void vf16();
    virtual void readVersion(CHBTraceVersion &version);

    int m_connected;
};

class CHBTracePersistence {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual int isEmpty();
};

extern CHBTracePersistence noPersistence __asm__("d_09a6b554");

struct CHBTracerBase {
    ~CHBTracerBase() {}
};

class CHBTraceInfoRegistry {
public:
    CHBTraceInfo *at(int i) __asm__("FUN_08095694");
    int load(const char *path) __asm__("FUN_08095484");
    int load(CHBTracePersistence *persistence, const char *name) __asm__("FUN_08095794");

    unsigned m_count;
    int m_4[3];
    int m_16;
    int m_20;
};

class CHBTraceCommand {
public:
    unsigned char hasParameters() const __asm__("FUN_0807c100");
    unsigned char resultCount() const __asm__("FUN_0807c11a");
    void sendParameters(unsigned short index) __asm__("FUN_0807c41c");
    void sendResults(unsigned short index) __asm__("FUN_0807c350");

    int m_handler;
    const char *m_name;
    const char *m_help;
};

class CHBTraceCommandRegistry {
public:
    int count() const __asm__("FUN_0807bdb0");
    CHBTraceCommand *at(short i) __asm__("FUN_0807be7c");
};

class CHBStringList {
public:
    CHBStringList();
    const CHBString &at(int i) const __asm__("FUN_080643b4");
    void append(const CHBString &text) __asm__("FUN_08064d54");
    void clear() __asm__("FUN_0806e1c4");
    void squeeze() __asm__("FUN_0807b074");

    int count() const { return m_count; }

private:
    int m_count;
    int m_4[3];
};

class CHBTracer : CHBTracerBase {
public:
    CHBTracer(CHBTraceInfoRegistry *infos, CHBTraceCommandRegistry *commands);
    void addSink(unsigned char bit, CHBTraceWriter write, const char *name) __asm__("FUN_0807a2b0");
    void addDefaultSinks();
    void setName(const char *name) __asm__("FUN_0807a45c");
    int isCompatible(const CHBTraceVersion &required) __asm__("FUN_0807a4e8");
    void connect(const char *name) __asm__("FUN_0807a540");
    void loadPersistent() __asm__("FUN_0807a7bc");
    void savePersistent() __asm__("FUN_0807a71c");
    void sendProgress(int kind, int count) __asm__("FUN_0807a928");
    void sendCommands() __asm__("FUN_0807a9b0");
    void sendInfos() __asm__("FUN_0807adcc");
    void sendClient() __asm__("FUN_0807af50");
    void applyArguments() __asm__("FUN_0807b128");
    void setArguments(int count, const char *const *arguments, int keep) __asm__("FUN_0807b40c");
    void print(int level, unsigned short flags, const char *text) __asm__("FUN_0807a65c");
    void send(CHBTraceMessage *message) __asm__("FUN_0807a1b0");
    int isConnected() const { return m_link && m_link->m_connected; }

    char *m_name;
    int m_process;
    CHBTraceLink *m_link;
    CHBTraceVersion m_version;
    CHBTraceSink m_sinks[4];
    CHBTraceInfoRegistry *m_infos;
    CHBTraceCommandRegistry *m_commands;
    CHBTracePersistence *m_persistence;
    CHBStringList m_arguments;
};

CHBTracer *hbTracer() __asm__("FUN_0807a430");
void hbTraceToClient(CHBTraceRecord *record) __asm__("FUN_0807ab4c");
void hbTraceToKernel(CHBTraceRecord *record) __asm__("FUN_0807b000");
void hbTraceToSystemLog(CHBTraceRecord *record) __asm__("FUN_0807acbc");
void hbTraceToConsole(CHBTraceRecord *record) __asm__("FUN_0807ac58");
const char *hbTraceLevelName(int level) __asm__("FUN_0807ac04");

static inline void setLength(CHBTraceMessage &message)
{
    unsigned short length = message.m_stream.m_size;
    message.m_header[2] = length;
    message.m_header[3] = length >> 8;
}

bool CHBTraceVersion::isCompatible(const CHBTraceVersion &required) const
{
    return m_major == required.m_major && minorNumber() >= required.minorNumber();
}

void CHBTracer::addSink(unsigned char bit, CHBTraceWriter write, const char *name)
{
    if (write) {
        if ((unsigned char)(bit - 1) > 7)
            hbAssertFailed(802, traceHelperFile);
        bool added = false;
        for (unsigned i = 0; i <= 3 && !added; i++) {
            if (bit == 1 << i) {
                m_sinks[i].m_write = write;
                m_sinks[i].m_name = name;
                added = true;
            }
        }
    }
}

inline void CHBTracer::addDefaultSinks()
{
    addSink(1, hbTraceToClient, clientSinkName);
    addSink(2, hbTraceToKernel, kernelSinkName);
    addSink(4, hbTraceToSystemLog, systemLogSinkName);
    addSink(8, hbTraceToConsole, consoleSinkName);
}

CHBTracer::CHBTracer(CHBTraceInfoRegistry *infos, CHBTraceCommandRegistry *commands)
    : m_name(0), m_process(hbProcessId()), m_link(0), m_version(noVersion), m_infos(infos), m_commands(commands),
      m_persistence(0)
{
    addDefaultSinks();
}

void CHBTracer::setName(const char *name)
{
    delete[] m_name;
    if (name) {
        m_name = new char[strlen(name) + 1];
        strcpy(m_name, name);
    } else {
        m_name = new char[1];
        strcpy(m_name, emptyName);
    }
}

int CHBTracer::isCompatible(const CHBTraceVersion &required)
{
    if (!m_version.isSet() && m_link)
        m_link->readVersion(m_version);
    if (!m_version.isSet())
        return 1;
    return m_version.isCompatible(required);
}

void CHBTracer::loadPersistent()
{
    if (m_name && m_persistence && m_persistence != &noPersistence) {
        if (m_persistence->isEmpty()) {
            savePersistent();
        } else if (m_infos->load(m_persistence, m_name)) {
            print(64, 0x101, 0);
        } else {
            print(64, 0x103, 0);
            savePersistent();
        }
    }
}

void CHBTracer::sendCommands()
{
    if (m_link && m_link->m_connected) {
        short count = m_commands->count();
        sendProgress(0, count);
        int interval = count > 100 ? 10 : 1;
        int last = 0;
        for (short i = 0; i < count; i++) {
            CHBTraceCommand *command = m_commands->at(i);
            if (i + 1 == count)
                last = 0xff;
            CHBTraceMessage message(26, last, 0);
            unsigned char parameters = command->hasParameters();
            message.m_stream.writeLong(m_process);
            message.m_stream.writeShort(i);
            message.m_stream.writeByte(parameters ? parameters : 1);
            message.m_stream.writeByte(command->resultCount());
            message.m_stream.writeShort(0);
            message.m_stream.writeString(command->m_name, 440, 40);
            int excess = strlen(command->m_name) - 40;
            if (excess < 0)
                excess = 0;
            message.m_stream.writeString(command->m_help, 400 - excess, 0);
            setLength(message);
            send(&message);
            command->sendParameters(i);
            command->sendResults(i);
            if (i % interval == 0)
                sendProgress(1, i);
        }
    }
}

void hbTraceToClient(CHBTraceRecord *record)
{
    if (hbTracer()->isConnected()) {
        CHBTraceMessage message(17, record->m_level, 0);
        message.m_stream.writeLong(record->m_time);
        message.m_stream.writeLong(record->m_process);
        message.m_stream.writeLong(record->m_thread);
        message.m_stream.writeShort(0);
        message.m_stream.writeShort(record->m_info->m_id);
        message.m_stream.writeString(record->m_text, 400, 0);
        setLength(message);
        hbTracer()->send(&message);
    }
}

const char *hbTraceLevelName(int level)
{
    switch (level) {
    case 8:
        return levelIn;
    case 2:
        return levelError;
    case 4:
        return levelOut;
    case 32:
        return levelWarning;
    case 64:
        return levelMessage;
    default:
        return levelUnknown;
    }
}

void hbTraceToConsole(CHBTraceRecord *record)
{
    void *file = standardOutput;
    int level = record->m_level;
    int warning = level == 32;
    int error = level == 2;
    if (warning | error)
        file = standardError;
    fprintf(file, consoleFormat, hbTraceLevelName(level), record->m_time, record->m_process, record->m_thread,
            record->m_text);
}

void CHBTracer::sendInfos()
{
    unsigned short count = m_infos->m_count;
    if (m_link && m_link->m_connected) {
        CHBTraceMessage header(20, 6, 0);
        header.m_stream.writeLong(count);
        header.m_stream.writeLong(m_process);
        setLength(header);
        send(&header);
        sendProgress(0, count);
        int interval = 1;
        if (count > 9) {
            interval = 10;
            if (count > 99)
                interval = 50;
        }
        CHBTraceMessage message(24, 0, 0);
        CHBTraceStream &stream = message.m_stream;
        for (unsigned short i = 0; i < count; i++) {
            CHBTraceInfo *info = m_infos->at(i);
            stream.clear();
            stream.writeLong(m_process);
            stream.writeShort(i);
            stream.writeByte(info->m_kernelCode);
            stream.writeByte(info->m_sinks);
            stream.writeByte(info->m_levels);
            stream.writeString(info->m_name, 0, 0);
            unsigned short length = stream.m_size;
            message.m_header[2] = length;
            message.m_header[3] = length >> 8;
            send(&message);
            if (i % interval == 0)
                sendProgress(1, i);
        }
    }
}

static inline unsigned char hasFlag(int flag)
{
    if (flag == 0)
        return 0;
    return 1;
}

void CHBTracer::sendClient()
{
    if (m_link && m_link->m_connected) {
        CHBTraceMessage message(23, hasFlag(m_infos->m_16), 0);
        message.m_stream.writeLong(m_process);
        message.m_stream.writeShort(m_infos->m_count);
        message.m_stream.writeByte(hasFlag(m_infos->m_20));
        message.m_stream.writeString(m_name, 40, 0);
        setLength(message);
        send(&message);
    }
}

void hbTraceToKernel(CHBTraceRecord *record)
{
    unsigned short code = record->m_info->m_kernelCode + 0x300;
    CHBFormatString text(kernelFormat, hbTraceLevelName(record->m_level), record->m_text);
    hbKernelTrace(code, text.c_str());
}

void CHBTracer::applyArguments()
{
    for (int i = 0; i < m_arguments.count(); i++) {
        const char *text = m_arguments.at(i).c_str();
        if (hbCompareText(tracePathOption, text, 5) == 0) {
            char path[256];
            memset(path, 0, sizeof(path));
            if (sscanf(text + 5, pathFormat, path) == 1)
                m_infos->load(path);
        } else if (hbCompareText(bootPersistentOption, text, 5) == 0) {
            loadPersistent();
        }
    }
    if (m_arguments.count() == 0)
        loadPersistent();
}

static inline int hasArgument(const char *const *arguments, int i, int count)
{
    int given = arguments != 0;
    int left = i < count;
    return given & left;
}

void CHBTracer::setArguments(int count, const char *const *arguments, int keep)
{
    m_arguments.clear();
    for (int i = 0; hasArgument(arguments, i, count); i++) {
        if (arguments[i]) {
            if (hbCompareText(tracePathOption, arguments[i], 5) == 0)
                m_arguments.append(CHBString(arguments[i]));
            else if (hbCompareText(bootPersistentOption, arguments[i], 5) == 0)
                m_arguments.append(CHBString(arguments[i]));
        }
    }
    applyArguments();
    if (!keep) {
        m_arguments.clear();
        m_arguments.squeeze();
    }
}
