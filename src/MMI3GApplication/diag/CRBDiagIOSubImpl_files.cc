/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: printf=0x08048fc4 fopen=0x0804b778 fclose=0x0804b98c fwrite=0x0804c5e8 remove=0x08049c04 ftell=0x0804b8ac fseek=0x0804ab8c _ZdlPv=0x0807e414 _ZN14CDiagByteOrderC1E14EDiagByteOrder=0x086f169c _ZNK15CDiagParameters4sizeEv=0x08fd6558 */
#include "CRBDiagIOSub.h"
#include "diagConfigFile.h"
#include "diagConvert.h"

extern "C" {
int printf(const char *format, ...);
FILE *fopen(const char *name, const char *mode);
int fclose(FILE *file);
size_t fwrite(const void *from, size_t size, size_t count, FILE *file);
int remove(const char *name);
long ftell(FILE *file);
int fseek(FILE *file, long offset, int origin);
}

void diagRemoveBuffer() __asm__("FUN_08fd56a0");
void diagOpenBuffer() __asm__("FUN_08fd5604");
void diagCloseBuffer() __asm__("FUN_08fd5624");
int diagReadBuffer(int size, char *to) __asm__("FUN_08fd563c");
int diagBufferSize() __asm__("FUN_093b1b90");

extern const char *configFileName __asm__("d_09a5cb9c");
extern const char *logFileName __asm__("d_09a5cb98");
extern FILE *localFile __asm__("d_09da52e8");

extern const char textCannotClear[] __asm__("s_09a2612c");
extern const char textWriteMode[] __asm__("d_09a26190");
extern const char textReadMode[] __asm__("d_09a26194");
extern const char textOpenNoData[] __asm__("s_09a26198");
extern const char textOpenNotSent[] __asm__("s_09a261c8");
extern const char textCannotOpen[] __asm__("s_09a26208");
extern const char textWriteNoData[] __asm__("s_09a262cc");
extern const char textWriteNotSent[] __asm__("s_09a262e8");
extern const char textCannotWrite[] __asm__("s_09a26328");
extern const char textCannotClose[] __asm__("s_09a26344");
extern const char textSizeNotSent[] __asm__("s_09a26358");
extern const char textSizeNoAsyncSection[] __asm__("s_09a26398");
extern const char textCannotGetSize[] __asm__("s_09a263c8");
extern const char textDeleteNotSent[] __asm__("s_09a26424");
extern const char textCannotDelete[] __asm__("s_09a26460");
extern const char textSeekNotSent[] __asm__("s_09a26474");
extern const char textReadNoData[] __asm__("s_09a2621c");
extern const char textReadNotSent[] __asm__("s_09a26244");
extern const char textReadNoAsyncSection[] __asm__("s_09a26284");
extern const char textCannotRead[] __asm__("s_09a262b8");

enum { LocalConfiguration, LocalLog, LocalBuffer };
enum { SeekStart, SeekEnd = 2 };
enum { BufferSize = 500 };
enum {
    OperationFileSize = 5,
    OperationFileRead = 6,
    OperationFileWrite = 7,
    OperationFileOpen = 8,
    OperationFileClose = 9,
    OperationDelete = 24,
    OperationSeek = 26
};

int CRBDiagIOSub::Impl::clear(CRBDiagExecInfo *execInfo, CDiagParameters *values)
{
    int target = scope(values);
    int identifier = id(values);
    int index = subIndex(values);
    CDiagParameters *parameters = 0;
    copyParameters(values, &parameters);
    if (m_isLocal) {
        if (identifier == LocalConfiguration)
            ::remove(configFileName);
        else if (identifier == LocalLog)
            ::remove(logFileName);
        else if (identifier == LocalBuffer)
            diagRemoveBuffer();
        return ResultOutput;
    }
    if (!CDiagWrapper::instance()->clear(target, identifier, index, parameters, m_hasStatus ? this : 0))
        printf(textCannotClear);
    delete parameters;
    return waitForStatus(execInfo);
}

int CRBDiagIOSub::Impl::openFile(CRBDiagExecInfo *execInfo, CDiagParameters *values)
{
    int target = scope(values);
    int identifier = id(values);
    int index = subIndex(values);
    int state = ResultOutput;
    if (m_isLocal) {
        if (identifier == LocalConfiguration)
            localFile = fopen(configFileName, textWriteMode);
        else if (identifier == LocalLog)
            localFile = fopen(logFileName, textReadMode);
        else if (identifier == LocalBuffer)
            diagOpenBuffer();
        return ResultOutput;
    }
    CDiagParameters *parameters;
    if (!copyParameters(values, &parameters)) {
        diagError(1802, textOpenNoData);
        return ResultError;
    }
    if (isExternal(target, identifier)) {
        CDiagParameters *answer = 0;
        if (!CDiagWrapper::instance()->sendReply(OperationFileOpen, target, identifier, -1, parameters, answer)) {
            diagError(1814, textOpenNotSent);
            if (m_hasDenial == 1) {
                continueEvent(FunctionDenial, execInfo, answer, m_block);
                state = ResultNone;
            } else
                state = ResultError;
        }
    } else {
        if (!CDiagWrapper::instance()->openFile(target, identifier, index, parameters, m_hasStatus ? this : 0))
            printf(textCannotOpen);
        delete parameters;
        return waitForStatus(execInfo);
    }
    delete parameters;
    return state;
}

int CRBDiagIOSub::Impl::readFile(CRBDiagExecInfo *execInfo, CDiagParameters *values, CDiagParameters **const result)
{
    int target = scope(values);
    int identifier = id(values);
    int index = subIndex(values);
    int state = ResultNone;
    if (m_isLocal == 1) {
        if (identifier == LocalLog || identifier == LocalBuffer) {
            char bytes[BufferSize + 1];
            unsigned short size = 0;
            *result = createParameters(0, 0);
            if (identifier == LocalLog)
                size = fread(bytes, BufferSize, 1, localFile);
            else if (identifier == LocalBuffer)
                size = diagReadBuffer(BufferSize, bytes);
            if ((identifier == LocalLog || identifier == LocalBuffer) & (size != 0)) {
                for (unsigned short i = 0; i < size; i++)
                    (*result)->append((unsigned char)bytes[i]);
            }
        }
        return ResultOutput;
    }
    identifier = id(values);
    CDiagParameters *parameters;
    if (!copyParameters(values, &parameters)) {
        diagError(1803, textReadNoData);
        return ResultError;
    }
    m_isAnswered = 0;
    if (isExternal(target, identifier)) {
        if (!CDiagWrapper::instance()->sendReply(OperationFileRead, target, identifier, -1, parameters, *result)) {
            diagError(1810, textReadNotSent);
            if (m_hasDenial == 1)
                continueEvent(FunctionDenial, execInfo, *result, m_block);
            else
                state = ResultError;
        } else
            state = ResultOutput;
    } else {
        if (!enter(execInfo, 1, 0)) {
            diagError(1804, textReadNoAsyncSection);
            state = ResultError;
        }
        if (!CDiagWrapper::instance()->readFile(target, identifier, index, parameters, this))
            printf(textCannotRead);
    }
    delete parameters;
    return state;
}

int CRBDiagIOSub::Impl::writeFile(CRBDiagExecInfo *execInfo, CDiagParameters *values)
{
    int state = ResultOutput;
    if (!values)
        return ResultOutput;
    int target = scope(values);
    int identifier = id(values);
    int index = subIndex(values);
    if (m_isLocal == 1) {
        if (identifier == LocalConfiguration) {
            CDiagByteOrder order(DIAG_LITTLE_ENDIAN);
            unsigned char *bytes;
            unsigned short size = values->size();
            if (diagCopyBytes(&bytes, values, order) == 1) {
                fwrite(bytes, size, 1, localFile);
                delete bytes;
            }
        }
        return ResultOutput;
    }
    identifier = id(values);
    CDiagParameters *parameters;
    if (!copyParameters(values, &parameters)) {
        printf(textWriteNoData);
        return ResultOutput;
    }
    if (isExternal(target, identifier)) {
        CDiagParameters *answer = 0;
        if (!CDiagWrapper::instance()->sendReply(OperationFileWrite, target, identifier, index, parameters, answer)) {
            diagError(1811, textWriteNotSent);
            if (m_hasDenial == 1) {
                continueEvent(FunctionDenial, execInfo, answer, m_block);
                state = ResultNone;
            } else
                state = ResultError;
        }
    } else {
        if (!CDiagWrapper::instance()->writeFile(target, identifier, index, parameters, m_hasStatus ? this : 0))
            printf(textCannotWrite);
        delete parameters;
        return waitForStatus(execInfo);
    }
    delete parameters;
    return state;
}

int CRBDiagIOSub::Impl::closeFile(CRBDiagExecInfo *execInfo, CDiagParameters *values)
{
    int target = scope(values);
    int identifier = id(values);
    int index = subIndex(values);
    int state = ResultOutput;
    CDiagParameters *parameters = 0;
    if (m_isLocal == 1) {
        if (identifier == LocalConfiguration || identifier == LocalLog)
            fclose(localFile);
        else if (identifier == LocalBuffer)
            diagCloseBuffer();
        return ResultOutput;
    }
    copyParameters(values, &parameters);
    if (isExternal(target, identifier)) {
        CDiagParameters *answer = 0;
        if (!CDiagWrapper::instance()->sendReply(OperationFileClose, target, identifier, index, parameters, answer)) {
            diagError(1812, textOpenNotSent);
            state = ResultError;
        }
    } else {
        if (!CDiagWrapper::instance()->closeFile(target, identifier, index, parameters, m_hasStatus ? this : 0))
            printf(textCannotClose);
        delete parameters;
        return waitForStatus(execInfo);
    }
    delete parameters;
    return state;
}

int CRBDiagIOSub::Impl::fileSize(CRBDiagExecInfo *execInfo, CDiagParameters *values, CDiagParameters **result)
{
    int target = scope(values);
    int identifier = id(values);
    int index = subIndex(values);
    CDiagParameters *parameters = 0;
    int state = ResultNone;
    m_type = type(values);
    if (m_isLocal == 1) {
        *result = createParameters(0, 0);
        if (identifier == LocalLog) {
            if (!localFile)
                return ResultOutput;
            long position = ftell(localFile);
            fseek(localFile, 0, SeekEnd);
            (*result)->append((unsigned)ftell(localFile));
            fseek(localFile, position, SeekStart);
        } else if (identifier == LocalBuffer)
            (*result)->append((unsigned)diagBufferSize());
        return ResultOutput;
    }
    copyParameters(values, &parameters);
    if (isExternal(target, identifier)) {
        if (!CDiagWrapper::instance()->sendReply(OperationFileSize, target, identifier, index, values, *result))
            diagError(1813, textSizeNotSent);
        state = ResultOutput;
    } else {
        if (!enter(execInfo, 1, 0)) {
            diagError(1806, textSizeNoAsyncSection);
            state = ResultError;
        }
        if (!CDiagWrapper::instance()->requestFileSize(target, identifier, index, parameters, this))
            printf(textCannotGetSize);
    }
    m_isAnswered = 0;
    delete parameters;
    return state;
}

int CRBDiagIOSub::Impl::remove(CRBDiagExecInfo *execInfo, CDiagParameters *values)
{
    int target = scope(values);
    int identifier = id(values);
    int index = subIndex(values);
    CDiagParameters *parameters = 0;
    copyParameters(values, &parameters);
    int state = ResultNone;
    if (isExternal(target, identifier)) {
        CDiagParameters *answer = 0;
        if (!CDiagWrapper::instance()->sendReply(OperationDelete, target, identifier, index, parameters, answer)) {
            diagError(1811, textDeleteNotSent);
            state = ResultError;
        }
    } else {
        if (!CDiagWrapper::instance()->request(OperationDelete, target, identifier, index, parameters,
                                               m_hasStatus ? this : 0))
            printf(textCannotDelete);
        state = waitForStatus(execInfo);
    }
    delete parameters;
    return state;
}

int CRBDiagIOSub::Impl::seek(CRBDiagExecInfo *execInfo, CDiagParameters *values)
{
    int target = scope(values);
    int identifier = id(values);
    int index = subIndex(values);
    CDiagParameters *parameters = 0;
    copyParameters(values, &parameters);
    int state = ResultOutput;
    if (isExternal(target, identifier)) {
        CDiagParameters *answer = 0;
        if (!CDiagWrapper::instance()->sendReply(OperationSeek, target, identifier, index, parameters, answer)) {
            diagError(1824, textSeekNotSent);
            state = ResultError;
            if (m_hasDenial == 1) {
                continueEvent(FunctionDenial, execInfo, answer, m_block);
                state = ResultNone;
            }
        }
    }
    delete parameters;
    return state;
}
