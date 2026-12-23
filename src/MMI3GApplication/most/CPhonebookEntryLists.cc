/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most */
/* asmtree-syms: _Znwj=0x0807e738 _ZN17CHBParameterArrayC1Ei=0x08099550 _ZN16CHBMessageStreamC1Ev=0x0807dd08 _ZN16CHBMessageStreamD1Ev=0x0807d524 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN12CHBParaUInt8C1EiRK13CHBUInt8Range=0x0809ca50 _ZN13CHBParaUInt16C1EiRK14CHBUInt16Range=0x0809cc98 _ZN13CHBParaStringC1ERK9CHBStringjiPFS0_PKciEPFiS2_PcicEc=0x08c57028 _ZN22CPhonebookEntryList40016createParametersEt=0x0900ad10 _ZN22CPhonebookEntryList41016createParametersEt=0x0900aaf8 _ZN22CPhonebookEntryList42016createParametersEt=0x0900a8e0 _ZN22CPhonebookEntryList43016createParametersEt=0x0900a6c8 _ZN22CPhonebookEntryList50016createParametersEt=0x0900a454 _ZN22CPhonebookEntryList60016createParametersEt=0x0900a1e0 _ZN22CPhonebookEntryList70016createParametersEt=0x0900a024 _ZN22CPhonebookEntryList7008setEntryEyit=0x0900bba0 _ZN22CPhonebookEntryList70011setCategoryEyih=0x0900bb38 */
#include "CPhonebookEntryLists.h"
#include "CHBParaString.h"
#include "CHBParaTypes.h"
#include "CHBValueParameter.h"

extern const char emptyText[] __asm__("s_099781c0");

CHBParameterArray CPhonebookEntryList400::createParameters(unsigned short tag)
{
    CHBParameterArray parameters(m_232);
    CHBParaUInt16 *parameter = new CHBParaUInt16(tag, uint16Range);
    CHBMessageStream stream;
    stream.writeByte(tag >> 8);
    stream.writeByte(tag);
    parameter->readFromStream(&stream, 0);
    parameters.append(parameter);
    CHBParaString *name = new CHBParaString(CHBString(emptyText), 50, 0, 0, 0, '?');
    name->setValueString(CHBString(emptyText));
    parameters.append(name);
    CHBParaString *number = new CHBParaString(CHBString(emptyText), 40, 0, 0, 0, '?');
    number->setValueString(CHBString(emptyText));
    parameters.append(number);
    return parameters;
}

CHBParameterArray CPhonebookEntryList410::createParameters(unsigned short tag)
{
    CHBParameterArray parameters(m_232);
    CHBParaUInt16 *parameter = new CHBParaUInt16(tag, uint16Range);
    CHBMessageStream stream;
    stream.writeByte(tag >> 8);
    stream.writeByte(tag);
    parameter->readFromStream(&stream, 0);
    parameters.append(parameter);
    CHBParaString *name = new CHBParaString(CHBString(emptyText), 50, 0, 0, 0, '?');
    name->setValueString(CHBString(emptyText));
    parameters.append(name);
    CHBParaString *number = new CHBParaString(CHBString(emptyText), 40, 0, 0, 0, '?');
    number->setValueString(CHBString(emptyText));
    parameters.append(number);
    CHBParaString *date = new CHBParaString(CHBString(emptyText), 8, 0, 0, 0, '?');
    date->setValueString(CHBString(emptyText));
    parameters.append(date);
    CHBParaString *time = new CHBParaString(CHBString(emptyText), 6, 0, 0, 0, '?');
    time->setValueString(CHBString(emptyText));
    parameters.append(time);
    return parameters;
}

CHBParameterArray CPhonebookEntryList420::createParameters(unsigned short tag)
{
    CHBParameterArray parameters(m_232);
    CHBParaUInt16 *parameter = new CHBParaUInt16(tag, uint16Range);
    CHBMessageStream stream;
    stream.writeByte(tag >> 8);
    stream.writeByte(tag);
    parameter->readFromStream(&stream, 0);
    parameters.append(parameter);
    CHBParaString *name = new CHBParaString(CHBString(emptyText), 50, 0, 0, 0, '?');
    name->setValueString(CHBString(emptyText));
    parameters.append(name);
    CHBParaString *number = new CHBParaString(CHBString(emptyText), 40, 0, 0, 0, '?');
    number->setValueString(CHBString(emptyText));
    parameters.append(number);
    CHBParaString *date = new CHBParaString(CHBString(emptyText), 8, 0, 0, 0, '?');
    date->setValueString(CHBString(emptyText));
    parameters.append(date);
    CHBParaString *time = new CHBParaString(CHBString(emptyText), 6, 0, 0, 0, '?');
    time->setValueString(CHBString(emptyText));
    parameters.append(time);
    return parameters;
}

CHBParameterArray CPhonebookEntryList430::createParameters(unsigned short tag)
{
    CHBParameterArray parameters(m_232);
    CHBParaUInt16 *parameter = new CHBParaUInt16(tag, uint16Range);
    CHBMessageStream stream;
    stream.writeByte(tag >> 8);
    stream.writeByte(tag);
    parameter->readFromStream(&stream, 0);
    parameters.append(parameter);
    CHBParaString *name = new CHBParaString(CHBString(emptyText), 50, 0, 0, 0, '?');
    name->setValueString(CHBString(emptyText));
    parameters.append(name);
    CHBParaString *number = new CHBParaString(CHBString(emptyText), 40, 0, 0, 0, '?');
    number->setValueString(CHBString(emptyText));
    parameters.append(number);
    CHBParaString *date = new CHBParaString(CHBString(emptyText), 8, 0, 0, 0, '?');
    date->setValueString(CHBString(emptyText));
    parameters.append(date);
    CHBParaString *time = new CHBParaString(CHBString(emptyText), 6, 0, 0, 0, '?');
    time->setValueString(CHBString(emptyText));
    parameters.append(time);
    return parameters;
}

CHBParameterArray CPhonebookEntryList500::createParameters(unsigned short tag)
{
    CHBParameterArray parameters(m_232);
    CHBParaUInt16 *parameter = new CHBParaUInt16(tag, uint16Range);
    CHBMessageStream stream;
    stream.writeByte(tag >> 8);
    stream.writeByte(tag);
    parameter->readFromStream(&stream, 0);
    parameters.append(parameter);
    CHBParaString *text1 = new CHBParaString(CHBString(emptyText), 50, 0, 0, 0, '?');
    text1->setValueString(CHBString(emptyText));
    parameters.append(text1);
    CHBParaString *text2 = new CHBParaString(CHBString(emptyText), 40, 0, 0, 0, '?');
    text2->setValueString(CHBString(emptyText));
    parameters.append(text2);
    CHBParaString *text3 = new CHBParaString(CHBString(emptyText), 40, 0, 0, 0, '?');
    text3->setValueString(CHBString(emptyText));
    parameters.append(text3);
    CHBParaString *text4 = new CHBParaString(CHBString(emptyText), 40, 0, 0, 0, '?');
    text4->setValueString(CHBString(emptyText));
    parameters.append(text4);
    CHBParaString *text5 = new CHBParaString(CHBString(emptyText), 40, 0, 0, 0, '?');
    text5->setValueString(CHBString(emptyText));
    parameters.append(text5);
    return parameters;
}

CHBParameterArray CPhonebookEntryList600::createParameters(unsigned short tag)
{
    CHBParameterArray parameters(m_232);
    CHBParaUInt16 *parameter = new CHBParaUInt16(tag, uint16Range);
    CHBMessageStream stream;
    stream.writeByte(tag >> 8);
    stream.writeByte(tag);
    parameter->readFromStream(&stream, 0);
    parameters.append(parameter);
    CHBParaString *text1 = new CHBParaString(CHBString(emptyText), 24, 0, 0, 0, '?');
    text1->setValueString(CHBString(emptyText));
    parameters.append(text1);
    CHBParaString *text2 = new CHBParaString(CHBString(emptyText), 24, 0, 0, 0, '?');
    text2->setValueString(CHBString(emptyText));
    parameters.append(text2);
    CHBParaString *text3 = new CHBParaString(CHBString(emptyText), 24, 0, 0, 0, '?');
    text3->setValueString(CHBString(emptyText));
    parameters.append(text3);
    CHBParaString *text4 = new CHBParaString(CHBString(emptyText), 8, 0, 0, 0, '?');
    text4->setValueString(CHBString(emptyText));
    parameters.append(text4);
    CHBParaString *text5 = new CHBParaString(CHBString(emptyText), 4, 0, 0, 0, '?');
    text5->setValueString(CHBString(emptyText));
    parameters.append(text5);
    return parameters;
}

CHBParameterArray CPhonebookEntryList700::createParameters(unsigned short tag)
{
    CHBParameterArray parameters(m_232);
    CHBParaUInt16 *parameter = new CHBParaUInt16(tag, uint16Range);
    CHBMessageStream stream;
    stream.writeByte(tag >> 8);
    stream.writeByte(tag);
    parameter->readFromStream(&stream, 0);
    parameters.append(parameter);
    CHBParaString *name = new CHBParaString(CHBString(emptyText), 50, 0, 0, 0, '?');
    name->setValueString(CHBString(emptyText));
    parameters.append(name);
    CHBParaString *number = new CHBParaString(CHBString(emptyText), 40, 0, 0, 0, '?');
    number->setValueString(CHBString(emptyText));
    parameters.append(number);
    parameters.append(new CHBParaUInt16(0, uint16Range));
    parameters.append(new CHBParaUInt8(0, uint8Range));
    return parameters;
}

int CPhonebookEntryList700::setEntry(unsigned long long requestId, int index, unsigned short entry)
{
    int changed = 0;
    unsigned short tag;
    CHBParameter *parameter = insertedTag(requestId, index, 3, tag);
    if (parameter) {
        changed = static_cast<CHBValueParameter *>(parameter)->vf44(entry);
        m_selected.insert(parameter, tag);
    }
    return changed;
}

int CPhonebookEntryList700::setCategory(unsigned long long requestId, int index, unsigned char category)
{
    int changed = 0;
    unsigned short tag;
    CHBParameter *parameter = insertedTag(requestId, index, 4, tag);
    if (parameter) {
        changed = static_cast<CHBValueParameter *>(parameter)->vf40(category);
        m_selected.insert(parameter, tag);
    }
    return changed;
}
