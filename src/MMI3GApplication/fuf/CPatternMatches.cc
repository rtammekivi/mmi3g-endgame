/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/fuf -fcheck-new */
/* asmtree-syms: _ZN12CPatternNameD1Ev=0x08e6a0fe */
void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

extern const char sourceFilePatternType[] __asm__("s_0986e014");
extern const char sourceFileCsetType[] __asm__("s_0986e258");
extern const char sourceFileNodePair[] __asm__("s_0986e3d0");

class CTypeInfo;
extern const CTypeInfo patternTypeInfo __asm__("d_09d115ec");
extern const CTypeInfo setTypeInfo __asm__("d_09d115f0");

class CHBString;
extern const CHBString *patternSetName __asm__("d_09d115a4");
extern const CHBString *constituentSetName __asm__("d_09d115ac");
extern const CHBString *pathSetName __asm__("d_09d115a8");

class CTypeObject {
public:
    virtual ~CTypeObject();
    virtual void *castTo(const CTypeInfo *type);
};

class CPatternHeader {
public:
    virtual ~CPatternHeader();

private:
    int m_references;
};

class CPatternHolder : public CPatternHeader, public CTypeObject {
};

struct SPatternElement {
    int getLength() const { return m_length; }

    int m_0[3];
    int m_length;
};

struct SPatternMatch {
    SPatternElement *m_element;
    int m_matched;
};

class CPatternMatches {
public:
    bool isComplete() const __asm__("FUN_08e66704");
    bool isComplete(int *isEmpty) const __asm__("FUN_08e66b2c");

private:
    int m_0[4];
    int m_amount;
    int m_20;
    SPatternElement *m_element;
    SPatternMatch *m_matches;
};

class CPatternName {
public:
    ~CPatternName();

    int m_first;
    int m_second;
};

class CNamedPatterns {
public:
    CPatternName getName(const CHBString *set) const __asm__("FUN_08e6a10c");
    int findPattern(const CHBString *name) const __asm__("FUN_08e6a728");
    int findConstituent(const CHBString *name) const __asm__("FUN_08e6a860");
};

int findPatternName(int first, int second, const CHBString *name) __asm__("FUN_08e6a638");
int findConstituentName(int first, int second, const CHBString *name) __asm__("FUN_08e6a770");

bool isSetKnown(const CNamedPatterns *patterns, int unused, const CHBString *name) __asm__("FUN_08e64aec");
bool isPatternKnown(const CNamedPatterns *patterns, int unused, const CHBString *name) __asm__("FUN_08e66780");

void *castToPattern(CPatternHolder *holder) __asm__("FUN_08e66ac8");
void *castToSet(CTypeObject *object) __asm__("FUN_08e6abbc");

bool CPatternMatches::isComplete() const
{
    return m_amount == m_element->getLength();
}

bool CPatternMatches::isComplete(int *isEmpty) const
{
    int matched = 0;
    for (int i = 0; i < m_amount; i++)
        if (m_matches[i].m_matched == m_matches[i].m_element->getLength())
            matched++;
    if (matched == m_amount)
        return true;
    *isEmpty = matched == 0;
    return false;
}

void *castToPattern(CPatternHolder *holder)
{
    return holder ? holder->castTo(&patternTypeInfo) : 0;
}

void *castToSet(CTypeObject *object)
{
    return object ? object->castTo(&setTypeInfo) : 0;
}

int CNamedPatterns::findPattern(const CHBString *name) const
{
    CPatternName set = getName(patternSetName);
    return findPatternName(set.m_first, set.m_second, name);
}

int CNamedPatterns::findConstituent(const CHBString *name) const
{
    CPatternName set = getName(constituentSetName);
    return findConstituentName(set.m_first, set.m_second, name);
}

bool isSetKnown(const CNamedPatterns *patterns, int unused, const CHBString *name)
{
    return patterns->findConstituent(name) != 0;
}

bool isPatternKnown(const CNamedPatterns *patterns, int unused, const CHBString *name)
{
    return patterns->findPattern(name) != 0;
}
