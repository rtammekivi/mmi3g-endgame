/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/fuf -fcheck-new */
/* asmtree-syms: _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN9CNameListC1Ev=0x08e727a8 _ZN9CNameListD1Ev=0x08e72778 */
#include "CHBString.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

extern const char sourceFileAltParams[] __asm__("s_0986e940");
extern const char textValueStart[] __asm__("s_0986e954");
extern const char textValueEnd[] __asm__("s_0986e958");
extern const char textAttributeStart[] __asm__("s_0986e95c");
extern const char textValuesStart[] __asm__("s_0986e960");
extern const char textValuesEnd[] __asm__("s_0986e964");
extern const char textQuoteStart[] __asm__("s_0986e968");
extern const char textQuoteEnd[] __asm__("s_0986e96c");
extern const char textEmptyLocation[] __asm__("s_0986f054");
extern const char textLocationStart[] __asm__("s_0986f058");
extern const char textLocationSeparator[] __asm__("s_0986f05c");
extern const char textLocationEnd[] __asm__("s_0986f060");

extern const CHBString *givenName __asm__("d_09d115bc");
extern const CHBString *demandedName __asm__("d_09d115b8");
extern const CHBString *indexName __asm__("d_09d115b0");
extern const CHBString *traceName __asm__("d_09d115b4");

class CNameList {
public:
    CNameList();
    ~CNameList();
    CHBString describe() const __asm__("FUN_08e72830");
    const CHBString *const &operator[](int index) const __asm__("FUN_08e5e77c");
    const CHBString *const &at(int index) const __asm__("FUN_08e5f198");
    bool isEmpty() const { return m_count == 0; }
    int count() const { return m_count; }

private:
    int m_count;
    int m_4[3];
};

class CFeaturePath;

CHBString &appendPath(CHBString &text, const CFeaturePath *path) __asm__("FUN_08e625f0");
void collectNames(unsigned long long mask, CNameList &names) __asm__("FUN_08e72d3c");
void appendAttribute(CHBString &text, const CHBString *name, const CNameList &values) __asm__("FUN_08e733a0");

class CAltParams {
public:
    CHBString describe() const __asm__("FUN_08e73464");

private:
    int m_0[3];
    const CHBString *m_name;
    unsigned long long m_demanded;
    CNameList m_given;
    int m_40;
    const CHBString *m_trace;
    const CFeaturePath *m_index;
};

class CCurLoc {
public:
    CHBString describe() const __asm__("FUN_08e773e0");

private:
    int m_0[3];
    CNameList *m_names;
};

void appendAttribute(CHBString &text, const CHBString *name, const CNameList &values)
{
    if (!name) {
        hbAssertFailed(32, sourceFileAltParams);
        return;
    }
    text.append(textAttributeStart).append(*name);
    if (values.count() == 1)
        text.append(textValueStart).append(*values[0]).append(textValueEnd);
    else
        text.append(textValuesStart).append(values.describe()).append(textValuesEnd);
}

CHBString CAltParams::describe() const
{
    if (!m_name)
        hbAssertFailed(170, sourceFileAltParams);
    CHBString text;
    if (m_name) {
        text.append(*m_name);
        if (m_given.count())
            appendAttribute(text, givenName, m_given);
        if (m_demanded) {
            CNameList names;
            collectNames(m_demanded, names);
            appendAttribute(text, demandedName, names);
        }
        if (m_index)
            appendPath(text.append(textAttributeStart).append(*indexName).append(textValueStart), m_index)
                .append(textValueEnd);
        if (m_trace)
            text.append(textAttributeStart).append(*traceName).append(textQuoteStart).append(*m_trace).append(textQuoteEnd);
    }
    return text;
}

CHBString CCurLoc::describe() const
{
    if (m_names->isEmpty())
        return textEmptyLocation;
    CHBString text(textLocationStart);
    int last = m_names->count() - 1;
    for (int i = 0; i < last; i++)
        text.append(*m_names->at(i)).append(textLocationSeparator);
    return text.append(*m_names->at(last)).append(textLocationEnd);
}
