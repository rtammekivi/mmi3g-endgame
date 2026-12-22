#ifndef CHBCASEMAPPING_H
#define CHBCASEMAPPING_H

#pragma interface

struct CHBCharacterPair {
    unsigned short m_from;
    unsigned short m_to;
};

struct CHBCharacterRange {
    unsigned short m_first;
    unsigned short m_count;
    short m_offset;
};

struct CHBCharacterExpansion {
    unsigned short m_from;
    unsigned short m_length;
    const unsigned short *m_text;
};

struct CHBWidePair {
    unsigned m_from;
    unsigned m_to;
};

struct CHBWideRange {
    unsigned m_first;
    unsigned m_count;
    int m_offset;
};

struct CHBWideExpansion {
    unsigned m_from;
    unsigned m_length;
    const unsigned *m_text;
};

template <class T> struct CHBCaseTable {
    unsigned m_count;
    const T *m_entries;
};

struct CHBCaseMapping {
    CHBCaseTable<CHBCharacterPair> m_pairs;
    CHBCaseTable<CHBCharacterRange> m_ranges;
    CHBCaseTable<CHBCharacterExpansion> m_expansions;
    CHBCaseTable<CHBWidePair> m_widePairs;
    CHBCaseTable<CHBWideRange> m_wideRanges;
    CHBCaseTable<CHBWideExpansion> m_wideExpansions;
};

#endif
