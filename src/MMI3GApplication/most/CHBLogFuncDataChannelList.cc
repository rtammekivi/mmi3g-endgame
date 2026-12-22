/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most -fno-omit-frame-pointer */
/* asmtree-syms: _Znwj=0x0807e738 _ZN16CHBMessageStreamC1Ev=0x0807dd08 _ZN16CHBMessageStreamD1Ev=0x0807d524 _ZN10CHBParaTagC1EiPKv=0x0809cc98 _ZN11CHBParaBoolC1Ei=0x0809e614 _ZN17CHBParameterArrayC1Ei=0x08099550 _ZN25CHBLogFuncDataChannelList16createParametersEt=0x08c6be28 */
#include "CHBLogFuncDataChannelList.h"
#include "CHBParaTag.h"
#include "CHBValueParameter.h"

extern const int tagRange __asm__("d_09a6b9f8");

class CHBParaBool : public CHBParameter {
public:
    CHBParaBool(int value);

    int m_12[2];
};

CHBParameterArray CHBLogFuncDataChannelList::createParameters(unsigned short tag)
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
        parameters.append(new CHBParaTag(0, &tagRange));
        parameters.append(new CHBParaTag(0, &tagRange));
        parameters.append(new CHBParaBool(0));
        parameters.append(new CHBParaTag(0, &tagRange));
    } else {
        parameters = m_records[index].m_parameters;
    }
    return parameters;
}

int CHBLogFuncDataChannelList::setActive(unsigned short tag, int active)
{
    int result = 0;
    CHBParameter *parameter = this->parameter(tag, 3);
    if (parameter) {
        result = static_cast<CHBValueParameter *>(parameter)->vf38(active);
        m_setSelection.insert(parameter, tag);
    }
    return result;
}
