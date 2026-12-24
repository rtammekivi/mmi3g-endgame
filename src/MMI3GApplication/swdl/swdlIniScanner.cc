/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/swdl -fno-optimize-sibling-calls */
/* asmtree-syms: _Stdin=0x09a61190 _Stdout=0x09a61098 _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN12CASWDLStringC1Ev=0x08609ac0 _ZN12CASWDLStringC1EPKc=0x08609af8 _ZN12CASWDLStringC1ERKS_=0x08609b84 _ZN12CASWDLStringD1Ev=0x08609ae0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZdlPv=0x0807e414 _ZdaPv=0x0807e79c _Znwj=0x0807e738 _Znaj=0x0807e760 __udivsi3_i4=0x0804a33c _ZN11CSwdlStringC1EPKc=0x08609af8 _ZN11CSwdlStringD1Ev=0x08609ae0 memcpy=0x08049910 */
#include "CSwdlString.h"

struct FILE;

extern FILE standardInput __asm__("_Stdin");
extern FILE standardOutput __asm__("_Stdout");

typedef unsigned char YY_CHAR;
typedef int yy_state_type;

extern yy_state_type yy_start __asm__("d_09a39518");
extern yy_state_type yy_state_buf[] __asm__("d_09ce5870");
extern yy_state_type *yy_state_ptr __asm__("d_09cf5878");
extern char *yytext __asm__("d_09ce585c");
extern char *yy_c_buf_p __asm__("d_09a39510");
extern const int yy_ec[] __asm__("d_095ce0d4");
extern const int yy_meta[] __asm__("d_095cdfa8");
extern const short yy_base[] __asm__("d_095ce4d4");
extern const short yy_def[] __asm__("d_095cdfe0");
extern const short yy_nxt[] __asm__("d_095cdf0a");
extern const short yy_chk[] __asm__("d_095ce036");

struct yy_buffer_state {
    FILE *yy_input_file;
    char *yy_ch_buf;
    char *yy_buf_pos;
    int yy_buf_size;
    int yy_n_chars;
    int yy_is_our_buffer;
    int yy_is_interactive;
    int yy_at_bol;
    int yy_fill_buffer;
    int yy_buffer_status;
};

extern int yy_init __asm__("d_09a39514");
extern int yylineno __asm__("d_09a39500");
extern FILE *yyin __asm__("d_09a39508");
extern FILE *yyout __asm__("d_09a39504");
extern yy_buffer_state *yy_current_buffer __asm__("d_09a3950c");
extern int yyleng __asm__("d_09ce5860");
extern char yy_hold_char __asm__("d_09ce5864");
extern int yy_n_chars __asm__("d_09ce5868");
extern int yy_lp __asm__("d_09ce586c");
extern CSwdlString iniLval __asm__("d_09ce5844");
extern const char *inputText __asm__("d_09ce5850");
extern int inputPosition __asm__("d_09ce5854");
extern int inputLength __asm__("d_09ce5858");
extern const short yy_accept[] __asm__("d_095cdebc");
extern const short yy_acclist[] __asm__("d_095cde4c");
extern const char emptyValue[] __asm__("d_095ce5d4");
extern const char endOfBufferMissed[] __asm__("d_095ce5d8");
extern const char inputBufferOverflow[] __asm__("d_095ce610");
extern const char noActionFound[] __asm__("d_095ce658");

enum { YY_BUF_SIZE = 16384, YY_READ_BUF_SIZE = 8192, YY_MORE_ADJ = 0 };
enum { YY_BUFFER_NEW, YY_BUFFER_NORMAL, YY_BUFFER_EOF_PENDING };
enum { EOB_ACT_CONTINUE_SCAN, EOB_ACT_END_OF_FILE, EOB_ACT_LAST_MATCH };
enum { YY_END_OF_BUFFER = 16, YY_JAM_STATE = 37, YY_JAM_BASE = 64 };
enum { INITIAL, Section, Value };
enum { TokenSection = 258, TokenEnd = 259, TokenKey = 260, TokenAssign = 261, TokenValue = 262, TokenUnknown = 263 };

#define BEGIN yy_start = 1 + 2 *
#define YY_START ((yy_start - 1) / 2)
#define YY_STATE_EOF(state) (YY_END_OF_BUFFER + state + 1)

extern "C" void *memcpy(void *to, const void *from, unsigned size);
void yy_fatal_error(const char *text) __asm__("FUN_086e2574");
yy_buffer_state *yy_create_buffer(FILE *file, int size) __asm__("FUN_086e2590");
void yy_load_buffer_state() __asm__("FUN_086e2328");
void yyrestart(FILE *file) __asm__("FUN_086e2600");
int yylex() __asm__("FUN_086e264c");
yy_state_type yy_get_previous_state() __asm__("FUN_086e2370");

yy_state_type yy_get_previous_state()
{
    yy_state_type yy_current_state;
    char *yy_cp;

    yy_current_state = yy_start;
    yy_state_ptr = yy_state_buf;
    *yy_state_ptr++ = yy_current_state;

    for (yy_cp = yytext; yy_cp < yy_c_buf_p; ++yy_cp) {
        YY_CHAR yy_c = (*yy_cp ? yy_ec[(unsigned)(unsigned char)*yy_cp] : 1);
        while (yy_chk[yy_base[yy_current_state] + yy_c] != yy_current_state) {
            yy_current_state = (int)yy_def[yy_current_state];
            if (yy_current_state >= 38)
                yy_c = yy_meta[(unsigned)yy_c];
        }
        yy_current_state = yy_nxt[yy_base[yy_current_state] + (unsigned)yy_c];
        *yy_state_ptr++ = yy_current_state;
    }

    return yy_current_state;
}

static yy_state_type yy_try_NUL_trans(yy_state_type yy_current_state)
{
    int yy_is_jam;
    YY_CHAR yy_c = 1;

    while (yy_chk[yy_base[yy_current_state] + yy_c] != yy_current_state) {
        yy_current_state = (int)yy_def[yy_current_state];
        if (yy_current_state >= 38)
            yy_c = yy_meta[(unsigned)yy_c];
    }
    yy_current_state = yy_nxt[yy_base[yy_current_state] + (unsigned)yy_c];
    yy_is_jam = (yy_current_state == YY_JAM_STATE);
    if (!yy_is_jam)
        *yy_state_ptr++ = yy_current_state;

    return yy_is_jam ? 0 : yy_current_state;
}

static int yy_get_next_buffer()
{
    char *dest = yy_current_buffer->yy_ch_buf;
    char *source = yytext;
    int number_to_move, i;
    int ret_val;

    if (yy_c_buf_p > &yy_current_buffer->yy_ch_buf[yy_n_chars + 1])
        yy_fatal_error(endOfBufferMissed);

    if (yy_current_buffer->yy_fill_buffer == 0) {
        if (yy_c_buf_p - yytext - YY_MORE_ADJ == 1)
            return EOB_ACT_END_OF_FILE;
        else
            return EOB_ACT_LAST_MATCH;
    }

    number_to_move = (int)(yy_c_buf_p - yytext) - 1;

    for (i = 0; i < number_to_move; ++i)
        *(dest++) = *(source++);

    if (yy_current_buffer->yy_buffer_status == YY_BUFFER_EOF_PENDING)
        yy_current_buffer->yy_n_chars = yy_n_chars = 0;
    else {
        int num_to_read = yy_current_buffer->yy_buf_size - number_to_move - 1;

        while (num_to_read <= 0)
            yy_fatal_error(inputBufferOverflow);

        if (num_to_read > YY_READ_BUF_SIZE)
            num_to_read = YY_READ_BUF_SIZE;

        yy_n_chars = inputLength - inputPosition < num_to_read ? inputLength - inputPosition : num_to_read;
        if (yy_n_chars > 0) {
            memcpy(&yy_current_buffer->yy_ch_buf[number_to_move], inputText, yy_n_chars);
            inputPosition += yy_n_chars;
            inputText += yy_n_chars;
        }

        yy_current_buffer->yy_n_chars = yy_n_chars;
    }

    if (yy_n_chars == 0) {
        if (number_to_move == YY_MORE_ADJ) {
            ret_val = EOB_ACT_END_OF_FILE;
            yyrestart(yyin);
        } else {
            ret_val = EOB_ACT_LAST_MATCH;
            yy_current_buffer->yy_buffer_status = YY_BUFFER_EOF_PENDING;
        }
    } else
        ret_val = EOB_ACT_CONTINUE_SCAN;

    yy_n_chars += number_to_move;
    yy_current_buffer->yy_ch_buf[yy_n_chars] = 0;
    yy_current_buffer->yy_ch_buf[yy_n_chars + 1] = 0;

    yytext = &yy_current_buffer->yy_ch_buf[0];

    return ret_val;
}

int yylex()
{
    yy_state_type yy_current_state;
    char *yy_cp, *yy_bp;
    int yy_act;

    if (yy_init) {
        yy_init = 0;
        if (!yy_start)
            yy_start = 1;
        if (!yyin)
            yyin = &standardInput;
        if (!yyout)
            yyout = &standardOutput;
        if (!yy_current_buffer)
            yy_current_buffer = yy_create_buffer(yyin, YY_BUF_SIZE);
        yy_load_buffer_state();
    }

    while (1) {
        yy_cp = yy_c_buf_p;
        *yy_cp = yy_hold_char;
        yy_bp = yy_cp;

        yy_current_state = yy_start;
        yy_state_ptr = yy_state_buf;
        *yy_state_ptr++ = yy_current_state;
yy_match:
        do {
            YY_CHAR yy_c = yy_ec[(unsigned)(unsigned char)*yy_cp];
            while (yy_chk[yy_base[yy_current_state] + yy_c] != yy_current_state) {
                yy_current_state = (int)yy_def[yy_current_state];
                if (yy_current_state >= 38)
                    yy_c = yy_meta[(unsigned)yy_c];
            }
            yy_current_state = yy_nxt[yy_base[yy_current_state] + (unsigned)yy_c];
            *yy_state_ptr++ = yy_current_state;
            ++yy_cp;
        } while (yy_base[yy_current_state] != YY_JAM_BASE);

yy_find_action:
        yy_current_state = *--yy_state_ptr;
        yy_lp = yy_accept[yy_current_state];
        for (;;) {
            if (yy_lp && yy_lp < yy_accept[yy_current_state + 1]) {
                yy_act = yy_acclist[yy_lp];
                break;
            }
            --yy_cp;
            yy_current_state = *--yy_state_ptr;
            yy_lp = yy_accept[yy_current_state];
        }

        yytext = yy_bp;
        yyleng = (int)(yy_cp - yy_bp);
        yy_hold_char = *yy_cp;
        *yy_cp = 0;
        yy_c_buf_p = yy_cp;

        if (yy_act != YY_END_OF_BUFFER) {
            int yyl;
            for (yyl = 0; yyl < yyleng; ++yyl)
                if (yytext[yyl] == '\n')
                    ++yylineno;
        }

do_action:
        switch (yy_act) {
        case 1:
            break;
        case 2:
            break;
        case 3:
            break;
        case 4:
            iniLval = CSwdlString(yytext);
            return TokenValue;
        case 5:
            iniLval = CSwdlString(yytext);
            return TokenSection;
        case 6:
            iniLval = CSwdlString(yytext);
            return TokenKey;
        case 7:
            return TokenAssign;
        case 8:
            BEGIN Section;
            break;
        case 9:
            return TokenUnknown;
        case 10:
            iniLval = CSwdlString(yytext);
            BEGIN Value;
            break;
        case 11:
            iniLval = CSwdlString(emptyValue);
            BEGIN INITIAL;
            return TokenEnd;
        case 12:
            return TokenUnknown;
        case 13:
            BEGIN INITIAL;
            return TokenEnd;
        case 14:
            return TokenUnknown;
        case 15:
            break;
        case YY_STATE_EOF(INITIAL):
        case YY_STATE_EOF(Section):
        case YY_STATE_EOF(Value):
            return 0;

        case YY_END_OF_BUFFER: {
            int yy_amount_of_matched_text = (int)(yy_cp - yytext) - 1;

            *yy_cp = yy_hold_char;

            if (yy_current_buffer->yy_buffer_status == YY_BUFFER_NEW) {
                yy_n_chars = yy_current_buffer->yy_n_chars;
                yy_current_buffer->yy_input_file = yyin;
                yy_current_buffer->yy_buffer_status = YY_BUFFER_NORMAL;
            }

            if (yy_c_buf_p <= &yy_current_buffer->yy_ch_buf[yy_n_chars]) {
                yy_state_type yy_next_state;

                yy_c_buf_p = yytext + yy_amount_of_matched_text;

                yy_current_state = yy_get_previous_state();
                yy_next_state = yy_try_NUL_trans(yy_current_state);
                yy_bp = yytext + YY_MORE_ADJ;

                if (yy_next_state) {
                    yy_cp = ++yy_c_buf_p;
                    yy_current_state = yy_next_state;
                    goto yy_match;
                } else {
                    yy_cp = yy_c_buf_p;
                    goto yy_find_action;
                }
            } else
                switch (yy_get_next_buffer()) {
                case EOB_ACT_END_OF_FILE:
                    yy_c_buf_p = yytext + YY_MORE_ADJ;
                    yy_act = YY_STATE_EOF(YY_START);
                    goto do_action;

                case EOB_ACT_CONTINUE_SCAN:
                    yy_c_buf_p = yytext + yy_amount_of_matched_text;
                    yy_current_state = yy_get_previous_state();
                    yy_cp = yy_c_buf_p;
                    yy_bp = yytext + YY_MORE_ADJ;
                    goto yy_match;

                case EOB_ACT_LAST_MATCH:
                    yy_c_buf_p = &yy_current_buffer->yy_ch_buf[yy_n_chars];
                    yy_current_state = yy_get_previous_state();
                    yy_cp = yy_c_buf_p;
                    yy_bp = yytext + YY_MORE_ADJ;
                    goto yy_find_action;
                }
            break;
        }

        default:
            yy_fatal_error(noActionFound);
        }
    }
}
