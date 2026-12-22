/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/most -Isrc/MMI3GApplication/hb */
#include "CMostProperty.h"
#include "CGNavAppPoiInputSM.h"

CMostStream &operator<<(CMostStream &stream, const int &flag) __asm__("FUN_0805edb2");
CMostStream &operator<<(CMostStream &stream, const CHBString &text) __asm__("FUN_08077954");
CMostStream &operator<<(CMostStream &stream, const CNavLocation &location) __asm__("FUN_08344ab0");
CMostStream &operator<<(CMostStream &stream, const CNavLocationDetails &details) __asm__("FUN_08344f78");
CMostStream &operator<<(CMostStream &stream, const CNavValueList &values) __asm__("FUN_08141eb0");
CMostStream &writeCriterion(CMostStream &stream, const int &criterion) __asm__("FUN_0805e9f6");
CMostStream &writeMode(CMostStream &stream, const int &mode) __asm__("FUN_0813ecfa");
int write(const CNavStringList &texts, CMostStream &stream) __asm__("FUN_0806c720");
CHBInputStream &operator>>(CHBInputStream &stream, int &flag) __asm__("FUN_0805ed94");
CHBInputStream &operator>>(CHBInputStream &stream, CHBString &text) __asm__("FUN_0807809c");
CHBInputStream &operator>>(CHBInputStream &stream, CNavLocation &location) __asm__("FUN_08344a24");
CHBInputStream &operator>>(CHBInputStream &stream, CNavLocationDetails &details) __asm__("FUN_08344f30");
CHBInputStream &operator>>(CHBInputStream &stream, CNavValueList &values) __asm__("FUN_08141e6c");
CHBInputStream &readCriterion(CHBInputStream &stream, int &criterion) __asm__("FUN_0805e9d8");
CHBInputStream &readMode(CHBInputStream &stream, int &mode) __asm__("FUN_0813ecdc");
int read(CNavStringList &texts, CHBInputStream &stream) __asm__("FUN_0806c67c");

CMostStream &operator<<(CMostStream &stream, const CGNavPoiInputState &state)
{
    write(state.m_undoStack, stream);
    stream << state.m_validCharacters;
    stream << state.m_input;
    stream << state.m_currentLD;
    stream << state.m_shownInput;
    writeCriterion(stream, state.m_criterion);
    stream << state.m_selectedLD;
    stream << state.m_selectedDetails;
    stream << state.m_isActive;
    stream << state.m_isFullMatch;
    stream << state.m_isSpellable;
    stream << state.m_isUndoAvailable;
    stream << state.m_isValidDestination;
    writeMode(stream, state.m_mode);
    stream << state.m_sortOrder;
    stream << state.m_shownCharacters;
    writeCriterion(stream, (int &)state.m_valueCount);
    stream << state.m_values;
    return stream;
}

CHBInputStream &operator>>(CHBInputStream &stream, CGNavPoiInputState &state)
{
    read(state.m_undoStack, stream);
    stream >> state.m_validCharacters;
    stream >> state.m_input;
    stream >> state.m_currentLD;
    stream >> state.m_shownInput;
    readCriterion(stream, state.m_criterion);
    stream >> state.m_selectedLD;
    stream >> state.m_selectedDetails;
    stream >> state.m_isActive;
    stream >> state.m_isFullMatch;
    stream >> state.m_isSpellable;
    stream >> state.m_isUndoAvailable;
    stream >> state.m_isValidDestination;
    readMode(stream, state.m_mode);
    stream >> state.m_sortOrder;
    stream >> state.m_shownCharacters;
    readCriterion(stream, (int &)state.m_valueCount);
    stream >> state.m_values;
    return stream;
}
