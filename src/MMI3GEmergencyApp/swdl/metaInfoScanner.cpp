#include "swdl/metaInfoScanner.hpp"

enum
{
    YY_BUF_SIZE = 16384
};

extern Int32 yy_init;
extern Int32 yy_n_chars;
extern FILE* yyin;
extern char* yytext;
extern char* yy_c_buf_p;
extern char yy_hold_char;
extern yy_buffer_state* yy_current_buffer;

SMetaInfoToken metaInfoToken;

void yy_load_buffer_state();
void yy_delete_buffer(yy_buffer_state* pBuffer);
yy_buffer_state* yy_create_buffer(FILE* pFile, Int32 size);
void yy_flush_buffer(yy_buffer_state* pBuffer);
void yy_init_buffer(yy_buffer_state* pBuffer, FILE* pFile);
void yy_fatal_error(char const* pText);

void yyrestart(FILE* pFile)
{
    if (yy_current_buffer == 0)
    {
        yy_current_buffer = yy_create_buffer(yyin, YY_BUF_SIZE);
    }
    yy_init_buffer(yy_current_buffer, pFile);
    yy_load_buffer_state();
}

void yy_load_buffer_state()
{
    yy_n_chars = yy_current_buffer->yy_n_chars;
    yytext = yy_c_buf_p = yy_current_buffer->yy_buf_pos;
    yyin = yy_current_buffer->yy_input_file;
    yy_hold_char = *yy_c_buf_p;
}

yy_buffer_state* yy_create_buffer(FILE* pFile, Int32 size)
{
    yy_buffer_state* pBuffer = new yy_buffer_state;
    if (pBuffer == 0)
    {
        yy_fatal_error("out of dynamic memory in yy_create_buffer()");
        return 0;
    }
    pBuffer->yy_buf_size = size;
    pBuffer->yy_ch_buf = new char[size + 2];
    if (pBuffer->yy_ch_buf == 0)
    {
        yy_fatal_error("out of dynamic memory in yy_create_buffer()");
    }
    pBuffer->yy_is_our_buffer = 1;
    yy_init_buffer(pBuffer, pFile);
    return pBuffer;
}

void yy_init_buffer(yy_buffer_state* pBuffer, FILE* pFile)
{
    if (pBuffer != 0)
    {
        yy_flush_buffer(pBuffer);
        pBuffer->yy_input_file = pFile;
        pBuffer->yy_fill_buffer = 1;
        pBuffer->yy_is_interactive = 0;
    }
}

void yy_flush_buffer(yy_buffer_state* pBuffer)
{
    if (pBuffer == 0)
    {
        return;
    }
    pBuffer->yy_n_chars = 0;
    pBuffer->yy_ch_buf[0] = 0;
    pBuffer->yy_ch_buf[1] = 0;
    pBuffer->yy_buf_pos = &pBuffer->yy_ch_buf[0];
    pBuffer->yy_at_bol = 1;
    pBuffer->yy_buffer_status = 0;
    if (pBuffer == yy_current_buffer)
    {
        yy_load_buffer_state();
    }
}

void yy_fatal_error(char const* pText)
{
    printf("%s\n", pText);
}

void resetMetaInfoScanner()
{
    yy_init = 1;
    yy_delete_buffer(yy_current_buffer);
    metaInfoToken.mText = CSwdlString();
}
