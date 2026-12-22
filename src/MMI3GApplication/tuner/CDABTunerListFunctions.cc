/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most */
/* asmtree-syms: _ZN27CHBLogFuncPropArrayOfRecordC2EP16CHBLogFuncConfig=0x08c60388 _ZN27CHBLogFuncPropArrayOfRecordD2Ev=0x08c603d4 _ZN14CHBLogFuncBase5resetEv=0x08c6d80c _ZN18CHBParameterColumnD1Ev=0x0805f374 _ZN18CHBParameterColumnD2Ev=0x0805f374 _ZN15CHBNumberColumnC1Ev=0x08098974 _ZN15CHBStringColumnC1Ev=0x081b8ff4 _ZN15CHBStreamColumnC1Ev=0x081b9014 _ZN13CHBFlagColumnC1Ev=0x081a9694 _ZN12CHBParaUInt8C1EiRK13CHBUInt8Range=0x0809ca50 _ZN11CHBParaInt8C1EiRK12CHBInt8Range=0x0809c8cc _ZN13CHBParaUInt16C1EiRK14CHBUInt16Range=0x0809cc98 _ZN12CHBParaInt16C1EiRK13CHBInt16Range=0x0809cb14 _ZN13CHBParaUInt32C1EiRK14CHBUInt32Range=0x0809cf20 _ZN18CHBParaShortStreamC1Ej=0x0809b8c0 _ZN11CHBParaFlagC1Ei=0x0809e614 _ZN13CHBParaStringC1ERK9CHBStringjiPFS0_PKciEPFiS2_PcicEc=0x08c57028 _ZN9CHBStringD1Ev=0x08077774 _Znwj=0x0807e738 _ZdlPv=0x0807e414 _ZN16CHBParaBoolFieldC1Ej=0x08c57ec8 _ZN23CHBParaClassifiedStreamC1EtRK9CHBString=0x08c7cfa8 _ZN9CHBStringC1EPKc=0x08078040 _ZN16CHBMessageStreamC1Ev=0x0807dd08 _ZN16CHBMessageStreamD1Ev=0x0807d524 _ZN17CHBParameterArrayC1Ei=0x08099550 _ZN16CDABTunerList21016createParametersEt=0x091ff83c _ZN16CDABTunerList21316createParametersEt=0x091ff0f0 _ZN16CDABTunerList40216createParametersEt=0x091fef7c _ZN16CDABTunerList50016createParametersEt=0x091febcc _ZN16CDABTunerList51016createParametersEt=0x091fe970 _ZN16CDABTunerList52016createParametersEt=0x091fe708 _ZN16CDABTunerListf0316createParametersEt=0x091ff5e0 _ZN16CDABTunerListf0416createParametersEt=0x091ff378 _ZN16CDABTunerListf0516createParametersEt=0x091fede0 _ZN16CDABTunerListf0b16createParametersEt=0x091fe568 _ZN16CDABTunerListf1316createParametersEt=0x091fe258 */
#include "CDABTunerListFunctions.h"
#include "CHBParaBoolField.h"
#include "CHBParaClassifiedStream.h"
#include "CHBParaNumber.h"
#include "CHBParaString.h"

extern const CHBUInt8Range dabRange1 __asm__("d_09d82e88");
extern const CHBUInt8Range dabRange2 __asm__("d_09d82e78");
extern const CHBUInt8Range dabRange3 __asm__("d_09d82e28");
extern const char s_099e06dc[];

CHBParameterArray CDABTunerList210::createParameters(unsigned short tag)
{
    int index = indexOfTag(tag);
    CHBParameterArray parameters(m_recordWidth);
    if (index == -1) {
        CHBParaUInt16 *parameter = new CHBParaUInt16(tag, uint16Range);
        CHBMessageStream stream;
        stream.writeByte(tag >> 8);
        stream.writeByte(tag);
        parameter->readFromStream(&stream, 0);
        parameters.append(parameter);
        parameters.append(new CHBParaUInt16(0, uint16Range));
        parameters.append(new CHBParaUInt8(0, uint8Range));
        parameters.append(new CHBParaFlag(0));
        parameters.append(new CHBParaUInt16(0, uint16Range));
        CHBParaString *text1 = new CHBParaString(CHBString(), 16, 0, 0, 0, '?');
        parameters.append(text1);
    } else {
        parameters = m_records[index].m_parameters;
    }
    return parameters;
}

CHBParameterArray CDABTunerList213::createParameters(unsigned short tag)
{
    int index = indexOfTag(tag);
    CHBParameterArray parameters(m_recordWidth);
    if (index == -1) {
        CHBParaUInt16 *parameter = new CHBParaUInt16(tag, uint16Range);
        CHBMessageStream stream;
        stream.writeByte(tag >> 8);
        stream.writeByte(tag);
        parameter->readFromStream(&stream, 0);
        parameters.append(parameter);
        parameters.append(new CHBParaUInt16(0, uint16Range));
        parameters.append(new CHBParaUInt8(0, uint8Range));
        parameters.append(new CHBParaUInt8(0, dabRange1));
        parameters.append(new CHBParaUInt32(0, uint32Range));
        parameters.append(new CHBParaUInt16(0, uint16Range));
        parameters.append(new CHBParaFlag(0));
        parameters.append(new CHBParaFlag(0));
        parameters.append(new CHBParaFlag(0));
        CHBParaString *text1 = new CHBParaString(CHBString(), 5, 0, 0, 0, '?');
        parameters.append(text1);
        parameters.append(new CHBParaUInt32(0, uint32Range));
        parameters.append(new CHBParaUInt8(0, uint8Range));
    } else {
        parameters = m_records[index].m_parameters;
    }
    return parameters;
}

CHBParameterArray CDABTunerList402::createParameters(unsigned short tag)
{
    int index = indexOfTag(tag);
    CHBParameterArray parameters(m_recordWidth);
    if (index == -1) {
        CHBParaUInt16 *parameter = new CHBParaUInt16(tag, uint16Range);
        CHBMessageStream stream;
        stream.writeByte(tag >> 8);
        stream.writeByte(tag);
        parameter->readFromStream(&stream, 0);
        parameters.append(parameter);
        parameters.append(new CHBParaUInt32(0, uint32Range));
        parameters.append(new CHBParaUInt16(0, uint16Range));
        parameters.append(new CHBParaUInt8(0, dabRange2));
        parameters.append(new CHBParaUInt16(0, uint16Range));
    } else {
        parameters = m_records[index].m_parameters;
    }
    return parameters;
}

CHBParameterArray CDABTunerList500::createParameters(unsigned short tag)
{
    int index = indexOfTag(tag);
    CHBParameterArray parameters(m_recordWidth);
    if (index == -1) {
        CHBParaUInt16 *parameter = new CHBParaUInt16(tag, uint16Range);
        CHBMessageStream stream;
        stream.writeByte(tag >> 8);
        stream.writeByte(tag);
        parameter->readFromStream(&stream, 0);
        parameters.append(parameter);
        parameters.append(new CHBParaUInt16(0, uint16Range));
        parameters.append(new CHBParaUInt8(0, uint8Range));
        parameters.append(new CHBParaFlag(0));
        parameters.append(new CHBParaUInt16(0, uint16Range));
        CHBParaString *text1 = new CHBParaString(CHBString(), 16, 0, 0, 0, '?');
        parameters.append(text1);
        parameters.append(new CHBParaFlag(0));
        parameters.append(new CHBParaUInt16(0, uint16Range));
        parameters.append(new CHBParaUInt16(0, uint16Range));
    } else {
        parameters = m_records[index].m_parameters;
    }
    return parameters;
}

CHBParameterArray CDABTunerList510::createParameters(unsigned short tag)
{
    int index = indexOfTag(tag);
    CHBParameterArray parameters(m_recordWidth);
    if (index == -1) {
        CHBParaUInt16 *parameter = new CHBParaUInt16(tag, uint16Range);
        CHBMessageStream stream;
        stream.writeByte(tag >> 8);
        stream.writeByte(tag);
        parameter->readFromStream(&stream, 0);
        parameters.append(parameter);
        parameters.append(new CHBParaUInt16(0, uint16Range));
        parameters.append(new CHBParaUInt8(0, uint8Range));
        parameters.append(new CHBParaUInt32(0, uint32Range));
        parameters.append(new CHBParaFlag(0));
        parameters.append(new CHBParaUInt16(0, uint16Range));
        CHBParaString *text1 = new CHBParaString(CHBString(), 16, 0, 0, 0, '?');
        parameters.append(text1);
        parameters.append(new CHBParaUInt16(0, uint16Range));
        parameters.append(new CHBParaUInt8(0, uint8Range));
        CHBParaClassifiedStream *data2 = new CHBParaClassifiedStream(65535, CHBString(s_099e06dc));
        parameters.append(data2);
    } else {
        parameters = m_records[index].m_parameters;
    }
    return parameters;
}

CHBParameterArray CDABTunerList520::createParameters(unsigned short tag)
{
    int index = indexOfTag(tag);
    CHBParameterArray parameters(m_recordWidth);
    if (index == -1) {
        CHBParaUInt16 *parameter = new CHBParaUInt16(tag, uint16Range);
        CHBMessageStream stream;
        stream.writeByte(tag >> 8);
        stream.writeByte(tag);
        parameter->readFromStream(&stream, 0);
        parameters.append(parameter);
        parameters.append(new CHBParaUInt16(0, uint16Range));
        parameters.append(new CHBParaUInt8(0, uint8Range));
        parameters.append(new CHBParaUInt32(0, uint32Range));
        parameters.append(new CHBParaUInt16(0, uint16Range));
        parameters.append(new CHBParaFlag(0));
        parameters.append(new CHBParaUInt16(0, uint16Range));
        CHBParaString *text1 = new CHBParaString(CHBString(), 16, 0, 0, 0, '?');
        parameters.append(text1);
        parameters.append(new CHBParaUInt16(0, uint16Range));
        parameters.append(new CHBParaBoolField(8));
        parameters.append(new CHBParaUInt8(0, uint8Range));
    } else {
        parameters = m_records[index].m_parameters;
    }
    return parameters;
}

CHBParameterArray CDABTunerListf03::createParameters(unsigned short tag)
{
    int index = indexOfTag(tag);
    CHBParameterArray parameters(m_recordWidth);
    if (index == -1) {
        CHBParaUInt16 *parameter = new CHBParaUInt16(tag, uint16Range);
        CHBMessageStream stream;
        stream.writeByte(tag >> 8);
        stream.writeByte(tag);
        parameter->readFromStream(&stream, 0);
        parameters.append(parameter);
        parameters.append(new CHBParaUInt16(0, uint16Range));
        parameters.append(new CHBParaUInt8(0, uint8Range));
        parameters.append(new CHBParaUInt32(0, uint32Range));
        parameters.append(new CHBParaFlag(0));
        parameters.append(new CHBParaUInt16(0, uint16Range));
        CHBParaString *text1 = new CHBParaString(CHBString(), 16, 0, 0, 0, '?');
        parameters.append(text1);
        parameters.append(new CHBParaBoolField(16));
        parameters.append(new CHBParaUInt8(0, uint8Range));
        CHBParaClassifiedStream *data2 = new CHBParaClassifiedStream(65535, CHBString(s_099e06dc));
        parameters.append(data2);
    } else {
        parameters = m_records[index].m_parameters;
    }
    return parameters;
}

CHBParameterArray CDABTunerListf04::createParameters(unsigned short tag)
{
    int index = indexOfTag(tag);
    CHBParameterArray parameters(m_recordWidth);
    if (index == -1) {
        CHBParaUInt16 *parameter = new CHBParaUInt16(tag, uint16Range);
        CHBMessageStream stream;
        stream.writeByte(tag >> 8);
        stream.writeByte(tag);
        parameter->readFromStream(&stream, 0);
        parameters.append(parameter);
        parameters.append(new CHBParaUInt16(0, uint16Range));
        parameters.append(new CHBParaUInt8(0, uint8Range));
        parameters.append(new CHBParaUInt32(0, uint32Range));
        parameters.append(new CHBParaUInt16(0, uint16Range));
        parameters.append(new CHBParaFlag(0));
        parameters.append(new CHBParaUInt16(0, uint16Range));
        CHBParaString *text1 = new CHBParaString(CHBString(), 16, 0, 0, 0, '?');
        parameters.append(text1);
        parameters.append(new CHBParaUInt16(0, uint16Range));
        parameters.append(new CHBParaBoolField(8));
        parameters.append(new CHBParaUInt8(0, uint8Range));
    } else {
        parameters = m_records[index].m_parameters;
    }
    return parameters;
}

CHBParameterArray CDABTunerListf05::createParameters(unsigned short tag)
{
    int index = indexOfTag(tag);
    CHBParameterArray parameters(m_recordWidth);
    if (index == -1) {
        CHBParaUInt16 *parameter = new CHBParaUInt16(tag, uint16Range);
        CHBMessageStream stream;
        stream.writeByte(tag >> 8);
        stream.writeByte(tag);
        parameter->readFromStream(&stream, 0);
        parameters.append(parameter);
        parameters.append(new CHBParaUInt16(0, uint16Range));
        parameters.append(new CHBParaUInt8(0, uint8Range));
        parameters.append(new CHBParaUInt16(0, uint16Range));
        CHBParaString *text1 = new CHBParaString(CHBString(), 128, 0, 0, 0, '?');
        parameters.append(text1);
    } else {
        parameters = m_records[index].m_parameters;
    }
    return parameters;
}

CHBParameterArray CDABTunerListf0b::createParameters(unsigned short tag)
{
    int index = indexOfTag(tag);
    CHBParameterArray parameters(m_recordWidth);
    if (index == -1) {
        CHBParaUInt16 *parameter = new CHBParaUInt16(tag, uint16Range);
        CHBMessageStream stream;
        stream.writeByte(tag >> 8);
        stream.writeByte(tag);
        parameter->readFromStream(&stream, 0);
        parameters.append(parameter);
        parameters.append(new CHBParaUInt32(0, uint32Range));
        CHBParaString *text1 = new CHBParaString(CHBString(), 3, 0, 0, 0, '?');
        parameters.append(text1);
        parameters.append(new CHBParaUInt16(0, uint16Range));
        parameters.append(new CHBParaUInt8(0, uint8Range));
    } else {
        parameters = m_records[index].m_parameters;
    }
    return parameters;
}

CHBParameterArray CDABTunerListf13::createParameters(unsigned short tag)
{
    int index = indexOfTag(tag);
    CHBParameterArray parameters(m_recordWidth);
    if (index == -1) {
        CHBParaUInt16 *parameter = new CHBParaUInt16(tag, uint16Range);
        CHBMessageStream stream;
        stream.writeByte(tag >> 8);
        stream.writeByte(tag);
        parameter->readFromStream(&stream, 0);
        parameters.append(parameter);
        parameters.append(new CHBParaUInt16(0, uint16Range));
        parameters.append(new CHBParaUInt8(0, uint8Range));
        parameters.append(new CHBParaUInt32(0, uint32Range));
        parameters.append(new CHBParaUInt16(0, uint16Range));
        parameters.append(new CHBParaUInt16(0, uint16Range));
        parameters.append(new CHBParaFlag(0));
        parameters.append(new CHBParaFlag(0));
        parameters.append(new CHBParaUInt16(0, uint16Range));
        parameters.append(new CHBParaUInt16(0, uint16Range));
        CHBParaString *text1 = new CHBParaString(CHBString(), 16, 0, 0, 0, '?');
        parameters.append(text1);
        CHBParaString *text2 = new CHBParaString(CHBString(), 16, 0, 0, 0, '?');
        parameters.append(text2);
        CHBParaString *text3 = new CHBParaString(CHBString(), 128, 0, 0, 0, '?');
        parameters.append(text3);
        parameters.append(new CHBParaUInt8(0, uint8Range));
        parameters.append(new CHBParaUInt8(0, dabRange3));
    } else {
        parameters = m_records[index].m_parameters;
    }
    return parameters;
}
