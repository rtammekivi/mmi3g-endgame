/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-builtin -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/dev-irc/hb */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct HBOptions {
    int m_break;
    unsigned m_memTrace;
    unsigned m_dsiTrace;
    unsigned m_cyclicBoundCheckDelay;
    unsigned m_cyclicBoundCheckPriority;
};

extern int _argc;
extern char **_argv;

extern HBOptions s_optionValues __asm__("d_080752e0");
extern HBOptions *s_options __asm__("d_080752f4");

HBOptions *hbOptions() __asm__("FUN_0806ae44");


HBOptions *hbOptions()
{
    HBOptions *options = s_options;
    if (!options) {
        s_options = &s_optionValues;
        options = s_options;
        char **args = _argv;
        s_optionValues.m_break = 1;
        s_optionValues.m_memTrace = 1;
        s_optionValues.m_dsiTrace = 0;
        for (int i = 0; (i < _argc && args != 0) != 0 && args[i]; i++) {
            if (strcmp(args[i], "--nobreak") == 0)
                options->m_break = 0;
            else if (strncmp(args[i], "--memtrace=", 11) == 0) {
                unsigned value = 0;
                if (sscanf(args[i] + 11, "%u", &value) == 1 && value <= 15) {
                    if (value)
                        value |= 1;
                    options->m_memTrace = value;
                }
            } else if (strncmp(args[i], "--cyclicboundcheckdelay=", 24) == 0) {
                unsigned value = 0;
                if (sscanf(args[i] + 24, "%u", &value) == 1 && value >= 100)
                    options->m_cyclicBoundCheckDelay = value;
            } else if (strncmp(args[i], "--cyclicboundcheckpriority=", 27) == 0) {
                unsigned value = 0;
                if (sscanf(args[i] + 27, "%u", &value) == 1 && value && value <= 62)
                    options->m_cyclicBoundCheckPriority = value;
            } else if (strncmp(args[i], "--dsitrace=", 11) == 0) {
                unsigned value = 0;
                if (sscanf(args[i] + 11, "%u", &value) == 1 && value <= 7)
                    options->m_dsiTrace = value;
            }
        }
    }
    const char *text = getenv("MOCCA_MEMTRACE");
    if (text) {
        unsigned value = atoi(text);
        if (value <= 15) {
            if (value)
                value |= 1;
            options->m_memTrace = value;
        }
    }
    text = getenv("MOCCA_DSITRACE");
    if (text) {
        unsigned value = atoi(text);
        if (value <= 7)
            options->m_dsiTrace = value;
    }
    text = getenv("MOCCA_CYCLICBOUNDCHECKDELAY");
    if (text) {
        unsigned value = atoi(text);
        if (value >= 100)
            options->m_cyclicBoundCheckDelay = value;
    }
    text = getenv("MOCCA_CYCLICBOUNDCHECKPRIORTY");
    if (text) {
        unsigned value = atoi(text);
        if (value <= 62)
            options->m_cyclicBoundCheckPriority = value;
    }
    return options;
}
