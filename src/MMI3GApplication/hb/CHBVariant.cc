/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: memcpy=0x08049910 strlen=0x0804cc08 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN10CHBVariantC1ERK14CHBVariantList=0x08328f10 _ZN10CHBVariantD1Ev=0x08305d40 _ZN14CHBVariantListD1Ev=0x083288a0 _ZN14CHBVariantListC1Ev=0x08328944 _ZN14CHBVariantListC1EPvi=0x083288c0 _ZN14CHBVariantTextD1Ev=0x0832ca78 _ZN14CHBVariantTextC1EPvi=0x0832c6f0 _ZN14CHBVariantTextC1Ev=0x0832c774 _ZNK7CHBListI10CHBVariantEixEi=0x083280c8 _Znwj=0x0807e738 _ZdlPv=0x0807e414 atomic_add=0x0804992c atomic_sub_value=0x0804aac8 _ZN21CHBVariantListBuilderC1Eii=0x08334270 _ZN21CHBVariantListBuilderD1Ev=0x083341c8 _ZN7CHBListI9CHBStringE6appendERKS0_=0x08064d54 _ZN7CHBListIiE6appendERKi=0x08116270 */
#include "CHBString.h"
#include "CHBList.h"

extern "C" void *memcpy(void *dst, const void *src, unsigned n);
extern "C" unsigned strlen(const char *s);

extern const char formatData[] __asm__("d_09489cca");
extern const char *stringSeparator __asm__("d_09a3351c");
extern const char *blockSeparator __asm__("d_09a33520");

struct CHBVariantBool {
    CHBVariantBool(int value) : m_value(value) {}
    CHBVariantBool(const CHBVariantBool &other);

    int m_value;
};

enum {
    VARIANT_NONE = 0,
    VARIANT_BOOL = 1,
    VARIANT_CHAR = 2,
    VARIANT_INT = 3,
    VARIANT_UINT = 4,
    VARIANT_DOUBLE = 5,
    VARIANT_FLOAT = 6,
    VARIANT_7 = 7,
    VARIANT_CSTRING = 8,
    VARIANT_STRING = 9,
    VARIANT_OBJECT = 11,
    VARIANT_LIST = 12,
    VARIANT_MAP = 13,
    VARIANT_TABLE = 14,
    VARIANT_BLOCK = 17
};

class CHBVariant;

void *operator new(unsigned size) throw();
void operator delete(void *p);
extern "C" void atomic_add(volatile unsigned *loc, unsigned incr);
extern "C" unsigned atomic_sub_value(volatile unsigned *loc, unsigned decr);

class CHBVariantText {
public:
    CHBVariantText();
    CHBVariantText(void *p, int retain);
    ~CHBVariantText();
    const char *data(int offset, int flags) __asm__("FUN_0832c590");
    int size() const __asm__("FUN_0832c550");

private:
    void *m_p;
};

struct CHBVariantObject {
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void retain();
    virtual void release();
};

struct CHBVariantBlock {
    volatile unsigned m_ref;
    void *m_data;

    int deref() { return atomic_sub_value(&m_ref, 1) != 1; }
};

void hbTextRetain(void *p) __asm__("FUN_0832c090");
void hbTextRelease(void *p) __asm__("FUN_0832c0a8");
void hbListRetain(void *p) __asm__("FUN_08327f50");
void hbListRelease(void *p) __asm__("FUN_08327f64");
void hbMapRetain(void *p) __asm__("FUN_08327264");
void hbMapRelease(void *p) __asm__("FUN_08327314");
void hbTableRetain(void *p) __asm__("FUN_083337d4");
void hbTableRelease(void *p) __asm__("FUN_083337e8");
int hbParseInt64(const char *text, int size, void *value) __asm__("FUN_08331b24");

class CHBVariantList {
public:
    CHBVariantList();
    CHBVariantList(void *data, int retain);
    ~CHBVariantList();
    unsigned count() const __asm__("FUN_0831c510");
    CHBVariant at(int index) const __asm__("FUN_0831a890");

private:
    char m_0[8];
};

class CHBVariantListBuilder {
public:
    CHBVariantListBuilder(int capacity, int increment);
    ~CHBVariantListBuilder();
    CHBVariantListBuilder &add(const CHBVariant &value) __asm__("FUN_0833243c");
    CHBVariantList list() const __asm__("FUN_08334150");
    void *data() const __asm__("FUN_08334138");

private:
    char m_0[16];
};

template <> void CHBList<CHBString>::append(const CHBString &value);
template <> void CHBList<int>::append(const int &value);

class CHBVariant {
public:
    CHBVariant(const CHBVariantList &list);
    ~CHBVariant();
    CHBVariantList toList() const __asm__("FUN_08329394");
    CHBString toString(int flags) const __asm__("FUN_08331ec4");
    void split(CHBList<CHBString> &names, CHBVariant &values, CHBList<int> &kinds) const __asm__("FUN_08332488");
    CHBVariant &operator=(const CHBVariant &v) __asm__("FUN_0832900c");
    void assign(const CHBVariant &v) __asm__("FUN_08329880");
    void clear() __asm__("FUN_083298b8");
    int toInt() const __asm__("FUN_08329088");
    unsigned toUInt() const __asm__("FUN_083290aa");
    long long toInt64() const __asm__("FUN_083290cc");
    unsigned long long toUInt64() const __asm__("FUN_0832914c");

private:
    void release() __asm__("FUN_08328b84");
    void retain() __asm__("FUN_08328a90");
    bool convert(long long *value) const __asm__("FUN_08331d08");
    bool convert(unsigned long long *value) const __asm__("FUN_08331dac");

    CHBVariantText toText() const __asm__("FUN_08329318");
    unsigned char type() const { return m_type; }
    int toChar() const __asm__("FUN_08329050");
    CHBVariantBool toBool() const __asm__("FUN_08329068");
    float toFloat() const __asm__("FUN_083291cc");
    CHBString toPlainString() const __asm__("FUN_08329238");
    int formatText(CHBString *result) const __asm__("FUN_08331e50");
    CHBVariantObject *toObject() const __asm__("FUN_0832937c");

    unsigned char m_type;
    union {
        int m_int;
        unsigned m_uint;
        float m_float;
        void *m_p;
        CHBString *m_string;
        CHBVariantObject *m_object;
        CHBVariantBlock *m_block;
    };
};

template <> const CHBVariant &CHBList<CHBVariant>::operator[](int i) const;

class CHBVariantListData {
public:
    int get(unsigned index, CHBVariant &value) const __asm__("FUN_08328100");

private:
    char m_0[8];
    unsigned m_count;
    char m_12[12];
    CHBList<CHBVariant> m_items;
};

int CHBVariantListData::get(unsigned index, CHBVariant &value) const
{
    if (index < m_count) {
        value.assign(m_items[index]);
        return 1;
    }
    value.clear();
    return 0;
}

CHBVariant &CHBVariant::operator=(const CHBVariant &v)
{
    if (this != &v) {
        release();
        memcpy(this, &v, sizeof(CHBVariant));
        retain();
    }
    return *this;
}

int CHBVariant::toChar() const
{
    if (m_type == VARIANT_CHAR)
        return m_int;
    return 0;
}

CHBVariantBool CHBVariant::toBool() const
{
    if (m_type == VARIANT_BOOL)
        return CHBVariantBool(m_int);
    return CHBVariantBool(1);
}

int CHBVariant::toInt() const
{
    if (m_type == VARIANT_INT)
        return m_int;
    if (m_type == VARIANT_UINT)
        return m_uint;
    return 0;
}

unsigned CHBVariant::toUInt() const
{
    if (m_type == VARIANT_UINT)
        return m_uint;
    if (m_type == VARIANT_INT)
        return m_int;
    return 0;
}

CHBVariantText CHBVariant::toText() const
{
    if (m_type == VARIANT_STRING)
        return CHBVariantText(m_p, 1);
    if (m_type == VARIANT_DOUBLE)
        return CHBVariantText(m_p, 1);
    if (m_type == VARIANT_FLOAT)
        return CHBVariantText(m_p, 1);
    return CHBVariantText();
}

int CHBVariant::formatText(CHBString *result) const
{
    bool ok = false;
    if (m_type == VARIANT_DOUBLE)
        ok = true;
    else if (m_type == VARIANT_FLOAT)
        ok = true;
    if (!ok)
        return 0;
    const char *text = toText().data(0, 0);
    *result = CHBString(text);
    return 1;
}

float CHBVariant::toFloat() const
{
    if (m_type == VARIANT_7)
        return m_float;
    return 0;
}

long long CHBVariant::toInt64() const
{
    long long value = 0;
    if (m_type == VARIANT_STRING) {
        if (convert(&value))
            return value;
    } else if (m_type == VARIANT_UINT) {
        return m_uint;
    } else if (m_type == VARIANT_INT) {
        return m_uint;
    } else if (m_type == VARIANT_FLOAT) {
        if (convert(&value))
            return value;
    } else if (m_type == VARIANT_DOUBLE) {
        if (convert(&value))
            return value;
    }
    return 0;
}

unsigned long long CHBVariant::toUInt64() const
{
    unsigned long long value = 0;
    if (m_type == VARIANT_STRING) {
        if (convert(&value))
            return value;
    } else if (m_type == VARIANT_UINT) {
        return m_uint;
    } else if (m_type == VARIANT_INT) {
        return m_uint;
    } else if (m_type == VARIANT_FLOAT) {
        if (convert(&value))
            return value;
    } else if (m_type == VARIANT_DOUBLE) {
        if (convert(&value))
            return value;
    }
    return 0;
}

void CHBVariant::split(CHBList<CHBString> &names, CHBVariant &values, CHBList<int> &kinds) const
{
    CHBVariantListBuilder builder(5, 5);
    if (m_type == VARIANT_LIST) {
        CHBVariantList list = toList();
        for (unsigned i = 0; i < list.count(); i++) {
            CHBVariant item = list.at(i);
            if (item.m_type == VARIANT_STRING) {
                builder.add(item);
                kinds.append(1);
            } else {
                names.append(item.toString(0));
                kinds.append(0);
            }
        }
    } else if (m_type != VARIANT_NONE) {
        if (m_type == VARIANT_STRING) {
            builder.add(*this);
            kinds.append(1);
        } else {
            names.append(toString(0));
            kinds.append(0);
        }
    }
    values = CHBVariant(builder.list());
}

void CHBVariant::retain()
{
    switch (m_type) {
    case VARIANT_DOUBLE:
        hbTextRetain(m_p);
        break;
    case VARIANT_FLOAT:
        hbTextRetain(m_p);
        break;
    case VARIANT_STRING:
        hbTextRetain(m_p);
        break;
    case VARIANT_OBJECT:
        m_object->retain();
        break;
    case VARIANT_LIST:
        hbListRetain(m_p);
        break;
    case VARIANT_MAP:
        hbMapRetain(m_p);
        break;
    case VARIANT_TABLE:
        hbTableRetain(m_p);
        break;
    case VARIANT_CSTRING:
        m_string = new CHBString(*m_string);
        break;
    case VARIANT_BLOCK:
        atomic_add(&m_block->m_ref, 1);
        break;
    }
}

void CHBVariant::release()
{
    switch (m_type) {
    case VARIANT_DOUBLE:
        hbTextRelease(m_p);
        break;
    case VARIANT_FLOAT:
        hbTextRelease(m_p);
        break;
    case VARIANT_STRING:
        hbTextRelease(m_p);
        break;
    case VARIANT_OBJECT:
        m_object->release();
        break;
    case VARIANT_LIST:
        hbListRelease(m_p);
        break;
    case VARIANT_MAP:
        hbMapRelease(m_p);
        break;
    case VARIANT_TABLE:
        hbTableRelease(m_p);
        break;
    case VARIANT_CSTRING:
        delete m_string;
        break;
    case VARIANT_BLOCK:
        if (!m_block->deref()) {
            operator delete(m_block->m_data);
            operator delete(m_block);
        }
        m_block = 0;
        break;
    }
}

CHBVariantObject *CHBVariant::toObject() const
{
    if (m_type == VARIANT_OBJECT)
        return m_object;
    return 0;
}

CHBVariantList CHBVariant::toList() const
{
    if (m_type == VARIANT_LIST)
        return CHBVariantList(m_p, 1);
    return CHBVariantList();
}

int hbParseInt64(const char *text, int size, void *value)
{
    if (size > 20)
        return 0;
    long long number = 0;
    int ok = 1;
    for (int i = 0; ((i < size) & (ok != 0)) != 0; i++) {
        int digit = text[i] - '0';
        number *= 10;
        if ((unsigned)digit <= 9)
            number += digit;
        else
            ok = 0;
    }
    if (ok)
        *(long long *)value = number;
    return ok;
}

bool CHBVariant::convert(long long *value) const
{
    if (type() == VARIANT_STRING || type() == VARIANT_DOUBLE || type() == VARIANT_FLOAT) {
        const char *text = toText().data(0, 0);
        long long number = 0;
        if (hbParseInt64(text, toText().size() - 1, &number)) {
            *value = number;
            return true;
        }
    }
    return false;
}

bool CHBVariant::convert(unsigned long long *value) const
{
    if (type() == VARIANT_STRING || type() == VARIANT_DOUBLE || type() == VARIANT_FLOAT) {
        const char *text = toText().data(0, 0);
        unsigned long long number = 0;
        if (hbParseInt64(text, toText().size() - 1, &number)) {
            *value = number;
            return true;
        }
    }
    return false;
}

CHBVariantList CHBVariantListBuilder::list() const
{
    return CHBVariantList(data(), 0);
}

CHBString CHBVariant::toString(int escape) const
{
    CHBString result;
    switch (m_type) {
    case 2:
        result.format(formatData + 6, toChar());
        break;
    case 1:
        result.format(formatData + 6, toBool().m_value);
        break;
    case VARIANT_INT:
        result.format(formatData + 6, toInt());
        break;
    case VARIANT_UINT:
        result.format(formatData + 10, toUInt());
        break;
    case VARIANT_DOUBLE:
        formatText(&result);
        break;
    case VARIANT_FLOAT:
        formatText(&result);
        break;
    case VARIANT_7:
        result.format(formatData + 14, (double)toFloat());
        break;
    case VARIANT_CSTRING:
        if (escape) {
            CHBString replacement(formatData + 18);
            CHBString text = toPlainString();
            CHBStringIterator it = text.find(CHBString(stringSeparator));
            while (it != text.end()) {
                text.replace(it, strlen(stringSeparator), replacement);
                it.advance(it, 2);
                it = text.find(CHBString(stringSeparator), it);
            }
            result.append(text);
        } else {
            result.append(toPlainString());
        }
        break;
    case VARIANT_BLOCK:
        if (escape) {
            CHBString replacement(formatData + 18);
            CHBString text = toPlainString();
            CHBStringIterator it = text.find(CHBString(blockSeparator));
            while (it != text.end()) {
                text.replace(it, strlen(blockSeparator), replacement);
                it.advance(it, 2);
                it = text.find(CHBString(blockSeparator), it);
            }
            result.append(text);
        } else {
            result.append(toPlainString());
        }
        break;
    }
    return result;
}
