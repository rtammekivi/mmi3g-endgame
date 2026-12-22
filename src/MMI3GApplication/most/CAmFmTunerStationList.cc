/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most -fno-omit-frame-pointer */
/* asmtree-syms: _Znwj=0x0807e738 _ZN16CHBMessageStreamC1Ev=0x0807dd08 _ZN16CHBMessageStreamD1Ev=0x0807d524 _ZN10CHBParaTagC1EiPKv=0x0809cc98 _ZN11CHBParaBoolC1Ei=0x0809e614 _ZN17CHBParameterArrayC1Ei=0x08099550 _ZN11CHBParaByteC1EiRK16CHBParaByteRange=0x0809ca50 _ZN12CHBParaULongC1EiRK17CHBParaULongRange=0x0809cf20 _ZN13CHBParaStringC1ERK9CHBStringjiPFS0_PKciEPFiS2_PcicEc=0x08c57028 _ZN9CHBStringD1Ev=0x08077774 _ZN11CHBParaDataC1Ei=0x08c57ec8 */
#include "CHBLogFuncPropDynamicArrayOfRecord.h"
#include "CHBParaString.h"
#include "CHBParaTag.h"

struct CHBParaByteRange;
struct CHBParaULongRange;

extern const CHBParaByteRange defaultByteRange __asm__("d_09a6ba18");
extern const CHBParaByteRange column1Range __asm__("d_09cdeb90");
extern const CHBParaByteRange column4Range __asm__("d_09cdeb80");
extern const CHBParaByteRange column6Range __asm__("d_09cdeb70");
extern const CHBParaByteRange column9Range __asm__("d_09cdeb60");
extern const CHBParaULongRange defaultLongRange __asm__("d_09a6b9d8");
extern const int tagRange __asm__("d_09a6b9f8");

class CHBParaBool : public CHBParameter {
public:
    CHBParaBool(int value);

    int m_12[2];
};

class CHBParaByte : public CHBParameter {
public:
    CHBParaByte(int value, const CHBParaByteRange &range);

    int m_12[3];
};

class CHBParaULong : public CHBParameter {
public:
    CHBParaULong(int value, const CHBParaULongRange &range);

    int m_12[3];
};

class CHBParaData : public CHBParameter {
public:
    CHBParaData(int maxLength);

    int m_12[6];
};

class CAmFmTunerStationList : public CHBLogFuncPropDynamicArrayOfRecord {
public:
    CAmFmTunerStationList();
    virtual ~CAmFmTunerStationList();
    CHBParameterArray createParameters(unsigned short tag) __asm__("FUN_084edb9c");
};

CHBParameterArray CAmFmTunerStationList::createParameters(unsigned short tag)
{
    int index = indexOfTag(tag);
    CHBParameterArray parameters(m_recordWidth);
    if (index == -1) {
        CHBParaTag *parameter = new CHBParaTag(tag, &tagRange);
        CHBMessageStream stream;
        stream.writeByte(tag >> 8);
        stream.writeByte(tag);
        parameter->readFromStream(&stream, 0);
        parameters.append(parameter);
        parameters.append(new CHBParaByte(0, column1Range));
        parameters.append(new CHBParaBool(0));
        CHBParaString *name = new CHBParaString(CHBString(), 8, 0, 0, 0, '?');
        parameters.append(name);
        parameters.append(new CHBParaByte(0, column4Range));
        parameters.append(new CHBParaULong(0, defaultLongRange));
        parameters.append(new CHBParaByte(0, column6Range));
        parameters.append(new CHBParaTag(0, &tagRange));
        parameters.append(new CHBParaData(8));
        parameters.append(new CHBParaByte(0, column9Range));
        parameters.append(new CHBParaByte(0, defaultByteRange));
        parameters.append(new CHBParaByte(0, defaultByteRange));
    } else {
        parameters = m_records[index].m_parameters;
    }
    return parameters;
}
