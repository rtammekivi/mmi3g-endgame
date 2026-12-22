/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _Znwj=0x0807e738 _ZNK7CHBListI9CHBStringEixEi=0x0806c590 _ZN9CHBStringD1Ev=0x08077774 _ZN16CGrammarTerminalC1EP14CGrammarSymbol=0x08e73c98 _ZN12CGrammarWordC1EP14CGrammarSymbol=0x08e730a0 _ZN19CGrammarTerminalRefC1EP16CGrammarTerminal=0x08e5ac24 _ZN19CGrammarTerminalRefD1Ev=0x08e5a73c _ZN15CGrammarNodeRefC1EP12CGrammarWord=0x08e5b9fc _ZN15CGrammarNodeRefD1Ev=0x08e5ba18 _ZN15CGrammarLexiconC1ERK9CHBString=0x08e71cc0 _ZN18CGrammarLexiconRefC1EP15CGrammarLexicon=0x08e5c1a4 _ZN18CGrammarLexiconRefD1Ev=0x08e5c1c0 _ZN14CGrammarPhraseC1Ev=0x08e71b30 _ZN17CGrammarPhraseRefC1EP14CGrammarPhrase=0x08e5c0a4 _ZN17CGrammarPhraseRefD1Ev=0x08e5c0c0 _ZN20CGrammarAlternativesC1Ev=0x08e5c2f8 _ZN23CGrammarAlternativesRefC1EP20CGrammarAlternatives=0x08e5c164 _ZN23CGrammarAlternativesRefD1Ev=0x08e5c180 _ZN16CGrammarFeaturesC1ERKP14CGrammarSymbol=0x08e5c3b0 _ZN12CGrammarRuleC1EP14CGrammarSymbolP16CGrammarFeatures=0x08e7326c _ZN8CGrammarC1Ev=0x08e5e14c */
#include "CGrammarConverter.h"

void CGrammarConverter::open()
{
    CGrammarTypes::instance()->reset();
    if (m_grammar)
        hbAssertFailed(103, converterFile);
    else
        m_grammar = new CGrammar;
    m_grammar->init();
}

void CGrammarConverter::addEmptyRule()
{
    if (!m_grammar)
        hbAssertFailed(160, converterFile);
    m_grammar->addEmptyRule(new CGrammarRule(grammarRuleType, 0));
}

void CGrammarConverter::addTerminal(CGrammarTerminal *terminal, const CHBString &name)
{
    if (!m_grammar)
        hbAssertFailed(314, converterFile);
    if (terminal) {
        CGrammarTerminalRef node(terminal);
        if (name.length() == 0)
            m_grammar->appendTerminal(node);
        else
            m_grammar->addTerminal(grammarSymbol(name), node);
    }
}

void CGrammarConverter::addTerminal(const CHBString &word, const CHBString &name)
{
    CGrammarSymbol *symbol = grammarSymbol(word);
    addTerminal(new CGrammarTerminal(symbol), name);
}

void CGrammarConverter::addSubtypes(const CHBString &name, const CHBList<CHBString> &types)
{
    for (int i = 0; i < types.m_count; i++)
        CGrammarTypes::instance()->add(grammarSymbol(name), grammarSymbol(types[i]));
}

void CGrammarConverter::addLexicon(const CHBString &type, const CHBList<CHBString> &words, const CHBString &name)
{
    if (!m_grammar)
        hbAssertFailed(277, converterFile);
    CGrammarLexicon *lexicon = new CGrammarLexicon(type);
    for (int i = 0; i < words.m_count; i++)
        lexicon->m_words.append(grammarSymbol(words[i]));
    CGrammarLexiconRef node(lexicon);
    if (isUnnamed(name))
        m_grammar->appendLexicon(node);
    else
        m_grammar->addLexicon(CGrammarSymbolTable::instance()->intern(name), node);
}

void CGrammarConverter::addRule(const CHBList<CHBString> &symbols)
{
    if (!m_grammar)
        hbAssertFailed(131, converterFile);
    CGrammarFeatures *features = 0;
    if (symbols.m_count > 0)
        features = new CGrammarFeatures;
    CGrammarRule *rule = new CGrammarRule(grammarRuleType, features);
    for (int i = 0; i < symbols.m_count; i++)
        rule->m_symbols.append(grammarSymbol(symbols[i]));
    m_grammar->addRule(rule);
}

void CGrammarConverter::addAlternatives(const CHBList<CHBString> &words)
{
    if (!m_grammar)
        hbAssertFailed(262, converterFile);
    CGrammarAlternatives *alternatives = new CGrammarAlternatives;
    for (int i = 0; i < words.m_count; i++) {
        CGrammarSymbol *symbol = grammarSymbol(words[i]);
        alternatives->append(new CGrammarWord(symbol));
    }
    CGrammarAlternativesRef node(alternatives);
    m_grammar->addAlternatives(grammarAlternativesType, node);
}

void CGrammarConverter::addPhrase(const CHBList<CHBString> &words)
{
    if (!m_grammar)
        hbAssertFailed(247, converterFile);
    CGrammarPhrase *phrase = new CGrammarPhrase;
    for (int i = 0; i < words.m_count; i++) {
        CGrammarSymbol *symbol = grammarSymbol(words[i]);
        phrase->append(new CGrammarWord(symbol));
    }
    CGrammarPhraseRef node(phrase);
    m_grammar->addPhrase(grammarPhraseType, node);
}
