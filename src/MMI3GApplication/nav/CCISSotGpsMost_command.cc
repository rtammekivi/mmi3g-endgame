/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/nav */
#include "SotTrace.h"
#include "CCISSotGpsMost.h"

int printText(char *text, unsigned int size, const char *format, ...) __asm__("FUN_08e85840");

extern const char s_logging[] __asm__("s_09925780");
extern const char s_static[] __asm__("s_09925790");
extern const char s_frequency[] __asm__("s_099257ac");
extern const char s_dummiesStarted[] __asm__("s_099257bc");
extern const char s_dummiesDone[] __asm__("s_099257d4");
extern const char s_speedCategory[] __asm__("s_099257f0");
extern const char s_unknown[] __asm__("s_09925810");

int CCISSotGpsMost::handleCommand(int id, const char *command, char *output, int size)
{
    int isSilent = !output;
    int isMissing = !command;
    if (isSilent || isMissing)
        return 0;
    *output = 0;
    int value;
    switch (command[4]) {
    case '0':
        printText(output, size, s_logging, m_isLogging);
        break;
    case '1':
        m_isLogging ^= 1;
        printText(output, size, s_logging, m_isLogging);
        break;
    case '2':
        sendSensorData(&m_position);
        sendPosition(&m_position);
        sendAttributes(&m_position);
        sendSatellites(&m_position);
        sendDilution(&m_position);
        sendDummyPosition();
        sendRealVelocity();
        break;
    case '3':
        value = command[5] - '0';
        m_isStatic = value;
        printText(output, size, s_static, m_isStatic);
        break;
    case '4':
        if (command[5] >= '0' && command[5] <= '9') {
            value = command[5] - '0';
            if (command[6] >= '0' && command[6] <= '9') {
                value = value * 10 + command[6] - '0';
                if (command[7] >= '0' && command[7] <= '9') {
                    value = value * 10 + command[7] - '0';
                    if (command[8] >= '0' && command[8] <= '9')
                        value = value * 10 + command[8] - '0';
                }
            }
            m_frequency = value;
        }
        printText(output, size, s_frequency, m_frequency);
        break;
    case '5':
        printText(output, size, s_dummiesStarted);
        sendDummies();
        printText(output, size, s_dummiesDone);
        break;
    case '6':
        if (command[5] >= '0' && command[5] <= '9') {
            value = command[5] - '0';
            if (value <= 8)
                m_speedCategory = value;
        }
        printText(output, size, s_speedCategory, (unsigned short)m_speedCategory);
        break;
    default:
        printText(output, size, s_unknown);
        break;
    }
    return 1;
}
