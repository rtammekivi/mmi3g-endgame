/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/dms */
/* asmtree-syms: _ZN13CHBBinaryDataC1EP15CHBBinaryBufferi=0x0832c6f0 _ZN12CHBSqlResultC1Ei=0x08323508 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN14CHBSqlJobEventC2EiiRK12CHBSqlResultRK9CHBString=0x08320ed4 _ZN9CHBSqlJobC2EiiP14CHBSqlDatabase=0x08321cc0 strlen=0x0804cc08 _ZN16CHBSqlStringListC1ERKS_=0x0806c508 _ZN16CHBSqlStringListD1Ev=0x0804d4b0 _ZN16CHBSqlStringListD2Ev=0x0804d4b0 _ZN15CHBSqlStatementC1EP14CHBSqlDatabase=0x083239c8 _ZN15CHBSqlStatementD1Ev=0x08323a54 _ZN10CHBSqlTextD1Ev=0x0832ca78 _ZN15CHBSqlValueListD1Ev=0x083288a0 _ZN11CHBSqlValueD1Ev=0x08305d40 _ZN11CHBSqlValueC1ERK15CHBSqlValueList=0x08328f10 _ZN17CHBSqlTransactionC1EP14CHBSqlDatabase=0x08321df4 _ZN17CHBSqlTransactionD1Ev=0x08321e48 _ZN15CHBSqlRecordsetC1Ev=0x083238b8 _ZN15CHBSqlRecordsetD1Ev=0x08323884 _ZN25CHBSqlSerializedRecordsetC1Ev=0x08322004 _ZN25CHBSqlSerializedRecordsetD1Ev=0x08322154 _ZN12CHBSqlSchemaC1Ev=0x08324248 _ZN12CHBSqlSchemaD1Ev=0x0831942c _ZN17CHBSqlCommandListC1ERKS_=0x08309d88 _ZN13CHBSqlIntListC1Ei=0x080728b0 __movstrSI12_i4=0x0804d180 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZTV25CHBSqlSerializedRecordset=0x09488a10 _ZN25CHBSqlSerializedRecordsetC1ERKS_=0x08322710 _ZN25CHBSqlSerializedRecordsetC1ER15CHBSqlRecordsetii=0x083233bc _ZNK25CHBSqlSerializedRecordset9valueTypeEi=0x08322302 _ZNK25CHBSqlSerializedRecordset6isNullEi=0x08322322 _ZNK25CHBSqlSerializedRecordset7toInt64Ei=0x08322418 _ZNK25CHBSqlSerializedRecordset8toStringEi=0x08322494 _ZNK25CHBSqlSerializedRecordset10columnNameEi=0x08322a80 _ZN25CHBSqlSerializedRecordset4nextEv=0x083228d4 _ZN10CHBSqlCellC1Ej=0x08322624 _ZN10CHBSqlCellD1Ev=0x08321fb8 memcpy=0x08049910 memset=0x0804b7cc _Znaj=0x0807e760 _ZdaPv=0x0807e79c _Znwj=0x0807e738 _ZdlPv=0x0807e414 _ZN12CHBBinaryPtrD1Ev=0x083221e0 _ZN12CHBBinaryPtrC1EP15CHBBinaryBuffer=0x0832253c _ZN12CHBBinaryRefC1EP15CHBBinaryBuffer=0x08322db8 _ZN12CHBBinaryRefD1Ev=0x08322df4 _ZN13CHBBinaryDataC1Ev=0x0832c774 _ZN13CHBBinaryDataC1ERKS_=0x0832c758 _ZN13CHBBinaryDataD1Ev=0x0832ca78 _ZN7CHBListIiEC1Ei=0x08322794 _ZN7CHBListIiEC1ERKS0_=0x083226c4 _ZN7CHBListIiE6appendERKi=0x08323008 _ZN7CHBListIiE6resizeEiRKi=0x08322d28 _ZN7CHBListI9CHBStringEC1Ei=0x0806c468 _ZN7CHBListI9CHBStringEC1ERKS1_=0x0806c508 _ZNK7CHBListI9CHBStringEixEi=0x0806c590 _ZN7CHBListI9CHBStringE6appendERKS0_=0x08064d54 _ZN7CHBListI9CHBStringE5clearEv=0x0806e1c4 _ZN7CHBListIjEC1Ei=0x08069378 _ZN7CHBListIjEC1ERKS0_=0x080bbb08 _ZN7CHBListIjEixEi=0x0806baf8 _ZN7CHBListIjE6appendERKj=0x0806bec8 _ZN7CHBListIjE6resizeEiRKj=0x0814b1e0 */
#include "CHBSqlDatabase.h"
#include "CHBSqlSerializedRecordset.h"
#include "CHBTrace.h"

extern "C" void *memcpy(void *to, const void *from, unsigned size);
extern "C" void *memset(void *to, int value, unsigned size);
void *operator new(unsigned size) throw();
void *operator new[](unsigned size) throw();
void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
void hbFatal(int line, const char *file, const char *text) __asm__("FUN_0807eea8");

extern const char sourceFile[] __asm__("s_09488a54");
extern const char unknownType[] __asm__("s_09488a80");
extern const char noSpace[] __asm__("s_09488aa0");
extern const CHBTraceInfo serializeTrace __asm__("d_09cd8bf8");

template <> CHBList<int>::CHBList();
template <> CHBList<int>::CHBList(int capacity);
template <> CHBList<int>::CHBList(const CHBList<int> &other);
template <> void CHBList<int>::append(const int &value);
template <> void CHBList<int>::resize(int n, const int &fill);
template <> CHBList<CHBString>::CHBList(int capacity);
template <> CHBList<CHBString>::CHBList(const CHBList<CHBString> &other);
template <> const CHBString &CHBList<CHBString>::operator[](int i) const;
template <> void CHBList<CHBString>::append(const CHBString &value);
template <> void CHBList<CHBString>::clear();
template <> CHBList<unsigned>::CHBList(int capacity);
template <> CHBList<unsigned>::CHBList(const CHBList<unsigned> &other);
template <> unsigned &CHBList<unsigned>::operator[](int i);
template <> void CHBList<unsigned>::append(const unsigned &value);
template <> void CHBList<unsigned>::resize(int n, const unsigned &fill);

extern "C" unsigned strlen(const char *s);

void readVarint(const unsigned char *data, long long *value) __asm__("FUN_083221fe");
int writeVarint(unsigned char *data, long long value) __asm__("FUN_0832254c");

static inline void readBytes(void *to, const char *&from, const unsigned &size)
{
    memcpy(to, from, size);
    if (__builtin_expect(from != 0, 1))
        from += size;
}

void readVarint(const unsigned char *data, long long *value)
{
    unsigned char c;
    if (((c = data[0]) & 0x80) == 0) {
        *value = c;
        return;
    }
    unsigned x = c & 0x7f;
    if (((c = data[1]) & 0x80) == 0) {
        *value = (x << 7) | c;
        return;
    }
    x = (x << 7) | (c & 0x7f);
    if (((c = data[2]) & 0x80) == 0) {
        *value = (x << 7) | c;
        return;
    }
    x = (x << 7) | (c & 0x7f);
    if (((c = data[3]) & 0x80) == 0) {
        *value = (x << 7) | c;
        return;
    }
    unsigned long long x64 = (x << 7) | (c & 0x7f);
    int n = 4;
    do {
        c = data[n++];
        if (n == 9) {
            x64 = (x64 << 8) | c;
            break;
        }
        x64 = (x64 << 7) | (c & 0x7f);
    } while ((c & 0x80) != 0);
    *value = x64;
}

CHBSqlCell::CHBSqlCell(unsigned size) : m_type(SQL_CELL_NULL), m_data(size ? new char[size] : 0), m_size(0)
{
    if (m_data)
        memset(m_data, 0, size);
}

int CHBSqlCell::toInt() const
{
    if (m_type == SQL_CELL_INTEGER) {
        long long value = 0;
        if (!m_data)
            hbAssertFailed(515, sourceFile);
        else
            memcpy(&value, m_data, sizeof(value));
        return value;
    }
    return 0;
}

long long CHBSqlCell::toInt64() const
{
    long long value = 0;
    if (m_type == SQL_CELL_INTEGER) {
        if (!m_data)
            hbAssertFailed(542, sourceFile);
        else
            memcpy(&value, m_data, sizeof(value));
    }
    return value;
}

const void *CHBSqlCell::toBlob(int *size) const
{
    const void *data = 0;
    if (m_type == SQL_CELL_TEXT || m_type == SQL_CELL_BLOB) {
        data = m_data;
        *size = m_size;
    } else {
        *size = 0;
    }
    return data;
}

void CHBSqlSerializedRecordset::freeCells()
{
    if (m_cells.m_cells) {
        for (unsigned i = 0; i < m_columnCount; i++)
            delete m_cells.m_cells[i];
        delete[] m_cells.m_cells;
        m_cells.m_cells = 0;
    }
}

void CHBSqlSerializedRecordset::allocateCells()
{
    if (m_cells.m_cells) {
        hbAssertFailed(89, sourceFile);
        return;
    }
    if (m_columnCount) {
        m_cells.m_cells = new CHBSqlCell *[m_columnCount];
        for (unsigned i = 0; i < m_columnCount; i++) {
            unsigned size = m_sizes[i];
            m_cells.m_cells[i] = new CHBSqlCell(size);
        }
    }
}

CHBSqlSerializedRecordset::CHBSqlSerializedRecordset(const CHBSqlSerializedRecordset &recordset)
    : m_rowCount(recordset.m_rowCount), m_columnCount(recordset.m_columnCount), m_row(0), m_types(recordset.m_types),
      m_names(recordset.m_names), m_sizes(recordset.m_sizes), m_cells(recordset.m_cells), m_offsets(recordset.m_offsets)
{
}

CHBSqlSerializedRecordset::CHBSqlSerializedRecordset(CHBSqlRecordset &recordset, int first, int last)
    : m_rowCount(0), m_columnCount(0), m_row(0), m_types(recordset.count()), m_names(recordset.count()),
      m_sizes(recordset.count()), m_offsets(last - first + 1)
{
    serialize(recordset, first, last);
}

int CHBSqlSerializedRecordset::valueType(const int column) const
{
    if (m_cells.m_cells)
        return m_cells.m_cells[column]->type();
    return SQL_CELL_NULL;
}

bool CHBSqlSerializedRecordset::isNull(const int column) const
{
    return !m_cells.m_cells || m_cells.m_cells[column]->type() == SQL_CELL_NULL;
}

long long CHBSqlSerializedRecordset::toInt64(int column) const
{
    if (m_cells.m_cells)
        return m_cells.m_cells[column]->toInt64();
    return 0;
}

CHBString CHBSqlSerializedRecordset::toString(int column) const
{
    if (m_cells.m_cells)
        return CHBString(m_cells.m_cells[column]->toText());
    return sqlNoMessage;
}

CHBString CHBSqlSerializedRecordset::columnName(int column) const
{
    if ((unsigned)column >= m_columnCount)
        hbAssertFailed(172, sourceFile);
    return m_names[column];
}

bool CHBSqlSerializedRecordset::next()
{
    if (!m_cells.m_cells)
        allocateCells();
    if (m_row >= m_rowCount)
        return false;
    CHBBinaryPtr buffer = m_cells.m_data.ptr();
    unsigned size = 0;
    const char *data = buffer.get()->data(0, &size);
    if (data) {
        const char *p = data + m_offsets[m_row];
        for (unsigned i = 0; i < m_columnCount; i++) {
            unsigned char head;
            readBytes(&head, p, 1);
            if (m_cells.m_cells && m_cells.m_cells[i]) {
                m_cells.m_cells[i]->m_type = head >> 4;
                switch (m_cells.m_cells[i]->m_type) {
                case SQL_CELL_INTEGER: {
                    unsigned char bytes[9];
                    long long value;
                    readBytes(bytes, p, head & 15);
                    readVarint(bytes, &value);
                    memcpy(m_cells.m_cells[i]->m_data, &value, sizeof(value));
                    break;
                }
                case SQL_CELL_TEXT:
                case SQL_CELL_BLOB: {
                    unsigned length;
                    readBytes(&length, p, 4);
                    m_cells.m_cells[i]->m_size = length;
                    readBytes(m_cells.m_cells[i]->m_data, p, length);
                    break;
                }
                case SQL_CELL_NULL:
                    break;
                default:
                    hbFatal(245, sourceFile, unknownType);
                }
            }
        }
    }
    m_row++;
    return true;
}

static inline int isAnyZero(int a, int b)
{
    return a == 0 || b == 0;
}

void CHBSqlSerializedRecordset::serialize(CHBSqlRecordset &recordset, int first, int last)
{
    CHBTrace trace(&serializeTrace);
    if (first >= 0) {
        if (last >= 0) {
            m_columnCount = last - first + 1;
        } else {
            m_columnCount = 1;
            last = first;
        }
    } else {
        m_columnCount = recordset.count();
        first = 0;
        last = m_columnCount - 1;
    }
    m_rowCount = 0;
    m_types.resize(0, 0);
    m_names.clear();
    m_sizes.resize(0, 0);
    int i;
    for (i = first; i <= last; i++) {
        m_types.append(recordset.columnType(i));
        m_names.append(recordset.columnName(i));
        m_sizes.append(0);
    }
    CHBBinaryRef ref(CHBBinaryBuffer::create(256, 1024));
    CHBBinaryPtr buffer(ref.buffer());
    while (recordset.next()) {
        m_offsets.append(buffer.get()->size());
        m_rowCount++;
        for (i = first; i <= last; i++) {
            unsigned char head = recordset.valueType(i) << 4;
            int size = 0;
            switch (recordset.valueType(i)) {
            case SQL_CELL_INTEGER: {
                unsigned char bytes[9];
                long long value = recordset.toInt64(i);
                size = 8;
                int length = writeVarint(bytes, value);
                head |= length;
                int headWritten = buffer.get()->append(&head, 1);
                int written = buffer.get()->append(bytes, length);
                if (isAnyZero(headWritten, written))
                    trace.info(noSpace);
                break;
            }
            case SQL_CELL_TEXT: {
                const char *text = recordset.toText(i);
                int headWritten = buffer.get()->append(&head, 1);
                size = strlen(text) + 1;
                int sizeWritten = buffer.get()->append(&size, 4);
                int written = buffer.get()->append(text, size);
                if (isAnyZero(headWritten, sizeWritten) || !written)
                    trace.info(noSpace);
                break;
            }
            case SQL_CELL_BLOB: {
                const void *data = recordset.toBlob(i, &size);
                int headWritten = buffer.get()->append(&head, 1);
                int sizeWritten = buffer.get()->append(&size, 4);
                int written = buffer.get()->append(data, size);
                if (isAnyZero(headWritten, sizeWritten) || !written)
                    trace.info(noSpace);
                break;
            }
            case SQL_CELL_NULL:
                if (!buffer.get()->append(&head, 1))
                    trace.info(noSpace);
                break;
            }
            if (m_sizes[i - first] < (unsigned)size)
                m_sizes[i - first] = size;
        }
    }
    m_cells.m_data = buffer;
}
