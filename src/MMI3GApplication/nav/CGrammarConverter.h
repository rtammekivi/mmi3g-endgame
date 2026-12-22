#ifndef CGRAMMARCONVERTER_H
#define CGRAMMARCONVERTER_H

#include "CHBString.h"
#include "CHBList.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

class CGrammarSymbol;

class CGrammarSymbolTable {
public:
    static CGrammarSymbolTable *instance() __asm__("FUN_08e7148c");
    CGrammarSymbol *intern(const CHBString &name) __asm__("FUN_08e71718");
};

inline CGrammarSymbol *grammarSymbol(const CHBString &name)
{
    return CGrammarSymbolTable::instance()->intern(name);
}

inline int isUnnamed(const CHBString &name)
{
    return name.length() == 0;
}

class CGrammarTypes {
public:
    static CGrammarTypes *instance() __asm__("FUN_08e75d9c");
    int add(CGrammarSymbol *type, CGrammarSymbol *subtype) __asm__("FUN_08e75e6c");
    void reset() __asm__("FUN_08e761b8");
};

class CGrammarSymbolList {
public:
    void append(CGrammarSymbol *const &symbol) __asm__("FUN_08e5c534");

private:
    int m_0[3];
};

class CGrammarTerminal {
public:
    CGrammarTerminal(CGrammarSymbol *symbol);

private:
    int m_0[4];
};

class CGrammarWord {
public:
    CGrammarWord(CGrammarSymbol *symbol);

private:
    int m_0[4];
};

class CGrammarTerminalRef {
public:
    CGrammarTerminalRef(CGrammarTerminal *terminal);
    ~CGrammarTerminalRef();

private:
    CGrammarTerminal *m_terminal;
};

class CGrammarNodeRef {
public:
    CGrammarNodeRef(CGrammarWord *node = 0);
    ~CGrammarNodeRef();
    CGrammarNodeRef &operator=(const CGrammarNodeRef &other)
    {
        assign(other.m_node);
        return *this;
    }

private:
    int assign(CGrammarWord *node) __asm__("FUN_08e5c728");

    CGrammarWord *m_node;
};

class CGrammarNodeList {
public:
    void append(const CGrammarNodeRef &node) __asm__("FUN_08e5c944");

private:
    int m_0[5];
};

class CGrammarLexicon {
public:
    CGrammarLexicon(const CHBString &name);

    int m_0[3];
    CGrammarSymbolList m_words;

private:
    int m_24[2];
};

class CGrammarLexiconRef {
public:
    CGrammarLexiconRef(CGrammarLexicon *lexicon);
    ~CGrammarLexiconRef();

private:
    CGrammarLexicon *m_lexicon;
};

class CGrammarPhrase {
public:
    CGrammarPhrase();
    void append(CGrammarWord *word) { m_nodes.append(CGrammarNodeRef(word)); }

private:
    int m_0[3];
    CGrammarNodeList m_nodes;
};

class CGrammarPhraseRef {
public:
    CGrammarPhraseRef(CGrammarPhrase *phrase);
    ~CGrammarPhraseRef();

private:
    CGrammarPhrase *m_phrase;
};

class CGrammarAlternatives {
public:
    CGrammarAlternatives();
    void append(CGrammarWord *word) __asm__("FUN_08e5c960");

private:
    int m_0[9];
};

class CGrammarAlternativesRef {
public:
    CGrammarAlternativesRef(CGrammarAlternatives *alternatives);
    ~CGrammarAlternativesRef();

private:
    CGrammarAlternatives *m_alternatives;
};

class CGrammarFeatures {
public:
    CGrammarFeatures(CGrammarSymbol *const &empty = 0);

private:
    int m_0[19];
};

class CGrammarRule {
public:
    CGrammarRule(CGrammarSymbol *type, CGrammarFeatures *features);

    int m_0[6];
    CGrammarSymbolList m_symbols;

private:
    int m_36[4];
};

class CGrammar {
public:
    CGrammar();
    virtual ~CGrammar();
    virtual void handle2();
    virtual void init();
    virtual void handle4();
    virtual void handle5();
    virtual void handle6();
    virtual void handle7();
    virtual int addTerminal(CGrammarSymbol *name, const CGrammarTerminalRef &terminal);
    virtual int addLexicon(CGrammarSymbol *name, const CGrammarLexiconRef &lexicon);
    virtual int appendTerminal(const CGrammarTerminalRef &terminal);
    virtual int appendLexicon(const CGrammarLexiconRef &lexicon);
    virtual void handle12();
    virtual void handle13();
    virtual void handle14();
    virtual int addRule(CGrammarRule *rule);
    virtual void handle16();
    virtual int addEmptyRule(CGrammarRule *rule);
    int addPhrase(CGrammarSymbol *type, const CGrammarPhraseRef &phrase) __asm__("FUN_08e61f1c");
    int addAlternatives(CGrammarSymbol *type, const CGrammarAlternativesRef &alternatives) __asm__("FUN_08e62000");

private:
    int m_4[30];
};

extern CGrammarSymbol *const grammarRuleType __asm__("d_09d115c0");
extern CGrammarSymbol *const grammarPhraseType __asm__("d_09d115a4");
extern CGrammarSymbol *const grammarAlternativesType __asm__("d_09d115ac");
extern const char converterFile[] __asm__("s_0986d6d8");

class CGrammarConverter {
public:
    void open() __asm__("FUN_08e5bb94");
    void addEmptyRule() __asm__("FUN_08e5bca4");
    void addTerminal(CGrammarTerminal *terminal, const CHBString &name) __asm__("FUN_08e5be58");
    void addTerminal(const CHBString &word, const CHBString &name) __asm__("FUN_08e5bf50");
    void addSubtypes(const CHBString &name, const CHBList<CHBString> &types) __asm__("FUN_08e5c330");
    void addLexicon(const CHBString &type, const CHBList<CHBString> &words, const CHBString &name)
        __asm__("FUN_08e5c550");
    void addRule(const CHBList<CHBString> &symbols) __asm__("FUN_08e5c64c");
    void addAlternatives(const CHBList<CHBString> &words) __asm__("FUN_08e5c99c");
    void addPhrase(const CHBList<CHBString> &words) __asm__("FUN_08e5ca84");

private:
    int m_0[7];
    CGrammar *m_grammar;
};

#endif
