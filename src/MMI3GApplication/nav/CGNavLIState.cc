/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/most -Isrc/MMI3GApplication/hb */
#include "CMostProperty.h"
#include "CGNavAppLISM.h"

CMostStream &operator<<(CMostStream &stream, const int &flag) __asm__("FUN_0805edb2");
CMostStream &operator<<(CMostStream &stream, const CHBString &text) __asm__("FUN_08077954");
CMostStream &operator<<(CMostStream &stream, const CNavLocation &location) __asm__("FUN_08344ab0");
CMostStream &operator<<(CMostStream &stream, const CNavValueList &values) __asm__("FUN_08141eb0");
CMostStream &operator<<(CMostStream &stream, const CNavHouseNumberRange &range) __asm__("FUN_08146f78");
CMostStream &writeCriterion(CMostStream &stream, const int &criterion) __asm__("FUN_0805e9f6");
int write(const CNavStringList &texts, CMostStream &stream) __asm__("FUN_0806c720");
int write(const CHBList<int> &criteria, CMostStream &stream) __asm__("FUN_080ec7f4");
CHBInputStream &operator>>(CHBInputStream &stream, int &flag) __asm__("FUN_0805ed94");
CHBInputStream &operator>>(CHBInputStream &stream, CHBString &text) __asm__("FUN_0807809c");
CHBInputStream &operator>>(CHBInputStream &stream, CNavLocation &location) __asm__("FUN_08344a24");
CHBInputStream &operator>>(CHBInputStream &stream, CNavValueList &values) __asm__("FUN_08141e6c");
CHBInputStream &operator>>(CHBInputStream &stream, CNavHouseNumberRange &range) __asm__("FUN_08146f48");
CHBInputStream &readCriterion(CHBInputStream &stream, int &criterion) __asm__("FUN_0805e9d8");
int read(CNavStringList &texts, CHBInputStream &stream) __asm__("FUN_0806c67c");
int read(CHBList<int> &criteria, CHBInputStream &stream) __asm__("FUN_080ec98c");

CMostStream &operator<<(CMostStream &stream, const CGNavLIState &state)
{
    stream << state.m_spellerLD;
    stream << state.m_multiCriteriaLD1;
    stream << state.m_multiCriteriaLD2;
    write(state.m_undoStack, stream);
    stream << state.m_validCharacters;
    stream << state.m_input;
    stream << state.m_currentLD;
    write(state.m_criteria, stream);
    stream << state.m_isDetailAvailable;
    stream << state.m_isStreetInCountry;
    stream << state.m_isStreetInCity;
    stream << state.m_isNavigable;
    stream << state.m_isExtendableByStreet;
    stream << state.m_isExtendableByTown;
    stream << state.m_isSpellerActive;
    stream << state.m_shownInput;
    writeCriterion(stream, state.m_criterion);
    stream << state.m_isFullMatch;
    stream << state.m_isUndoAvailable;
    stream << state.m_shownCharacters;
    writeCriterion(stream, (int &)state.m_valueCount);
    stream << state.m_values;
    stream << state.m_houseNumberRange;
    writeCriterion(stream, state.m_criterion1);
    writeCriterion(stream, state.m_criterion2);
    stream << state.m_isMultiCriteria;
    stream << state.m_isAmbiguous;
    stream << state.m_hasValueList;
    return stream;
}

CHBInputStream &operator>>(CHBInputStream &stream, CGNavLIState &state)
{
    stream >> state.m_spellerLD;
    stream >> state.m_multiCriteriaLD1;
    stream >> state.m_multiCriteriaLD2;
    read(state.m_undoStack, stream);
    stream >> state.m_validCharacters;
    stream >> state.m_input;
    stream >> state.m_currentLD;
    read(state.m_criteria, stream);
    stream >> state.m_isDetailAvailable;
    stream >> state.m_isStreetInCountry;
    stream >> state.m_isStreetInCity;
    stream >> state.m_isNavigable;
    stream >> state.m_isExtendableByStreet;
    stream >> state.m_isExtendableByTown;
    stream >> state.m_isSpellerActive;
    stream >> state.m_shownInput;
    readCriterion(stream, state.m_criterion);
    stream >> state.m_isFullMatch;
    stream >> state.m_isUndoAvailable;
    stream >> state.m_shownCharacters;
    readCriterion(stream, (int &)state.m_valueCount);
    stream >> state.m_values;
    stream >> state.m_houseNumberRange;
    readCriterion(stream, state.m_criterion1);
    readCriterion(stream, state.m_criterion2);
    stream >> state.m_isMultiCriteria;
    stream >> state.m_isAmbiguous;
    stream >> state.m_hasValueList;
    return stream;
}
