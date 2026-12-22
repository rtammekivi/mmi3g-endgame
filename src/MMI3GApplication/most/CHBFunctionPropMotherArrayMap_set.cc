/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN16CHBMessageStreamC1Ev=0x0807dd08 _ZN16CHBMessageStreamC1ERKS_=0x0807d454 _ZN16CHBMessageStreamD1Ev=0x0807d524 _ZN17CHBParameterArrayC1Ev=0x080a16f6 _ZN17CHBParameterArrayD1Ev=0x08099528 _ZN16CHBFunctionEventC1Ei=0x0809a864 _ZN16CHBFunctionEventD1Ev=0x0809a928 */
#include "CHBFunctionPropSingle.h"
#include "CHBLogFuncPropDynamicArrayOfRecord.h"

struct CArrayWindow {
    unsigned short m_functionId;
    int m_receiver;
    unsigned short m_tag;
    unsigned short m_size;
};

class CArrayWindowSender {
public:
    CArrayWindow *find(unsigned short windowId) __asm__("FUN_080972d0");
    void sendError(unsigned short functionId, unsigned char code, CHBMessageStream info, int receiver)
        __asm__("FUN_0809803c");

private:
    int m_0[8];
};

void resizeParameters(CHBParameterArray *parameters, int count, CHBParameter *const &value) __asm__("FUN_080a26e0");

class CHBFunctionPropMotherArrayMap : public CHBFunctionBase {
public:
    virtual void vf44();
    virtual void vf48();
    virtual void vf4c();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5c();
    virtual void vf60();
    virtual void vf64();
    virtual void vf68();
    virtual void vf6c();
    virtual void vf70();
    virtual void vf74();
    virtual void vf78();
    virtual void vf7c();
    virtual void vf80();
    virtual void vf84();
    virtual void vf88();
    virtual void vf8c();
    virtual void vf90();
    virtual void vf94();
    virtual void vf98();
    virtual void vf9c();
    virtual void vfa0();
    virtual void vfa4();
    virtual void vfa8();
    virtual int readTag(CHBMessageStream *stream, unsigned short *tag);

    int readSETGETMessage(unsigned short windowId, CHBMessageStream *stream) __asm__("FUN_0923c578");
    int readSETMessage(unsigned short windowId, CHBMessageStream *stream) __asm__("FUN_0923d5d0");

private:
    int isVisible(unsigned short tag, int index, CArrayWindow *window) __asm__("FUN_0923ba48");
    int indexOf(unsigned short tag) __asm__("FUN_080a19b0");
    int positionOf(unsigned short tag) __asm__("FUN_080a1cc4");

    int m_140[23];
    unsigned char m_columns;
    char m_233[187];
    CHBParameterRecords m_records;
    char m_452[64];
    CArrayWindowSender m_sender;
};

extern const CHBTraceInfo traceReadSetGet __asm__("d_09d83608");
extern const CHBTraceInfo traceReadSet __asm__("d_09d83614");
extern const char sDataWasSetStartingTag0xXPosHu[] __asm__("s_099ef2b8");
extern const char sErrorValidatingParamDOfRecordD[] __asm__("s_099ef30c");
extern const char sReadingDataFailedReasonD[] __asm__("s_099ef334");
extern const char sOneRecordWasSetTag0xXPosHu[] __asm__("s_099ef354");
extern const char sErrorValidatingParamD[] __asm__("s_099ef398");
extern const char sOneParameterWasSetTag0xXPosHu[] __asm__("s_099ef3b4");
extern const char sDataWasSetStartingTag0xXPosHu2[] __asm__("s_099ef404");
extern const char sOneRecordWasSetTag0xXPosHu2[] __asm__("s_099ef454");
extern const char sOneParameterWasSetTag0xXPosHu2[] __asm__("s_099ef494");

static inline unsigned bytesLeft(const CHBMessageStream *stream)
{
    unsigned size = stream->m_size;
    unsigned position = stream->m_position;
    return size > position ? size - position : 0;
}

static inline unsigned bytesRead(const CHBMessageStream *stream)
{
    return stream->m_size - bytesLeft(stream);
}

static inline void writeTag(CHBMessageStream &stream, const unsigned short &tag)
{
    unsigned char byte = tag >> 8;
    stream.writeByte(byte);
    byte = tag;
    stream.writeByte(byte);
}

static inline void clearParameters(CHBParameterArray &parameters)
{
    resizeParameters(&parameters, 0, 0);
}

int CHBFunctionPropMotherArrayMap::readSETGETMessage(unsigned short windowId, CHBMessageStream *stream)
{
    CHBTrace trace(&traceReadSetGet);
    int result = 1;
    if (supports(4)) {
        CArrayWindow *window = m_sender.find(windowId);
        if (window) {
            int count = 0;
            int status = 1;
            int isValid = 1;
            int total = 0;
            unsigned short firstTag = 0;
            unsigned char position = 0;
            unsigned short tag = 0;
            int isHidden = 0;
            unsigned start = 0;
            unsigned end = 0;
            int column = 0;
            int index;
            CHBParameterArray parameters;
            CHBMessageStream reply;
            readTag(stream, &firstTag);
            stream->read(&position, 1);
            if (firstTag == 0) {
                if (position == 0) {
                    while (count < window->m_size) {
                        if (!readTag(stream, &tag))
                            break;
                        index = indexOf(tag);
                        if (index == -1 || !isVisible(tag, count, window)) {
                            clearParameters(parameters);
                            isValid = 0;
                            isHidden = 1;
                        } else {
                            const CHBParameterArray &source = m_records[index].m_parameters;
                            column = 1;
                            parameters = source;
                            while (status && column < parameters.count()) {
                                start = bytesRead(stream);
                                status = parameters[column]->validateStream(stream);
                                end = bytesRead(stream);
                                column++;
                            }
                        }
                        if (!status)
                            isValid = 0;
                        count++;
                        if (!isValid)
                            break;
                    }
                    if (isValid) {
                        if (!isCompletelyRead(stream)) {
                            CHBMessageStream info;
                            m_sender.sendError(windowId, 5, info, window->m_receiver);
                            return 1;
                        }
                        total = count;
                        stream->m_position = 0;
                        readTag(stream, &firstTag);
                        stream->read(&position, 1);
                        for (count = 0; count < total; count++) {
                            readTag(stream, &tag);
                            index = indexOf(tag);
                            parameters = m_records[index].m_parameters;
                            for (column = 1; column < parameters.count(); column++)
                                parameters[column]->readFromStream(stream, 0);
                        }
                        trace.info(sDataWasSetStartingTag0xXPosHu,
                                   window->m_tag, positionOf(window->m_tag), total);
                        CHBFunctionEvent event(2);
                        unsigned short device = block()->address();
                        event.m_device = device;
                        event.m_functionId = m_functionId;
                        event.m_8 = positionOf(window->m_tag);
                        event.m_12 = -1;
                        event.m_count = total;
                        event.m_receiver = window->m_receiver;
                        notify(&event);
                    } else if (isHidden) {
                        CHBMessageStream info;
                        int offset = (count - 1) * m_columns + 3;
                        unsigned char field = offset > 255 ? 0 : offset;
                        info.writeByte(field);
                        writeTag(info, tag);
                        m_sender.sendError(window->m_functionId, 7, info, window->m_receiver);
                    } else {
                        trace.warning(sErrorValidatingParamDOfRecordD, column, count);
                        if (parameters.count() > 0)
                            status = parameters[column - 1]->m_error;
                        else
                            status = PARAMETER_NO_STREAM;
                        trace.warning(sReadingDataFailedReasonD, status);
                        if (m_repliesToSender) {
                            CHBMessageStream info;
                            int offset = (count - 1) * m_columns + column + 2;
                            unsigned char field = offset > 255 ? 0 : offset;
                            const char *data = 0;
                            switch (status) {
                            case PARAMETER_BAD_LENGTH:
                            case PARAMETER_OUT_OF_RANGE:
                                info.writeByte(field);
                                if (end > start) {
                                    data = (const char *)streamData(stream);
                                    info.write(data + start, end - start);
                                }
                                m_sender.sendError(window->m_functionId, 6, info, window->m_receiver);
                                break;
                            case PARAMETER_BAD_STREAM:
                                m_sender.sendError(window->m_functionId, 5, CHBMessageStream(), window->m_receiver);
                                break;
                            case PARAMETER_NO_STREAM:
                                stream->m_position = 0;
                                m_sender.sendError(window->m_functionId, 32, *stream, window->m_receiver);
                                break;
                            default:
                                m_sender.sendError(window->m_functionId, 32, *stream, window->m_receiver);
                                break;
                            }
                        }
                    }
                }
            } else if (position == 0) {
                readTag(stream, &tag);
                index = indexOf(tag);
                if (index == -1 || !isVisible(tag, -1, window)) {
                    clearParameters(parameters);
                    isValid = 0;
                    isHidden = 1;
                } else {
                    column = 1;
                    parameters = m_records[index].m_parameters;
                    while (status && column < parameters.count()) {
                        start = bytesRead(stream);
                        status = parameters[column]->validateStream(stream);
                        end = bytesRead(stream);
                        column++;
                    }
                }
                if (!status)
                    isValid = 0;
                if (isValid) {
                    if (!isCompletelyRead(stream)) {
                        CHBMessageStream info;
                        m_sender.sendError(windowId, 5, info, window->m_receiver);
                        return 1;
                    }
                    stream->m_position = 0;
                    readTag(stream, &firstTag);
                    stream->read(&position, 1);
                    readTag(stream, &tag);
                    index = indexOf(tag);
                    parameters = m_records[index].m_parameters;
                    for (column = 1; column < parameters.count(); column++)
                        parameters[column]->readFromStream(stream, 0);
                    trace.info(sOneRecordWasSetTag0xXPosHu, tag, index);
                    CHBFunctionEvent event(2);
                    unsigned short device = block()->address();
                    event.m_device = device;
                    event.m_functionId = m_functionId;
                    event.m_8 = index;
                    event.m_12 = -1;
                    event.m_count = 1;
                    event.m_receiver = window->m_receiver;
                    notify(&event);
                } else if (isHidden) {
                    CHBMessageStream info;
                    unsigned char field = 3;
                    info.writeByte(field);
                    writeTag(info, tag);
                    m_sender.sendError(window->m_functionId, 7, info, window->m_receiver);
                } else {
                    trace.warning(sErrorValidatingParamD, column);
                    if (parameters.count() > 0)
                        status = parameters[column - 1]->m_error;
                    else
                        status = PARAMETER_NO_STREAM;
                    trace.warning(sReadingDataFailedReasonD, status);
                    if (m_repliesToSender) {
                        CHBMessageStream info;
                        int offset = column + 2;
                        unsigned char field = offset >= 255 ? 0 : offset;
                        const char *data = 0;
                        switch (status) {
                        case PARAMETER_BAD_LENGTH:
                        case PARAMETER_OUT_OF_RANGE:
                            info.writeByte(field);
                            if (end > start) {
                                data = (const char *)streamData(stream);
                                info.write(data + start, end - start);
                            }
                            m_sender.sendError(window->m_functionId, 6, info, window->m_receiver);
                            break;
                        case PARAMETER_BAD_STREAM:
                            m_sender.sendError(window->m_functionId, 5, CHBMessageStream(), window->m_receiver);
                            break;
                        case PARAMETER_NO_STREAM:
                            stream->m_position = 0;
                            m_sender.sendError(window->m_functionId, 32, *stream, window->m_receiver);
                            break;
                        default:
                            m_sender.sendError(window->m_functionId, 32, *stream, window->m_receiver);
                            break;
                        }
                    }
                }
            } else {
                index = indexOf(firstTag);
                if (position == 0 || position > m_columns) {
                    CHBMessageStream info;
                    unsigned char field = 2;
                    info.writeByte(field);
                    m_sender.sendError(window->m_functionId, 6, info, window->m_receiver);
                    return 1;
                }
                if (index == -1 || !isVisible(firstTag, -1, window)) {
                    clearParameters(parameters);
                    isValid = 0;
                    isHidden = 1;
                } else {
                    parameters = m_records[index].m_parameters;
                    start = bytesRead(stream);
                    status = parameters[position - 1]->validateStream(stream);
                    end = bytesRead(stream);
                }
                if (status) {
                    if (!isCompletelyRead(stream)) {
                        CHBMessageStream info;
                        m_sender.sendError(windowId, 5, info, window->m_receiver);
                        return 1;
                    }
                    stream->m_position = 0;
                    readTag(stream, &tag);
                    stream->read(&position, 1);
                    index = indexOf(tag);
                    parameters = m_records[index].m_parameters;
                    parameters[position - 1]->readFromStream(stream, 0);
                    trace.info(sOneParameterWasSetTag0xXPosHu, tag,
                               index, position - 1);
                    CHBFunctionEvent event(2);
                    unsigned short device = block()->address();
                    event.m_device = device;
                    event.m_functionId = m_functionId;
                    event.m_8 = index;
                    event.m_12 = position - 1;
                    event.m_count = 1;
                    event.m_receiver = window->m_receiver;
                    notify(&event);
                } else if (isHidden) {
                    CHBMessageStream info;
                    unsigned char field = 1;
                    info.writeByte(field);
                    writeTag(info, firstTag);
                    m_sender.sendError(window->m_functionId, 7, info, window->m_receiver);
                } else {
                    trace.warning(sErrorValidatingParamD, position - 1);
                    if (parameters.count() > 0)
                        status = parameters[position - 1]->m_error;
                    else
                        status = PARAMETER_NO_STREAM;
                    trace.warning(sReadingDataFailedReasonD, status);
                    if (m_repliesToSender) {
                        CHBMessageStream info;
                        unsigned char field = 3;
                        const char *data = 0;
                        switch (status) {
                        case PARAMETER_BAD_LENGTH:
                        case PARAMETER_OUT_OF_RANGE:
                            info.writeByte(field);
                            if (end > start) {
                                data = (const char *)streamData(stream);
                                info.write(data + start, end - start);
                            }
                            m_sender.sendError(window->m_functionId, 6, info, window->m_receiver);
                            break;
                        case PARAMETER_BAD_STREAM:
                            m_sender.sendError(window->m_functionId, 5, CHBMessageStream(), window->m_receiver);
                            break;
                        case PARAMETER_NO_STREAM:
                            stream->m_position = 0;
                            m_sender.sendError(window->m_functionId, 32, *stream, window->m_receiver);
                            break;
                        default:
                            m_sender.sendError(window->m_functionId, 32, *stream, window->m_receiver);
                            break;
                        }
                    }
                }
            }
        }
    } else {
        result = 0;
    }
    return result;
}

int CHBFunctionPropMotherArrayMap::readSETMessage(unsigned short windowId, CHBMessageStream *stream)
{
    CHBTrace trace(&traceReadSet);
    int result = 1;
    if (supports(1)) {
        CArrayWindow *window = m_sender.find(windowId);
        if (window) {
            int count = 0;
            int status = 1;
            int isValid = 1;
            int total = 0;
            unsigned short firstTag = 0;
            unsigned char position = 0;
            unsigned short tag = 0;
            int isHidden = 0;
            unsigned start = 0;
            unsigned end = 0;
            int column = 0;
            int index;
            CHBParameterArray parameters;
            CHBMessageStream reply;
            readTag(stream, &firstTag);
            stream->read(&position, 1);
            if (firstTag == 0) {
                if (position == 0) {
                    while (count < window->m_size) {
                        if (!readTag(stream, &tag))
                            break;
                        index = indexOf(tag);
                        if (index == -1 || !isVisible(tag, count, window)) {
                            clearParameters(parameters);
                            isValid = 0;
                            isHidden = 1;
                        } else {
                            const CHBParameterArray &source = m_records[index].m_parameters;
                            column = 1;
                            parameters = source;
                            while (status && column < parameters.count()) {
                                start = bytesRead(stream);
                                status = parameters[column]->validateStream(stream);
                                end = bytesRead(stream);
                                column++;
                            }
                        }
                        if (!status)
                            isValid = 0;
                        count++;
                        if (!isValid)
                            break;
                    }
                    if (isValid) {
                        if (!isCompletelyRead(stream)) {
                            CHBMessageStream info;
                            m_sender.sendError(windowId, 5, info, window->m_receiver);
                            return 1;
                        }
                        total = count;
                        stream->m_position = 0;
                        readTag(stream, &firstTag);
                        stream->read(&position, 1);
                        for (count = 0; count < total; count++) {
                            readTag(stream, &tag);
                            index = indexOf(tag);
                            parameters = m_records[index].m_parameters;
                            for (column = 1; column < parameters.count(); column++)
                                parameters[column]->readFromStream(stream, 0);
                        }
                        trace.info(sDataWasSetStartingTag0xXPosHu2,
                                   window->m_tag, positionOf(window->m_tag), total);
                        CHBFunctionEvent event(0);
                        unsigned short device = block()->address();
                        event.m_device = device;
                        event.m_functionId = m_functionId;
                        event.m_8 = positionOf(window->m_tag);
                        event.m_12 = -1;
                        event.m_count = total;
                        event.m_receiver = window->m_receiver;
                        notify(&event);
                    } else if (isHidden) {
                        CHBMessageStream info;
                        int offset = (count - 1) * m_columns + 3;
                        unsigned char field = offset > 255 ? 0 : offset;
                        info.writeByte(field);
                        writeTag(info, tag);
                        m_sender.sendError(window->m_functionId, 7, info, window->m_receiver);
                    } else {
                        trace.warning(sErrorValidatingParamDOfRecordD, column, count);
                        if (parameters.count() > 0)
                            status = parameters[column - 1]->m_error;
                        else
                            status = PARAMETER_NO_STREAM;
                        trace.warning(sReadingDataFailedReasonD, status);
                        if (m_repliesToSender) {
                            CHBMessageStream info;
                            int offset = (count - 1) * m_columns + column + 2;
                            unsigned char field = offset > 255 ? 0 : offset;
                            const char *data = 0;
                            switch (status) {
                            case PARAMETER_BAD_LENGTH:
                            case PARAMETER_OUT_OF_RANGE:
                                info.writeByte(field);
                                if (end > start) {
                                    data = (const char *)streamData(stream);
                                    info.write(data + start, end - start);
                                }
                                m_sender.sendError(window->m_functionId, 6, info, window->m_receiver);
                                break;
                            case PARAMETER_BAD_STREAM:
                                m_sender.sendError(window->m_functionId, 5, CHBMessageStream(), window->m_receiver);
                                break;
                            case PARAMETER_NO_STREAM:
                                stream->m_position = 0;
                                m_sender.sendError(window->m_functionId, 32, *stream, window->m_receiver);
                                break;
                            default:
                                m_sender.sendError(window->m_functionId, 32, *stream, window->m_receiver);
                                break;
                            }
                        }
                    }
                }
            } else if (position == 0) {
                readTag(stream, &tag);
                index = indexOf(tag);
                if (index == -1 || !isVisible(tag, -1, window)) {
                    clearParameters(parameters);
                    isValid = 0;
                    isHidden = 1;
                } else {
                    column = 1;
                    parameters = m_records[index].m_parameters;
                    while (status && column < parameters.count()) {
                        start = bytesRead(stream);
                        status = parameters[column]->validateStream(stream);
                        end = bytesRead(stream);
                        column++;
                    }
                }
                if (!status)
                    isValid = 0;
                if (isValid) {
                    if (!isCompletelyRead(stream)) {
                        CHBMessageStream info;
                        m_sender.sendError(windowId, 5, info, window->m_receiver);
                        return 1;
                    }
                    stream->m_position = 0;
                    readTag(stream, &firstTag);
                    stream->read(&position, 1);
                    readTag(stream, &tag);
                    index = indexOf(tag);
                    parameters = m_records[index].m_parameters;
                    for (column = 1; column < parameters.count(); column++)
                        parameters[column]->readFromStream(stream, 0);
                    trace.info(sOneRecordWasSetTag0xXPosHu2, tag, index);
                    CHBFunctionEvent event(0);
                    unsigned short device = block()->address();
                    event.m_device = device;
                    event.m_functionId = m_functionId;
                    event.m_8 = index;
                    event.m_12 = -1;
                    event.m_count = 1;
                    event.m_receiver = window->m_receiver;
                    notify(&event);
                } else if (isHidden) {
                    CHBMessageStream info;
                    unsigned char field = 3;
                    info.writeByte(field);
                    writeTag(info, tag);
                    m_sender.sendError(window->m_functionId, 7, info, window->m_receiver);
                } else {
                    trace.warning(sErrorValidatingParamD, column);
                    if (parameters.count() > 0)
                        status = parameters[column - 1]->m_error;
                    else
                        status = PARAMETER_NO_STREAM;
                    trace.warning(sReadingDataFailedReasonD, status);
                    if (m_repliesToSender) {
                        CHBMessageStream info;
                        int offset = column + 2;
                        unsigned char field = offset >= 255 ? 0 : offset;
                        const char *data = 0;
                        switch (status) {
                        case PARAMETER_BAD_LENGTH:
                        case PARAMETER_OUT_OF_RANGE:
                            info.writeByte(field);
                            if (end > start) {
                                data = (const char *)streamData(stream);
                                info.write(data + start, end - start);
                            }
                            m_sender.sendError(window->m_functionId, 6, info, window->m_receiver);
                            break;
                        case PARAMETER_BAD_STREAM:
                            m_sender.sendError(window->m_functionId, 5, CHBMessageStream(), window->m_receiver);
                            break;
                        case PARAMETER_NO_STREAM:
                            stream->m_position = 0;
                            m_sender.sendError(window->m_functionId, 32, *stream, window->m_receiver);
                            break;
                        default:
                            m_sender.sendError(window->m_functionId, 32, *stream, window->m_receiver);
                            break;
                        }
                    }
                }
            } else {
                index = indexOf(firstTag);
                if (position == 0 || position > m_columns) {
                    CHBMessageStream info;
                    unsigned char field = 2;
                    info.writeByte(field);
                    m_sender.sendError(window->m_functionId, 6, info, window->m_receiver);
                    return 1;
                }
                if (index == -1 || !isVisible(firstTag, -1, window)) {
                    clearParameters(parameters);
                    isValid = 0;
                    isHidden = 1;
                } else {
                    parameters = m_records[index].m_parameters;
                    start = bytesRead(stream);
                    status = parameters[position - 1]->validateStream(stream);
                    end = bytesRead(stream);
                }
                if (status) {
                    if (!isCompletelyRead(stream)) {
                        CHBMessageStream info;
                        m_sender.sendError(windowId, 5, info, window->m_receiver);
                        return 1;
                    }
                    stream->m_position = 0;
                    readTag(stream, &tag);
                    stream->read(&position, 1);
                    index = indexOf(tag);
                    parameters = m_records[index].m_parameters;
                    parameters[position - 1]->readFromStream(stream, 0);
                    trace.info(sOneParameterWasSetTag0xXPosHu2, tag,
                               index, position - 1);
                    CHBFunctionEvent event(0);
                    unsigned short device = block()->address();
                    event.m_device = device;
                    event.m_functionId = m_functionId;
                    event.m_8 = index;
                    event.m_12 = position - 1;
                    event.m_count = 1;
                    event.m_receiver = window->m_receiver;
                    notify(&event);
                } else if (isHidden) {
                    CHBMessageStream info;
                    unsigned char field = 1;
                    info.writeByte(field);
                    writeTag(info, tag);
                    m_sender.sendError(window->m_functionId, 7, info, window->m_receiver);
                } else {
                    trace.warning(sErrorValidatingParamD, position - 1);
                    if (parameters.count() > 0)
                        status = parameters[position - 1]->m_error;
                    else
                        status = PARAMETER_NO_STREAM;
                    trace.warning(sReadingDataFailedReasonD, status);
                    if (m_repliesToSender) {
                        CHBMessageStream info;
                        unsigned char field = 3;
                        const char *data = 0;
                        switch (status) {
                        case PARAMETER_BAD_LENGTH:
                        case PARAMETER_OUT_OF_RANGE:
                            info.writeByte(field);
                            if (end > start) {
                                data = (const char *)streamData(stream);
                                info.write(data + start, end - start);
                            }
                            m_sender.sendError(window->m_functionId, 6, info, window->m_receiver);
                            break;
                        case PARAMETER_BAD_STREAM:
                            m_sender.sendError(window->m_functionId, 5, CHBMessageStream(), window->m_receiver);
                            break;
                        case PARAMETER_NO_STREAM:
                            stream->m_position = 0;
                            m_sender.sendError(window->m_functionId, 32, *stream, window->m_receiver);
                            break;
                        default:
                            m_sender.sendError(window->m_functionId, 32, *stream, window->m_receiver);
                            break;
                        }
                    }
                }
            }
        }
    } else {
        result = 0;
    }
    return result;
}
