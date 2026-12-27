#ifndef METAINFOSCANNER_HPP
#define METAINFOSCANNER_HPP

#include <stdio.h>
#include "swdl/CSwdlString.hpp"

class CASWDLMetaInfoParser;

enum EMetaInfoToken
{
    TOKEN_SECTION = 258,
    TOKEN_END = 259,
    TOKEN_KEY = 260,
    TOKEN_ASSIGN = 261,
    TOKEN_VALUE = 262,
    TOKEN_UNKNOWN = 263
};

struct yy_buffer_state
{
    FILE* yy_input_file;
    char* yy_ch_buf;
    char* yy_buf_pos;
    Int32 yy_buf_size;
    Int32 yy_n_chars;
    Int32 yy_is_our_buffer;
    Int32 yy_is_interactive;
    Int32 yy_at_bol;
    Int32 yy_fill_buffer;
    Int32 yy_buffer_status;
};

struct SMetaInfoToken
{
    CSwdlString mText;
};

extern SMetaInfoToken metaInfoToken;
extern Int32 metaInfoLine;
extern char const* metaInfoText;
extern Int32 metaInfoPosition;
extern Int32 metaInfoLength;

Int32 scanMetaInfoToken();
Int32 scanMetaInfo(CSwdlString* pToken, CASWDLMetaInfoParser* pParser);
void resetMetaInfoScanner();
Int32 parseMetaInfo(CASWDLMetaInfoParser* pParser);
void addMetaInfoLine(CASWDLMetaInfoParser* pParser, char const* pKey, char const* pValue);
void addMetaInfoSection(CASWDLMetaInfoParser* pParser, char const* pText);
void metaInfoError(char const* pText);

#endif
