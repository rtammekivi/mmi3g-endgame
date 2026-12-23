/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-builtin -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/dev-irc/hb */
/* asmtree-syms: _ZN15CGIrcControlJobC1Ev=0x08065d3c _ZN15CGIrcControlJobD1Ev=0x08065db4 _ZN15CGIrcControlJobD0Ev=0x08065e00 _ZN15CGIrcControlJob6loggedEP12CGIrcLogBaseP13CGIrcLogEntry=0x080667c8 _ZTV15CGIrcControlJob=0x08072018 _ZN16CGIrcLogListenerC2Ev=0x08061afc _ZN16CGIrcLogListenerD2Ev=0x08061b14 _ZN17CGIrcMemoryStreamC1Ev=0x08046594 _ZN17CGIrcMemoryStreamD1Ev=0x080465b4 _ZN17CGIrcMemoryStream5writeEPKvi=0x08046610 _ZN8CHBMutexC1Eii=0x0806b4fc _ZN8CHBMutexD1Ev=0x0806b510 _ZN17CGIrcFileIOStreamC1Ev=0x080466b0 _ZN17CGIrcFileIOStreamD1Ev=0x080466d8 _ZN9CHBStringD1Ev=0x08067e04 _ZdlPv=0x0806a364 _ZN15E08046e78FieldsC1Ev=0x08046e78 _ZN15E08046e78FieldsD1Ev=0x08046e90 _ZN8CGIrcLogI9E08046e78E3addERKS0_=0x080474f8 */
#include <errno.h>
#include <fcntl.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>

extern const char ircSourceFile[] __asm__("s_08070534");

#include "CGIrcControlJob.h"
#include "GIrcLogEntries.h"
#include "GIrcLogEntryFields.h"
#include "irc.h"

enum Command {
    START_LISTENING,
    STOP_LISTENING,
    GET_BLOCK_INFO,
    GET_LOG_FILE,
    START_OPERATION,
    REPLY,
    ERROR,
    SUCCESS,
    WRITE_ENTRY,
    WRITE_LOGS,
    LOGS_WRITTEN,
    ENABLE_TRIGGERS
};

enum Function { BLOCK_INFO = 0x500, LOG_FILE, SESSION, INIT_LOGS, SAVE_LOGS };

struct BlockInfo {
    unsigned short function;
    unsigned char instance;
    unsigned int fileSize;
    unsigned short blockSize;
    unsigned short blockCount;
};

struct LogFileBlock {
    unsigned short function;
    unsigned char instance;
    unsigned short block;
    char data[2048];
};

struct Request {
    unsigned short length;
    unsigned short sequence;
    unsigned char command;
    unsigned short function;
    union {
        struct {
            unsigned char instance;
            unsigned short block;
        } file;
        unsigned short parameter;
        unsigned char entry[1];
    };
};

extern template int CGIrcLog<E08046e78>::add(const E08046e78 &e);

extern int backupDisabled __asm__("d_08074d40");
extern int triggerEnabled[64] __asm__("d_08074c24");
int ircInitLogs(int type) __asm__("FUN_08049d4c");
int ircCopyLogFiles(int type, int from, int to) __asm__("FUN_08048c70");
void ircHexDump(const void *data, int size, int width) __asm__("FUN_080677d4");

CGIrcControlJob::CGIrcControlJob()
    : m_client(0), m_mutex(1, 0), m_header(), m_active(0), m_44(0), m_listening(0)
{
    if (ircTraceLevel > 9)
        ircTrace("Created new CGIrcControlJob.\n");
}

CGIrcControlJob::~CGIrcControlJob()
{
    m_listening = 0;
    ircRemoveListener(this);
}

void CGIrcControlJob::reportError(int function, int error)
{
    if (m_client)
        m_client->m_error = error;
    m_header.command = ERROR;
    m_header.function = function;
    m_stream.reset();
    m_stream.writeShort(error);
}

void CGIrcControlJob::reportSuccess(int function)
{
    if (m_client)
        m_client->m_error = 0;
    m_header.command = SUCCESS;
    m_header.function = function;
}

void CGIrcControlJob::writeLogs()
{
    unsigned char result = ircWriteLogs(4095);
    m_header.command = LOGS_WRITTEN;
    m_header.function = result;
}

void CGIrcControlJob::startSession()
{
    int error = 3;
    do {
        if (!m_active) {
            m_active = 1;
            backupDisabled = 1;
            if (ircTraceLevel > 3)
                ircTrace("Session is set to ACTIVE.\n");
        } else {
            if (ircTraceLevel > 3)
                ircTrace("Session is already ACTIVE.\n");
            break;
        }
        error = ircWriteLogs(4095);
        if (error == 0) {
            reportSuccess(SESSION);
            return;
        }
    } while (0);
    reportError(SESSION, error);
}

void CGIrcControlJob::stopSession()
{
    if (m_active) {
        m_active = 0;
        backupDisabled = 0;
        if (ircTraceLevel > 3)
            ircTrace("Session is set to NOT ACTIVE.\n");
    } else if (ircTraceLevel > 3)
        ircTrace("Session is already NOT ACTIVE.\n");
    reportSuccess(SESSION);
}

void CGIrcControlJob::initLogs(int type)
{
    if (ircTraceLevel > 3)
        ircTrace("init_log_file...\n");
    int error = ircInitLogs(type);
    if (error == 0) {
        error = ircCopyLogFiles(type, 0, 1);
        if (error == 0) {
            reportSuccess(INIT_LOGS);
            return;
        }
    }
    reportError(INIT_LOGS, error);
}

void CGIrcControlJob::trigger()
{
    if (ircTraceLevel > 3)
        ircTrace("automatic_backup...\n");
    if (!m_active) {
        if (!ircWriteLogs(4095))
            ircCopyLogFiles(4095, 0, 1);
    }
}

void CGIrcControlJob::listen(int enable, int function)
{
    m_listening = 0;
    for (int i = 0; i < ircLogCount(); i++) {
        CGIrcLogBase *log = ircLogAt(i);
        if (log) {
            if (log->type() == function) {
                if (enable) {
                    if (ircTraceLevel > 3)
                        ircTrace("register notification for functionID %#X, filter %s.\n", function,
                                 log->name().c_str());
                    log->addListener(this);
                    m_listening = 1;
                } else {
                    if (ircTraceLevel > 3)
                        ircTrace("unregister notification for functionID %#X, filter %s.\n", function,
                                 log->name().c_str());
                    log->removeListener(this);
                }
            } else if (log->hasListener(this))
                m_listening = 1;
        }
    }
}

void CGIrcControlJob::sendBlockInfo()
{
    CHBString fileName;
    BlockInfo info;
    if (ircTraceLevel > 3)
        ircTrace("*** want_block_info\n");
    if (m_active) {
        m_header.command = REPLY;
        m_header.function = BLOCK_INFO;
        for (int i = 0; i < ircLogCount(); i++) {
            CGIrcLogBase *log = ircLogAt(i);
            if (!log)
                continue;
            for (int instance = 0; instance <= log->lastFile(); instance++) {
                fileName = log->fileName((unsigned char)instance);
                if (ircTraceLevel > 3)
                    ircTrace("#%02d-%02d file '%s'\n", i, instance, fileName.c_str());
                if (fileName.length() != 0) {
                    struct stat st;
                    if (stat(fileName.c_str(), &st) == -1) {
                        if (ircTraceLevel > 3)
                            ircTrace("Stat Error on %s!\n", fileName.c_str());
                    } else {
                        int fileSize = st.st_size;
                        if (fileSize > 0) {
                            info.function = log->type();
                            info.instance = instance;
                            info.fileSize = fileSize;
                            info.blockSize = 2048;
                            info.blockCount = info.fileSize / info.blockSize;
                            if (info.blockCount * info.blockSize < (unsigned short)info.fileSize)
                                info.blockCount++;
                            if (ircTraceLevel > 9)
                                ircTrace("Stat on %s\n\tFID %u\n\tInstance %u\n\tFilesize %u\n\tBlockSize %u\n\tBlockCount %u\n",
                                         fileName.c_str(), info.function, info.instance, info.fileSize,
                                         info.blockSize, info.blockCount);
                            m_stream.write(&info, sizeof(info));
                        } else if (ircTraceLevel > 3)
                            ircTrace("\tFilesize %d\n", fileSize);
                    }
                } else if (ircTraceLevel > 9)
                    ircTrace("File name of buffer is Empty.\n");
            }
        }
    } else {
        if (ircTraceLevel > 3)
            ircTrace("Session is NOT started!!!\n");
        reportError(BLOCK_INFO, 3);
    }
}

void CGIrcControlJob::sendLogFile(int function, int instance, int block)
{
    if (ircTraceLevel > 3)
        ircTrace("***get_log_file\n");
    CGIrcLogBase *found = 0;
    CHBString unused;
    CGIrcFileIOStream file;
    CHBString fileName;
    if (m_active) {
        if (ircTraceLevel > 3)
            ircTrace("Session is started!!!...\n");
        for (int i = 0; !found && i < ircLogCount(); i++) {
            CGIrcLogBase *log = ircLogAt(i);
            if (log && function == log->type()) {
                if (ircTraceLevel > 3)
                    ircTrace("found FunctionID.\n");
                found = log;
                fileName = found->fileName(instance);
            }
        }
        if (!fileName.isEmpty()) {
            if (ircTraceLevel > 3)
                ircTrace("found file %s...\n", fileName.c_str());
            int fd = open(fileName.c_str(), O_RDONLY);
            if (fd != -1) {
                if (ircTraceLevel > 3)
                    ircTrace("file opened ...\n");
                m_header.command = REPLY;
                m_header.function = LOG_FILE;
                int position = block << 11;
                if (ircTraceLevel > 3)
                    ircTrace("Seeking to Position: %d...\n", position);
                if (lseek(fd, position, SEEK_CUR) != -1) {
                    if (ircTraceLevel > 3)
                        ircTrace("Reading......\n");
                    if (!eof(fd)) {
                        LogFileBlock reply;
                        reply.function = function;
                        reply.instance = instance;
                        reply.block = block;
                        unsigned int length = 0;
                        int count;
                        int error;
                        do {
                            error = 0;
                            count = read(fd, &reply.data + length, sizeof(reply.data) - length);
                            if (count >= 0)
                                length += count;
                            else
                                error = errno;
                        } while ((length < sizeof(reply.data) && count != 0) != 0 && (error == EINTR || error == 0) != 0);
                        close(fd);
                        m_stream.write(&reply, length + 6);
                    } else {
                        close(fd);
                        if (ircTraceLevel > 3)
                            ircTrace("Error or End of file reached.\n");
                        reportError(LOG_FILE, 4);
                    }
                } else {
                    if (ircTraceLevel > 3)
                        ircTrace("File pos out of Range...\n");
                    reportError(LOG_FILE, 4);
                }
            } else {
                if (ircTraceLevel > 3)
                    ircTrace("Read Error...\n");
                reportError(LOG_FILE, 1);
            }
        } else {
            if (ircTraceLevel > 3)
                ircTrace("Buffer not found or has no persistence!\n");
            reportError(LOG_FILE, 2);
        }
    } else {
        if (ircTraceLevel > 3)
            ircTrace("Session is NOT started!!!...\n");
        reportError(LOG_FILE, 3);
    }
}

void CGIrcControlJob::sendReply()
{
    if (m_client && m_header.command != 255) {
        char *buffer = m_client->m_readBuffer + m_client->m_readOffset + m_client->m_available;
        int space = m_client->m_readSize - m_client->m_readOffset - m_client->m_available;
        int length = m_stream.size() + sizeof(m_header);
        m_header.length = m_stream.size() + 6;
        if (ircTraceLevel > 3)
            ircTrace("%d bytes to read buffer, header length %d\n", length, m_header.length);
        if (space >= length) {
            m_client->m_available += length;
            memcpy(buffer, &m_header, sizeof(m_header));
            memcpy(buffer + sizeof(m_header), m_stream.data(), m_stream.size());
        } else if (ircTraceLevel > 0)
            ircError("read buffer overflow!\n");
        notifyBlockedClients(m_client);
    }
    m_stream.reset();
}

void CGIrcControlJob::logged(CGIrcLogBase *log, CGIrcLogEntry *e)
{
    m_mutex.lock();
    if (m_listening) {
        m_header.command = REPLY;
        m_header.function = log->type();
        m_header.sequence++;
        e->write(*(CGIrcStream *)&m_stream);
        sendReply();
    }
    m_mutex.unlock();
}

void CGIrcControlJob::saveLogs(int type)
{
    if (ircTraceLevel > 3)
        ircTrace("save_log_file...\n");
    E08046e78Fields e;
    e.m_time = ircSlogTime();
    e.m_source = ircSource;
    e.m_10 = 59;
    CGIrcLog<E08046e78> *log = (CGIrcLog<E08046e78> *)ircLogByType(1057);
    if (log)
        log->add((const E08046e78 &)e);
    else if (ircTraceLevel > 8)
        ircTrace("CGIrcControlJob: no log file for trigger\n");
    int error = ircWriteLogs(type);
    if (error == 0)
        error = ircCopyLogFiles(type, 0, 1);
    if (error == 0)
        reportSuccess(SAVE_LOGS);
    else
        reportError(SAVE_LOGS, error);
}

void CGIrcControlJob::startOperation(int function, int parameter)
{
    if (ircTraceLevel > 3)
        ircTrace("internal_operation functionID %#X, parameter %d\n", function, parameter);
    switch (function) {
    case SESSION:
        if (parameter == 1)
            startSession();
        else
            stopSession();
        break;
    case INIT_LOGS:
        if (ircTraceLevel > 3)
            ircTrace("Initializing Log File...\n");
        initLogs(parameter);
        break;
    case SAVE_LOGS:
        if (ircTraceLevel > 3)
            ircTrace("Saving Log...\n");
        saveLogs(parameter);
        break;
    default:
        if (ircTraceLevel > 0)
            ircError("internal_operation: unknown function %#X\n", function);
        if (m_client)
            m_client->m_error = 3;
    }
}

int CGIrcControlJob::execute(CGIrcClient *client)
{
    int result = 0;
    m_mutex.lock();
    m_client = client;
    if (client) {
        client->m_error = 0;
        memset(&m_header, 0, sizeof(m_header));
        m_stream.reset();
        m_header.command = 255;
        Request *request = (Request *)m_client->m_commandBuffer;
        if (ircTraceLevel > 9)
            ircTrace("Command Buffer :\n");
        if (ircTraceLevel > 9)
            ircHexDump(m_client->m_commandBuffer, m_client->m_commandOffset, 16);
        if (request->length + 2 > m_client->m_commandOffset) {
            if (ircTraceLevel > 9)
                ircTrace("Decoding command from client: Waiting for more data \n");
            result = 1;
        } else {
            unsigned int command = request->command;
            unsigned int function = request->function;
            m_header.sequence = request->sequence;
            m_header.function = function;
            if (ircTraceLevel > 3)
                ircTrace(" command %d functionID %#X, seqNr %d\n", command, function,
                         m_header.sequence);
            int enable = 0;
            switch (command) {
            case START_LISTENING:
                enable = 1;
            case STOP_LISTENING:
                listen(enable, function);
                result = 1;
                break;
            case GET_BLOCK_INFO:
                if (ircTraceLevel > 3)
                    ircTrace("***GetBlockInfo!\n");
                sendBlockInfo();
                result = 1;
                break;
            case GET_LOG_FILE:
                if (ircTraceLevel > 3)
                    ircTrace("***GetLogFile: FunctionID: %#X, Instance: %d, BlockNum: %d\n", function,
                             request->file.instance, request->file.block);
                sendLogFile(function, request->file.instance, request->file.block);
                result = 1;
                break;
            case START_OPERATION:
                if (ircTraceLevel > 3)
                    ircTrace("Calling Startoperation!\n");
                startOperation(function, request->parameter);
                result = 1;
                break;
            case WRITE_ENTRY: {
                if (ircTraceLevel > 9)
                    ircTrace("***WriteEntry\n");
                CGIrcLogBase *log = ircLogByFileId(function);
                if (!log) {
                    if (ircTraceLevel > 0)
                        ircError("Invalid WriteEntry function code: functionid = %#X\n", request->function);
                } else {
                    int size = request->length - 10;
                    if (!log->decode(request->entry, size)) {
                        if (ircTraceLevel > 0)
                            ircError("Invalid WriteEntry data: functionid = %#X, size %d, Data ->\n", request->function,
                                     size);
                        if (ircTraceLevel > 0)
                            ircHexDump(request->entry + 4, size, 16);
                    }
                    if (ircTraceLevel > 9)
                        log->summary();
                }
                break;
            }
            case WRITE_LOGS:
                if (ircTraceLevel > 3)
                    ircTrace("Calling Startoperation!\n");
                writeLogs();
                result = 1;
                break;
            case ENABLE_TRIGGERS: {
                int size = request->length - 10;
                if (ircTraceLevel > 8)
                    ircTrace("***EnableTriggers Datasize: %d\n", size);
                if (size == sizeof(triggerEnabled)) {
                    memcpy(triggerEnabled, request->entry + 4, size);
                    for (int i = 0; i < 64; i++) {
                        if (ircTraceLevel > 8)
                            ircTrace("Index: %d, enabled: %d\n", i, triggerEnabled[i]);
                    }
                }
                result = 1;
                break;
            }
            default:
                if (ircTraceLevel > 0)
                    ircError("Decoding command from client: unknown command %d\n", command);
                reportError(command, 3);
            }
            sendReply();
            m_client->m_commandOffset = 0;
        }
    }
    m_mutex.unlock();
    return result;
}
