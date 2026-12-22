#ifndef NAVRUSSIANPHRASES_H
#define NAVRUSSIANPHRASES_H

#include "navRussianSpeech.h"

struct CRussianPhrase {
    const void *m_methods;
    int m_phrase;
    void *m_owner;
};

typedef void (CRussianPhrase::*PhraseMethod)(CRussianText *text);

#endif
