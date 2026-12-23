#ifndef CLWTSDSLISTREQUEST_H
#define CLWTSDSLISTREQUEST_H

#pragma interface

#include "CISLitColumns.h"
#include "CLwtJobBase.h"
#include "lwtPosition.h"

struct SLwtSDSListRequest : public SLwtRequest {
    enum { TypeCrossing = 35, KindName = 13, KindPoi = 16, TextSize = 256 };
    enum { FlagPhone = 2, FlagCategory = 3, FlagBrand = 4, FlagNearby = 8, FlagSubcategory = 9, FlagStatistics = 1 };

    int hasListFlag(int flag) const { return m_listFlags >> flag & 1; }
    int hasSpellFlag(int flag) const { return m_spellFlags >> flag & 1; }

    int m_kind;
    CISLitColumns m_columns;
    unsigned m_listFlags;
    unsigned m_spellFlags;
    char m_4464[128];
    char m_selection[TextSize];
    char m_options[TextSize];
    SLwtPosition m_position;
    int *m_size;
    int m_isComplete;
};

struct SLwtSDSTranslateRequest : public SLwtRequest {
    enum { TextSize = 256 };

    char m_columns[TextSize];
    char m_parameters[TextSize];
    char m_options[TextSize];
    unsigned short m_amount;
    char m_items[1];
};

struct SLwtSDSReleaseRequest : public SLwtRequest {
    int m_kind;
    CISLitColumns m_columns;
    int m_4456[34];
    char m_name[256];
};

struct SLwtSDSNameResult : public SLwtResult {
    enum { NameSize = 256 };

    char m_name[NameSize];
};

struct SLwtSDSReleaseResult : public SLwtResult {
    int m_isDeleted;
};

struct SLwtSDSTranslateResult : public SLwtResult {
    enum { NameSize = 4096 };

    short m_amount;
    char m_name[NameSize];
};

static inline int isSet(const void *pointer)
{
    return pointer != 0;
}

static inline int isEqual(int first, int second)
{
    return first == second;
}

static inline int isDifferent(int first, int second)
{
    return first != second;
}

#endif
