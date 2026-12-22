/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/dms */
/* asmtree-syms: _ZN13CHBBinaryDataC1EP15CHBBinaryBufferi=0x0832c6f0 _ZN12CHBSqlResultC1Ei=0x08323508 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN14CHBSqlJobEventC2EiiRK12CHBSqlResultRK9CHBString=0x08320ed4 _ZN9CHBSqlJobC2EiiP14CHBSqlDatabase=0x08321cc0 strlen=0x0804cc08 _ZN16CHBSqlStringListC1ERKS_=0x0806c508 _ZN16CHBSqlStringListD1Ev=0x0804d4b0 _ZN16CHBSqlStringListD2Ev=0x0804d4b0 _ZN15CHBSqlStatementC1EP14CHBSqlDatabase=0x083239c8 _ZN15CHBSqlStatementD1Ev=0x08323a54 _ZN10CHBSqlTextD1Ev=0x0832ca78 _ZN15CHBSqlValueListD1Ev=0x083288a0 _ZN11CHBSqlValueD1Ev=0x08305d40 _ZN11CHBSqlValueC1ERK15CHBSqlValueList=0x08328f10 _ZN17CHBSqlTransactionC1EP14CHBSqlDatabase=0x08321df4 _ZN17CHBSqlTransactionD1Ev=0x08321e48 _ZN15CHBSqlRecordsetC1Ev=0x083238b8 _ZN15CHBSqlRecordsetD1Ev=0x08323884 _ZN25CHBSqlSerializedRecordsetC1Ev=0x08322004 _ZN25CHBSqlSerializedRecordsetD1Ev=0x08322154 _ZN12CHBSqlSchemaC1Ev=0x08324248 _ZN12CHBSqlSchemaD1Ev=0x0831942c _ZN17CHBSqlCommandListC1ERKS_=0x08309d88 _ZN13CHBSqlIntListC1Ei=0x080728b0 __movstrSI12_i4=0x0804d180 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZTV25CHBSqlSerializedRecordset=0x09488a10 _ZN25CHBSqlSerializedRecordsetC1ERKS_=0x08322710 _ZN25CHBSqlSerializedRecordsetC1ER15CHBSqlRecordsetii=0x083233bc _ZNK25CHBSqlSerializedRecordset9valueTypeEi=0x08322302 _ZNK25CHBSqlSerializedRecordset6isNullEi=0x08322322 _ZNK25CHBSqlSerializedRecordset7toInt64Ei=0x08322418 _ZNK25CHBSqlSerializedRecordset8toStringEi=0x08322494 _ZNK25CHBSqlSerializedRecordset10columnNameEi=0x08322a80 _ZN25CHBSqlSerializedRecordset4nextEv=0x083228d4 _ZN10CHBSqlCellC1Ej=0x08322624 _ZN10CHBSqlCellD1Ev=0x08321fb8 memcpy=0x08049910 memset=0x0804b7cc _Znaj=0x0807e760 _ZdaPv=0x0807e79c _Znwj=0x0807e738 _ZdlPv=0x0807e414 _ZN12CHBBinaryPtrD1Ev=0x083221e0 _ZN12CHBBinaryPtrC1EP15CHBBinaryBuffer=0x0832253c _ZN12CHBBinaryRefC1EP15CHBBinaryBuffer=0x08322db8 _ZN12CHBBinaryRefD1Ev=0x08322df4 _ZN13CHBBinaryDataC1Ev=0x0832c774 _ZN13CHBBinaryDataC1ERKS_=0x0832c758 _ZN13CHBBinaryDataD1Ev=0x0832ca78 _ZN7CHBListIiEC1Ei=0x08322794 _ZN7CHBListIiEC1ERKS0_=0x083226c4 _ZN7CHBListIiE6appendERKi=0x08323008 _ZN7CHBListIiE6resizeEiRKi=0x08322d28 _ZN7CHBListI9CHBStringEC1Ei=0x0806c468 _ZN7CHBListI9CHBStringEC1ERKS1_=0x0806c508 _ZNK7CHBListI9CHBStringEixEi=0x0806c590 _ZN7CHBListI9CHBStringE6appendERKS0_=0x08064d54 _ZN7CHBListI9CHBStringE5clearEv=0x0806e1c4 _ZN7CHBListIjEC1Ei=0x08069378 _ZN7CHBListIjEC1ERKS0_=0x080bbb08 _ZN7CHBListIjEixEi=0x0806baf8 _ZN7CHBListIjE6appendERKj=0x0806bec8 _ZN7CHBListIjE6resizeEiRKj=0x0814b1e0 _ZN14CHBSqlJobQueryC1EiiP14CHBSqlDatabaseRK9CHBStringRK16CHBSqlStringListRK14CHBSqlRowRange=0x08318be4 _ZN14CHBSqlJobQueryC2EiiP14CHBSqlDatabaseRK9CHBStringRK16CHBSqlStringListRK14CHBSqlRowRange=0x08318c38 _ZTV14CHBSqlJobQuery=0x09487b74 __sdivsi3_i4=0x08048e3c memmove=0x0804929c */
#include "CHBBinaryData.h"
#include "CHBDmsStream.h"
#include "CHBOutputStream.h"
#include "CHBTrace.h"

extern "C" void *memcpy(void *to, const void *from, unsigned size);
extern "C" void *memmove(void *to, const void *from, unsigned size);
extern "C" void *memset(void *to, int value, unsigned size);
void *operator new[](unsigned size) throw();
CHBOutputStream &operator<<(CHBOutputStream &stream, const CHBBinaryData &data) __asm__("FUN_0832c644");
CHBInputStream &operator>>(CHBInputStream &stream, CHBBinaryData &data) __asm__("FUN_0832c850");

extern const char lengthDiffers[] __asm__("s_094897a4");
extern const CHBTraceInfo writeTrace __asm__("d_09cd8c9c");
extern const CHBTraceInfo readTrace __asm__("d_09cd8ca8");

const char *CHBBinaryBuffer::data(unsigned offset, unsigned *left) const
{
    if (offset < m_size && m_data) {
        if (left)
            *left = m_size - offset;
        return m_data + offset;
    }
    if (left)
        *left = 0;
    return 0;
}

bool CHBBinaryBuffer::reserve(int size)
{
    if (size > m_capacity) {
        int capacity = ((size - 1) / m_increment + 1) * m_increment;
        char *data = new char[capacity];
        m_capacity = capacity;
        if (m_size && m_data)
            memcpy(data, m_data, m_size);
        if (m_data)
            delete[] m_data;
        m_data = data;
    }
    return true;
}

bool CHBBinaryBuffer::write(unsigned offset, const void *data, unsigned size)
{
    if (!m_data)
        return false;
    unsigned end = offset + size;
    if (!reserve(end))
        return false;
    int gap = offset - m_size;
    if (gap > 0)
        memset(m_data + m_size, 0, gap);
    if (data)
        memcpy(m_data + offset, data, size);
    if (end > m_size)
        m_size = end;
    return true;
}

bool CHBBinaryBuffer::insert(unsigned offset, const void *data, unsigned size)
{
    if (!m_data)
        return false;
    int count;
    if (offset >= m_size) {
        unsigned end = offset + size;
        count = offset - m_size;
        if (!reserve(end))
            return false;
        __asm__("" : : "r"(size));
        if (count > 0)
            memset(m_data + m_size, 0, count);
        if (data)
            memcpy(m_data + offset, data, size);
        m_size = end;
    } else {
        count = m_size - offset;
        if (!reserve(m_size + size))
            return false;
        memmove(m_data + (offset + size), m_data + offset, count);
        __asm__("" : "+r"(data));
        if (data)
            memcpy(m_data + offset, data, size);
        m_size += size;
    }
    return true;
}

const char *CHBBinaryBuilder::data(unsigned offset, unsigned *left) const
{
    if (m_buffer)
        return m_buffer.get()->data(offset, left);
    if (left)
        *left = 0;
    return 0;
}

CHBBinaryData CHBBinaryBuilder::detach()
{
    return CHBBinaryData(m_buffer.detach(), 0);
}

int CHBBinaryBuilder::create()
{
    if (!m_buffer) {
        m_buffer = CHBBinaryBuffer::create(m_capacity, m_increment);
        if (!m_buffer)
            return 0;
    }
    return 1;
}

int CHBBinaryData::write(CHBDmsOutputStream &stream) const
{
    unsigned size;
    const char *data = m_ptr.get()->data(0, &size);
    int ok = stream.write(size);
    if (ok)
        ok = stream.write(size, data);
    return ok;
}

CHBOutputStream &operator<<(CHBOutputStream &stream, const CHBBinaryData &data)
{
    CHBTrace trace(&writeTrace);
    unsigned size;
    const char *bytes = data.buffer()->data(0, &size);
    stream << size;
    if (size != stream.writeBytes(bytes, size))
        trace.info(lengthDiffers);
    return stream;
}

CHBBinaryData::CHBBinaryData(CHBBinaryBuffer *buffer, int retained) : m_ptr(buffer)
{
    if (!buffer) {
        m_ptr = CHBBinaryPtr(CHBBinaryBuffer::s_empty);
        retain();
    } else if (retained) {
        retain();
    }
}

CHBInputStream &operator>>(CHBInputStream &stream, CHBBinaryData &data)
{
    CHBTrace trace(&readTrace);
    unsigned size;
    stream >> size;
    if (size) {
        CHBBinaryRef ref(CHBBinaryBuffer::create(size, 1));
        CHBBinaryPtr ptr(ref.buffer());
        ptr.get()->reserve(size);
        char *bytes = new char[size];
        if (size != stream.readBytes(bytes, size))
            trace.info(lengthDiffers);
        ptr.get()->insert(0, bytes, size);
        data = ptr;
        delete[] bytes;
    }
    return stream;
}

int CHBBinaryData::read(CHBDmsInputStream &stream)
{
    unsigned size;
    int ok = stream.read(size);
    if (ok) {
        CHBBinaryRef ref(CHBBinaryBuffer::create(size, 1));
        CHBBinaryPtr ptr = CHBBinaryPtr(ref.buffer());
        ptr.get()->reserve(size);
        char *bytes = new char[size];
        ok = stream.read(size, &bytes);
        if (ok) {
            ptr.get()->insert(0, bytes, size);
            *this = ptr;
        }
        delete[] bytes;
    }
    return ok;
}
