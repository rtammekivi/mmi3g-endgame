/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-builtin -Isrc/MMI3GApplication/nav */
#include "SotTrace.h"
#include "SotPositionQueue.h"

extern "C" unsigned int strlen(const char *text) __asm__("FUN_0804cc08");
extern "C" char *strcat(char *target, const char *source) __asm__("FUN_0804a8ec");
extern "C" char *strcpy(char *target, const char *source) __asm__("FUN_08048cd0");
int printText(char *text, unsigned int size, const char *format, ...) __asm__("FUN_08e85840");

extern const char s_nullPointer[] __asm__("s_099255a8");
extern const char s_capacity[] __asm__("s_09925620");
extern const char s_count[] __asm__("s_09925624");
extern const char s_position[] __asm__("s_0992562c");
extern const char s_printed[] __asm__("s_09925640");
extern const char s_cleared[] __asm__("s_09925650");
extern const char s_predicting[] __asm__("s_09925664");
extern const char s_plotting[] __asm__("s_09925680");
extern const char s_unknown[] __asm__("s_09925698");

int SotPositionQueue::handleCommand(int id, const char *command, char *output, int size)
{
    char text[32];
    int isMissing = !command;
    int isSilent = !output;
    if (isMissing || isSilent)
        return 0;
    *output = 0;
    switch (command[4]) {
    case '0':
        printText(text, sizeof(text), s_capacity, m_ring.capacity());
        if (strlen(text) < size - strlen(output) - 1)
            strcat(output, text);
        printText(text, sizeof(text), s_count, m_ring.count());
        if (strlen(text) < size - strlen(output) - 1)
            strcat(output, text);
        break;
    case '1': {
        int i = 0;
        int count = m_ring.capacity();
        for (; i < count; i++) {
            SNavPosition *position = m_ring.at(i);
            if (!position) {
                sotTrace(&sotError, s_nullPointer, 341);
                return 0;
            }
            sotTrace(&sotDebug, s_position, i, position->m_time, position->m_longitude, position->m_latitude);
        }
        printText(text, sizeof(text), s_printed, count);
        strcat(output, text);
        break;
    }
    case '2':
        m_ring.clear();
        if (strlen(s_cleared) < size - strlen(output) - 1)
            strcat(output, s_cleared);
        break;
    case '3':
        if (command[5] == '0')
            m_isPredicting = 0;
        else if (command[5] == '1')
            m_isPredicting = 1;
        printText(output, size - 1, s_predicting, m_isPredicting);
        break;
    case '4':
        if (command[5] == '0')
            m_plot.setEnabled(0);
        else if (command[5] == '1')
            m_plot.setEnabled(1);
        printText(output, size - 1, s_plotting, m_plot.isEnabled());
        break;
    default:
        if ((int)strlen(s_unknown) < size - 1)
            strcpy(output, s_unknown);
        return 0;
    }
    return 1;
}
