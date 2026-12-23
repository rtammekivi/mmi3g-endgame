/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most */
/* asmtree-syms: _ZN9CHBStringD1Ev=0x08077774 _Znwj=0x0807e738 _ZN12CHBParaUByteC1EiPKv=0x0809ca50 _ZN13CHBParaUShortC1EiPKv=0x0809cc98 _ZN13CHBParaStringC1ERK9CHBStringiiiii=0x08c57028 _ZN21CPhonebookNameRecords16createParametersEP20CPhonebookNameRecord=0x090083d8 _ZN21CPhonebookNameRecords20initializeParametersEP20CPhonebookNameRecord=0x090084fc */
#include "CPhonebookNameRecords.h"

void CPhonebookNameRecords::createParameters(CPhonebookNameRecord *record)
{
    if (record) {
        CHBParaUByte *kind = new CHBParaUByte(0, ubyteRange);
        record->m_parameters.append(kind);
        CHBParaUShort *number = new CHBParaUShort(0, ushortRange);
        record->m_parameters.append(number);
        CHBParaString *name = new CHBParaString(CHBString(), 100, 0, 0, 0, 63);
        record->m_parameters.append(name);
        record->m_84.reserve(1);
        record->m_24.reserve(0);
        record->m_getParameters.reserve(4);
        record->m_getParameters.append(number);
        record->m_getParameters.append(kind);
        record->m_getParameters.append(name);
        record->m_statusParameters.reserve(4);
        record->m_statusParameters.append(number);
        record->m_statusParameters.append(kind);
        record->m_statusParameters.append(name);
        record->m_mask.resize(1, 0);
    }
}

void CPhonebookNameRecords::initializeParameters(CPhonebookNameRecord *record)
{
    if (record) {
        record->m_parameters.at(0)->initialize();
        record->m_parameters.at(1)->initialize();
        record->m_parameters.at(2)->initialize();
    }
}
