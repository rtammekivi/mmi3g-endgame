/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most */
/* asmtree-syms: _ZN26CStringRecordArrayPropertyC1Ev=0x0923ae00 _ZN9CHBStringD1Ev=0x08077774 _Znwj=0x0807e738 _ZN12CHBParaUByteC1EiPKv=0x0809ca50 _ZN13CHBParaUShortC1EiPKv=0x0809cc98 _ZN13CHBParaStringC1ERK9CHBStringiiiii=0x08c57028 _ZN35CHBFunctionPropDynamicArrayOfRecordC2Ev=0x080ab738 _ZTV26CStringRecordArrayProperty=0x099eefac */
#include "CStringRecordArrayProperty.h"

CStringRecordArrayProperty::CStringRecordArrayProperty()
    : m_kind(0, ubyteRange), m_number(0, ushortRange), m_reserved(0, ushortRange), m_name(CHBString(), 100, 0, 0, 0, 63)
{
    m_4 = 1;
    m_repliesToSender = 1;
    m_8 = 0;
    m_functionId = 147;
    m_supported = 8896;
}

void CStringRecordArrayProperty::createParameters(CHBFunctionRecord *record)
{
    if (record) {
        CHBParaUByte *kind = new CHBParaUByte(0, ubyteRange);
        record->m_parameters.append(kind);
        CHBParaUShort *number = new CHBParaUShort(0, ushortRange);
        record->m_parameters.append(number);
        CHBParaString *name = new CHBParaString(CHBString(), 100, 0, 0, 0, 63);
        record->m_parameters.append(name);
        record->m_statusParameters.append(number);
        record->m_statusParameters.append(kind);
        record->m_statusParameters.append(name);
    }
}
