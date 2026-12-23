/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN15CFeatureNodeRefC1EP12CFeatureNode=0x08e5ac24 _ZN15CFeatureNodeRefD1Ev=0x08e5a73c _Znwj=0x0807e738 _ZN9CHBStringD1Ev=0x08077774 _ZN11CTypedValueC1EP14CGrammarSymbol=0x08e75408 _ZN16CGrammarTerminalC1EP14CGrammarSymbol=0x08e73c98 _ZN15CFeatureBuilderC1Ev=0x08e5da20 _ZN15CFeatureBuilderD1Ev=0x08e5da48 _ZN11CLinearizerC1ER15CFeatureBuilder=0x08e5b2ac _ZN11CLinearizerD1Ev=0x08e5b2c4 strlen=0x0804cc08 opendir=0x0804ba88 strncmp=0x0804b0cc strcat=0x0804a8ec strstr=0x0804ae2c readdir=0x08049f4c closedir=0x0804cee0 */
#pragma interface
#include "CHBString.h"
#include "grammarFeatures.h"

struct DIR;
struct dirent {
    char d_head[20];
    char d_name[1];
};

extern "C" unsigned strlen(const char *text);
extern "C" int strncmp(const char *first, const char *second, unsigned size);
extern "C" char *strcat(char *target, const char *source);
extern "C" char *strstr(const char *text, const char *part);
extern "C" DIR *opendir(const char *path);
extern "C" dirent *readdir(DIR *directory);
extern "C" int closedir(DIR *directory);

extern const char grammarPrefix[] __asm__("s_0986d558");
extern const char grammarSuffix[] __asm__("s_0986d560");
extern const char grammarSeparator[] __asm__("s_0986d568");
extern CGrammarSymbol *const constituentFeature __asm__("d_09d115c4");

class CGrammarSymbolTable {
public:
    static CGrammarSymbolTable *instance() __asm__("FUN_08e7148c");
    CGrammarSymbol *intern(const CHBString &name) __asm__("FUN_08e71718");
};

inline CGrammarSymbol *grammarSymbol(const CHBString &name)
{
    return CGrammarSymbolTable::instance()->intern(name);
}

class CTypedValue : public CFeatureNode {
public:
    CTypedValue(CGrammarSymbol *symbol);

private:
    int m_4[3];
};

class CGrammarTerminal : public CFeatureNode {
public:
    CGrammarTerminal(CGrammarSymbol *symbol);

private:
    int m_4[3];
};

struct SSpeechValue {
    CHBString m_name;
    CHBString m_value;
};

class CSpeechValueList {
public:
    const SSpeechValue &at(int index) const __asm__("FUN_0868ac7c");

    int m_count;

private:
    int m_4[4];
};

class CSpeechNode;

class CSpeechNodeList {
public:
    CSpeechNode *const &at(int index) const __asm__("FUN_0807193c");

    unsigned m_count;

private:
    int m_4[3];
};

class CSpeechNode {
public:
    int m_0[2];
    CSpeechNodeList m_children;
    CHBString m_name;
    CHBString m_type;
    CSpeechValueList m_types;
    CSpeechValueList m_words;
};

class CFeatureBuilder {
public:
    CFeatureBuilder();
    ~CFeatureBuilder();
    int add(CGrammarSymbol *name, const CFeatureNodeRef &value) __asm__("FUN_08e5da9c");
    int open(CGrammarSymbol *name) __asm__("FUN_08e5da74");
    void close() __asm__("FUN_08e5da88");
    void clear() __asm__("FUN_08e5da60");
    int unify(void *grammar) __asm__("FUN_08e5dab0");
    int steps() __asm__("FUN_08e5db54");

private:
    int m_0[26];
};

class CLinearizer {
public:
    CLinearizer(CFeatureBuilder &features);
    ~CLinearizer();
    CHBString sentence() __asm__("FUN_08e5b5c0");

private:
    int m_0[2];
};

class CSpeechRequest {
public:
    virtual ~CSpeechRequest();
    virtual int isValid();
    int id() const __asm__("FUN_08e5a5e4");

    CSpeechNode *m_node;
};

class CSpeechStatus {
public:
    void set(int status) __asm__("FUN_08e5a7e0");

private:
    int m_0[2];
};

class CSpeechStatistics {
public:
    int isEnabled() const __asm__("FUN_08e5ab9c");
    void setSteps(int steps) __asm__("FUN_08e5abb2");

private:
    int m_0[2];
};

class CSpeechGrammar {
public:
    void listLanguages(const char *path, char *names, int size) __asm__("FUN_08e5ac40");
    int build(CFeatureBuilder &features, const CSpeechNode *node) __asm__("FUN_08e5ad58");
    void linearize(CSpeechRequest *request) __asm__("FUN_08e5af5c");

private:
    void setResult(const char *text, int id) __asm__("FUN_08e5ab84");

    int m_0[2];
    CSpeechStatus m_status;
    CSpeechStatistics m_statistics;
    void *m_grammar;
};

inline int isTooSmall(const char *names, int size)
{
    return names == 0 | size <= 3;
}

void CSpeechGrammar::listLanguages(const char *path, char *names, int size)
{
    int length = 0;
    if (isTooSmall(names, size))
        return;
    *names = 0;
    int prefixLength = strlen(grammarPrefix);
    DIR *directory = opendir(path);
    if (!directory)
        return;
    dirent *entry;
    while ((entry = readdir(directory)) != 0) {
        const char *name = entry->d_name;
        if (*name == '.' || strncmp(name, grammarPrefix, prefixLength) != 0)
            continue;
        if ((int)(strlen(name) - prefixLength + length + 1) < size) {
            if (length > 0)
                strcat(names, grammarSeparator);
            strcat(names, entry->d_name + prefixLength);
            char *suffix = strstr(names, grammarSuffix);
            if (suffix)
                *suffix = 0;
            length = strlen(names);
        } else {
            *names++ = '#';
            *names = 0;
            break;
        }
    }
    closedir(directory);
}

int CSpeechGrammar::build(CFeatureBuilder &features, const CSpeechNode *node)
{
    CGrammarSymbol *name;
    CGrammarSymbol *type;
    CGrammarSymbol *wordName;
    CGrammarSymbol *word;
    int ok = 1;
    if (node->m_type.length() != 0) {
        CGrammarSymbol *constituent = grammarSymbol(node->m_type);
        features.add(constituentFeature, CFeatureNodeRef(new CTypedValue(constituent)));
    }
    const CSpeechValueList &types = node->m_types;
    for (int i = 0; i < node->m_types.m_count; i++) {
        const SSpeechValue &value = types.at(i);
        name = grammarSymbol(value.m_name);
        type = grammarSymbol(value.m_value);
        ok = ok && features.add(name, CFeatureNodeRef(new CTypedValue(type)));
    }
    const CSpeechValueList &words = node->m_words;
    for (int i = 0; i < node->m_words.m_count; i++) {
        const SSpeechValue &value = words.at(i);
        wordName = grammarSymbol(value.m_name);
        word = grammarSymbol(value.m_value);
        ok = ok && features.add(wordName, CFeatureNodeRef(new CGrammarTerminal(word)));
    }
    const CSpeechNodeList &children = node->m_children;
    for (unsigned i = 0; i < node->m_children.m_count; i++) {
        const CSpeechNode *child = children.at(i);
        features.open(CGrammarSymbolTable::instance()->intern(child->m_name));
        ok = ok && build(features, child);
        features.close();
    }
    return ok;
}

void CSpeechGrammar::linearize(CSpeechRequest *request)
{
    int status = 0;
    CHBString text;
    CFeatureBuilder features;
    if (!m_grammar)
        status = 1;
    else if (request->isValid()) {
        features.clear();
        if (build(features, request->m_node)) {
            if (features.unify(m_grammar)) {
                CLinearizer linearizer(features);
                text = linearizer.sentence();
            } else
                status = 6;
        } else
            status = 4;
    } else
        status = 5;
    m_status.set(status);
    setResult(text.c_str(), request->id());
    if (m_statistics.isEnabled())
        m_statistics.setSteps(features.steps());
}
