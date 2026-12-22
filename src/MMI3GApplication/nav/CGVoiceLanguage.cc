/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav -DCHBSTRING_ITERATOR_BRANCH_COMPARE */
/* asmtree-syms: _ZN13CHBBinaryDataC1EP15CHBBinaryBufferi=0x0832c6f0 _ZN12CHBSqlResultC1Ei=0x08323508 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN14CHBSqlJobEventC2EiiRK12CHBSqlResultRK9CHBString=0x08320ed4 _ZN9CHBSqlJobC2EiiP14CHBSqlDatabase=0x08321cc0 strlen=0x0804cc08 _ZN16CHBSqlStringListC1ERKS_=0x0806c508 _ZN16CHBSqlStringListD1Ev=0x0804d4b0 _ZN16CHBSqlStringListD2Ev=0x0804d4b0 _ZN15CHBSqlStatementC1EP14CHBSqlDatabase=0x083239c8 _ZN15CHBSqlStatementD1Ev=0x08323a54 _ZN10CHBSqlTextD1Ev=0x0832ca78 _ZN15CHBSqlValueListD1Ev=0x083288a0 _ZN11CHBSqlValueD1Ev=0x08305d40 _ZN11CHBSqlValueC1ERK15CHBSqlValueList=0x08328f10 _ZN17CHBSqlTransactionC1EP14CHBSqlDatabase=0x08321df4 _ZN17CHBSqlTransactionD1Ev=0x08321e48 _ZN15CHBSqlRecordsetC1Ev=0x083238b8 _ZN15CHBSqlRecordsetD1Ev=0x08323884 _ZN25CHBSqlSerializedRecordsetC1Ev=0x08322004 _ZN25CHBSqlSerializedRecordsetD1Ev=0x08322154 _ZN12CHBSqlSchemaC1Ev=0x08324248 _ZN12CHBSqlSchemaD1Ev=0x0831942c _ZN17CHBSqlCommandListC1ERKS_=0x08309d88 _ZN13CHBSqlIntListC1Ei=0x080728b0 __movstrSI12_i4=0x0804d180 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZTV25CHBSqlSerializedRecordset=0x09488a10 _ZN25CHBSqlSerializedRecordsetC1ERKS_=0x08322710 _ZN25CHBSqlSerializedRecordsetC1ER15CHBSqlRecordsetii=0x083233bc _ZNK25CHBSqlSerializedRecordset9valueTypeEi=0x08322302 _ZNK25CHBSqlSerializedRecordset6isNullEi=0x08322322 _ZNK25CHBSqlSerializedRecordset7toInt64Ei=0x08322418 _ZNK25CHBSqlSerializedRecordset8toStringEi=0x08322494 _ZNK25CHBSqlSerializedRecordset10columnNameEi=0x08322a80 _ZN25CHBSqlSerializedRecordset4nextEv=0x083228d4 _ZN10CHBSqlCellC1Ej=0x08322624 _ZN10CHBSqlCellD1Ev=0x08321fb8 memcpy=0x08049910 memset=0x0804b7cc _Znaj=0x0807e760 _ZdaPv=0x0807e79c _Znwj=0x0807e738 _ZdlPv=0x0807e414 _ZN12CHBBinaryPtrD1Ev=0x083221e0 _ZN12CHBBinaryPtrC1EP15CHBBinaryBuffer=0x0832253c _ZN12CHBBinaryRefC1EP15CHBBinaryBuffer=0x08322db8 _ZN12CHBBinaryRefD1Ev=0x08322df4 _ZN13CHBBinaryDataC1Ev=0x0832c774 _ZN13CHBBinaryDataC1ERKS_=0x0832c758 _ZN13CHBBinaryDataD1Ev=0x0832ca78 _ZN7CHBListIiEC1Ei=0x08322794 _ZN7CHBListIiEC1ERKS0_=0x083226c4 _ZN7CHBListIiE6appendERKi=0x08323008 _ZN7CHBListIiE6resizeEiRKi=0x08322d28 _ZN7CHBListI9CHBStringEC1Ei=0x0806c468 _ZN7CHBListI9CHBStringEC1ERKS1_=0x0806c508 _ZNK7CHBListI9CHBStringEixEi=0x0806c590 _ZN7CHBListI9CHBStringE6appendERKS0_=0x08064d54 _ZN7CHBListI9CHBStringE5clearEv=0x0806e1c4 _ZN7CHBListIjEC1Ei=0x08069378 _ZN7CHBListIjEC1ERKS0_=0x080bbb08 _ZN7CHBListIjEixEi=0x0806baf8 _ZN7CHBListIjE6appendERKj=0x0806bec8 _ZN7CHBListIjE6resizeEiRKj=0x0814b1e0 _ZN14CHBSqlJobQueryC1EiiP14CHBSqlDatabaseRK9CHBStringRK16CHBSqlStringListRK14CHBSqlRowRange=0x08318be4 _ZN14CHBSqlJobQueryC2EiiP14CHBSqlDatabaseRK9CHBStringRK16CHBSqlStringListRK14CHBSqlRowRange=0x08318c38 _ZTV14CHBSqlJobQuery=0x09487b74 __sdivsi3_i4=0x08048e3c __udivsi3_i4=0x0804a33c __udivdi3_i4=0x0804c428 memmove=0x0804929c _ZN14CGLanguageCodeC1Ev=0x0833a654 _ZN14CGLanguageCodeC1Ehht=0x0833a672 _ZN14CGVoiceSpeakerC1EhRK9CHBString=0x0833a720 */
#include "CHBList.h"
#include "CHBString.h"

extern const char codeFormat[] __asm__("s_0948b95c");
extern const char man[] __asm__("s_0948b964");
extern const char female[] __asm__("s_0948b96c");
extern const char male[] __asm__("s_0948b974");
extern const char speakerFormat[] __asm__("s_0948b97c");
extern const char languageFormat[] __asm__("s_0948b9a8");
extern const char separator[] __asm__("s_0948b9b4");

class CGLanguageCode {
public:
    CGLanguageCode();
    CGLanguageCode(unsigned char first, unsigned char second, unsigned short variant);
    CHBString toString() const __asm__("FUN_0833a68c");

private:
    unsigned char m_first;
    unsigned char m_second;
    unsigned short m_variant;
};

class CGVoiceSpeaker {
public:
    CGVoiceSpeaker(unsigned char id, const CHBString &name);
    CHBString toString() const __asm__("FUN_0833a7c0");

private:
    unsigned char m_id;
    CHBString m_name;
    int m_isFemale;
};

template <> const CGVoiceSpeaker &CHBList<CGVoiceSpeaker>::operator[](int i) const __asm__("FUN_0833a8f0");

class CGVoiceLanguage {
public:
    CHBString toString() const __asm__("FUN_0833a928");

private:
    CGLanguageCode m_code;
    CHBString m_name;
    CHBList<CGVoiceSpeaker> m_speakers;
};

CGLanguageCode::CGLanguageCode() : m_first(0), m_second(0), m_variant(0)
{
}

CGLanguageCode::CGLanguageCode(unsigned char first, unsigned char second, unsigned short variant)
    : m_first(first), m_second(second), m_variant(variant)
{
}

CHBString CGLanguageCode::toString() const
{
    CHBString text;
    text.format(codeFormat, m_first, m_second, m_variant);
    return text;
}

CGVoiceSpeaker::CGVoiceSpeaker(unsigned char id, const CHBString &name) : m_id(id)
{
    CHBStringIterator at;
    at = name.find(CHBString(man));
    if (at != name.end())
        m_isFemale = 0;
    else
        m_isFemale = 1;
    m_name = name;
}

CHBString CGVoiceSpeaker::toString() const
{
    CHBString text;
    text.format(speakerFormat, m_id, m_name.c_str(), m_isFemale ? female : male);
    return text;
}

CHBString CGVoiceLanguage::toString() const
{
    CHBString text;
    text.format(languageFormat, m_name.c_str(), m_code.toString().c_str());
    for (int i = 0; i < m_speakers.m_count; i++) {
        text.append(CHBString(separator));
        text.append(m_speakers[i].toString());
    }
    return text;
}
