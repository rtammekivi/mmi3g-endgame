/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN13CHBByteReaderC1ERK12CMostPayload=0x08df0cd0 _ZN13CHBByteReaderD1Ev=0x08df0cec _ZN21CNavLISelectionOptionC1Ev=0x08e3b674 _ZN21CNavLISelectionOptionD1Ev=0x08e3b6a0 _ZNK7CHBListI21CNavLISelectionOptionEixEi=0x08e3b4b0 _ZN7CHBListI21CNavLISelectionOptionE6appendERKS0_=0x081e3bfc */
#include "navStreamRecords.h"

extern template struct CHBList<CNavLISelectionOption>;

extern const char sourceFile[] __asm__("s_09869dc8");
extern const char readCaller[] __asm__("s_09869de8");
extern const char writeCaller[] __asm__("s_09869e14");

void reportFatal(int line, const char *file) __asm__("FUN_08084cfc");
void clearOptions(CHBList<CNavLISelectionOption> *options) __asm__("FUN_081e3a54");

bool CNavLISelectionOptionVector::readFromStream(const CMostPayload &payload)
{
    bool ok = true;
    int size = 0;
    clearOptions(&m_options);
    CHBByteReader reader(payload);
    reader.readCount(size);
    if (size >= 0) {
        if (size > MAXIMUM)
            size = MAXIMUM;
        CNavLISelectionOption option;
        for (int i = 0; i < size && ok; i++) {
            ok = option.readFromStream(payload);
            if (ok)
                m_options.append(option);
        }
        dump(readCaller);
    }
    return ok;
}

bool CNavLISelectionOptionVector::write(CNavDataBuffer &buffer) const
{
    bool ok = true;
    unsigned size = m_options.count();
    if (size >= MAXIMUM)
        reportFatal(107, sourceFile);
    if (size < MAXIMUM) {
        if (static_cast<int>(size) > 0) {
            buffer.writeCount(size);
            for (int i = 0; i < static_cast<int>(size); i++) {
                int type = m_options[i].type();
                int isValid = m_options[i].isValid();
                int isMandatory = m_options[i].isMandatory();
                buffer.writeShort(type);
                buffer.writeByte(isValid);
                buffer.writeByte(isMandatory);
            }
        }
        if (size == 0)
            buffer.writeCount(0);
    } else {
        buffer.writeCount(0);
        ok = false;
    }
    dump(writeCaller);
    return ok;
}

bool CNavLISelectionOption::write(CNavDataBuffer &buffer) const
{
    int type = m_type;
    unsigned char isValid = m_isValid;
    unsigned char isMandatory = m_isMandatory;
    buffer.writeShort(type);
    buffer.writeByte(isValid);
    buffer.writeByte(isMandatory);
    return true;
}
