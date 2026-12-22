/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/dms */
/* asmtree-syms: _ZN13CHBBinaryDataC1EP15CHBBinaryBufferi=0x0832c6f0 _ZN12CHBSqlResultC1Ei=0x08323508 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN14CHBSqlJobEventC2EiiRK12CHBSqlResultRK9CHBString=0x08320ed4 _ZN9CHBSqlJobC2EiiP14CHBSqlDatabase=0x08321cc0 strlen=0x0804cc08 _ZN16CHBSqlStringListC1ERKS_=0x0806c508 _ZN16CHBSqlStringListD1Ev=0x0804d4b0 _ZN16CHBSqlStringListD2Ev=0x0804d4b0 _ZN15CHBSqlStatementC1EP14CHBSqlDatabase=0x083239c8 _ZN15CHBSqlStatementD1Ev=0x08323a54 _ZN10CHBSqlTextD1Ev=0x0832ca78 _ZN15CHBSqlValueListD1Ev=0x083288a0 _ZN11CHBSqlValueD1Ev=0x08305d40 _ZN11CHBSqlValueC1ERK15CHBSqlValueList=0x08328f10 _ZN17CHBSqlTransactionC1EP14CHBSqlDatabase=0x08321df4 _ZN17CHBSqlTransactionD1Ev=0x08321e48 _ZN15CHBSqlRecordsetC1Ev=0x083238b8 _ZN15CHBSqlRecordsetD1Ev=0x08323884 _ZN25CHBSqlSerializedRecordsetC1Ev=0x08322004 _ZN25CHBSqlSerializedRecordsetD1Ev=0x08322154 _ZN12CHBSqlSchemaC1Ev=0x08324248 _ZN12CHBSqlSchemaD1Ev=0x0831942c _ZN17CHBSqlCommandListC1ERKS_=0x08309d88 _ZN13CHBSqlIntListC1Ei=0x080728b0 __movstrSI12_i4=0x0804d180 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZTV25CHBSqlSerializedRecordset=0x09488a10 _ZN25CHBSqlSerializedRecordsetC1ERKS_=0x08322710 _ZN25CHBSqlSerializedRecordsetC1ER15CHBSqlRecordsetii=0x083233bc _ZNK25CHBSqlSerializedRecordset9valueTypeEi=0x08322302 _ZNK25CHBSqlSerializedRecordset6isNullEi=0x08322322 _ZNK25CHBSqlSerializedRecordset7toInt64Ei=0x08322418 _ZNK25CHBSqlSerializedRecordset8toStringEi=0x08322494 _ZNK25CHBSqlSerializedRecordset10columnNameEi=0x08322a80 _ZN25CHBSqlSerializedRecordset4nextEv=0x083228d4 _ZN10CHBSqlCellC1Ej=0x08322624 _ZN10CHBSqlCellD1Ev=0x08321fb8 memcpy=0x08049910 memset=0x0804b7cc _Znaj=0x0807e760 _ZdaPv=0x0807e79c _Znwj=0x0807e738 _ZdlPv=0x0807e414 _ZN12CHBBinaryPtrD1Ev=0x083221e0 _ZN12CHBBinaryPtrC1EP15CHBBinaryBuffer=0x0832253c _ZN12CHBBinaryRefC1EP15CHBBinaryBuffer=0x08322db8 _ZN12CHBBinaryRefD1Ev=0x08322df4 _ZN13CHBBinaryDataC1Ev=0x0832c774 _ZN13CHBBinaryDataC1ERKS_=0x0832c758 _ZN13CHBBinaryDataD1Ev=0x0832ca78 _ZN7CHBListIiEC1Ei=0x08322794 _ZN7CHBListIiEC1ERKS0_=0x083226c4 _ZN7CHBListIiE6appendERKi=0x08323008 _ZN7CHBListIiE6resizeEiRKi=0x08322d28 _ZN7CHBListI9CHBStringEC1Ei=0x0806c468 _ZN7CHBListI9CHBStringEC1ERKS1_=0x0806c508 _ZNK7CHBListI9CHBStringEixEi=0x0806c590 _ZN7CHBListI9CHBStringE6appendERKS0_=0x08064d54 _ZN7CHBListI9CHBStringE5clearEv=0x0806e1c4 _ZN7CHBListIjEC1Ei=0x08069378 _ZN7CHBListIjEC1ERKS0_=0x080bbb08 _ZN7CHBListIjEixEi=0x0806baf8 _ZN7CHBListIjE6appendERKj=0x0806bec8 _ZN7CHBListIjE6resizeEiRKj=0x0814b1e0 _ZN14CHBSqlJobQueryC1EiiP14CHBSqlDatabaseRK9CHBStringRK16CHBSqlStringListRK14CHBSqlRowRange=0x08318be4 _ZN14CHBSqlJobQueryC2EiiP14CHBSqlDatabaseRK9CHBStringRK16CHBSqlStringListRK14CHBSqlRowRange=0x08318c38 _ZTV14CHBSqlJobQuery=0x09487b74 __sdivsi3_i4=0x08048e3c memmove=0x0804929c _ZN16CHBDmsBaseStream4readERc=0x0832b6a8 */
#include "CHBDmsBaseStream.h"
#include "CHBList.h"

extern "C" void *memcpy(void *to, const void *from, unsigned size);
extern "C" unsigned strlen(const char *text);
void *operator new[](unsigned size) throw();
void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

extern const char sourceFile[] __asm__("s_09489760");

static inline int isAnyZero(const void *a, const void *b)
{
    return a == 0 || b == 0;
}

template <> void hbListCopy(char *dst, const char *src, int n) __asm__("FUN_0832b538");
template <> void hbListCopy(char *dst, const char *src, int n)
{
    if (isAnyZero(dst, src) || n < 0)
        hbAssertFailed(89, sourceFile);
    else if (n > 0)
        memcpy(dst, src, n);
}

int CHBDmsBaseStream::read(int size, char **data)
{
    if (m_position + size > m_size)
        return 0;
    const char *from = m_builder.data(m_position, 0);
    for (int i = 0; i < size; i++)
        (*data)[i] = from[i];
    m_position += size;
    return 1;
}

int CHBDmsBaseStream::write(unsigned char value)
{
    m_builder.reserve(m_size + 1);
    m_builder.append(&value, 1);
    m_size++;
    return 1;
}

int CHBDmsBaseStream::write(float value)
{
    return write(sizeof(value), &value);
}

int CHBDmsBaseStream::write(double value)
{
    return write(sizeof(value), &value);
}

int CHBDmsBaseStream::write(int size, const void *data)
{
    m_builder.reserve(m_size + size);
    m_builder.append(data, size);
    m_size += size;
    return 1;
}

int CHBDmsBaseStream::write(const CHBString &value)
{
    const char *text = value.c_str();
    int length = strlen(text);
    for (int i = 0; i < length; i++) {
        int ok = write((unsigned char)text[i]);
        if (!ok)
            return ok;
    }
    return write((char)0);
}

int CHBDmsBaseStream::writeObject(const CHBDmsStreamable *object)
{
    if (object) {
        int ok = 0;
        if (write((unsigned char)1)) {
            if (writeStreamable(this, object))
                ok = 1;
        }
        return ok;
    }
    return write((unsigned char)0);
}

int CHBDmsBaseStream::peek(char &value, int &position) const
{
    if (position + 1 > m_size)
        return 0;
    value = m_builder.data(0, 0)[position++];
    return 1;
}

int CHBDmsBaseStream::peek(short &value, int &position) const
{
    if (position + 2 > m_size)
        return 0;
    const char *data = m_builder.data(0, 0);
    value = (unsigned char)data[position++];
    value = value << 8 | (unsigned char)data[position++];
    return 1;
}

int CHBDmsBaseStream::stringLength(int &length, int isWide) const
{
    int ok = 1;
    if (isWide) {
        short value;
        int position = m_position;
        int count = 0;
        do {
            if (!peek(value, position)) {
                ok = 0;
                length = count;
                break;
            }
            if (!value) {
                length = count;
                break;
            }
        } while (++count <= 32000);
    } else {
        char value = 0;
        int position = m_position;
        int count = 0;
        do {
            if (!peek(value, position)) {
                ok = 0;
                length = count;
                break;
            }
            if (!value) {
                length = count;
                break;
            }
        } while (++count <= 32000);
    }
    return ok;
}

int CHBDmsBaseStream::readString(CHBString &value, int length)
{
    char *text = 0;
    char c = 0;
    int ok = 1;
    int size = length;
    if (size == -1)
        ok = stringLength(size, 0);
    text = new char[size + 1];
    *text = 0;
    int i;
    for (i = 0; i <= size; i++) {
        if (!read(c)) {
            i++;
            break;
        }
        text[i] = c;
        if (!c) {
            i++;
            break;
        }
        if (i >= size)
            break;
    }
    char *last = text + i - 1;
    if (*last) {
        *last = 0;
        ok = 0;
    }
    value = text;
    delete[] text;
    return ok;
}

template <> void CHBList<char>::insert(int index, int n, const char *values) __asm__("FUN_0832be38");
template void CHBList<char>::insert(int index, int n, const char *values);
