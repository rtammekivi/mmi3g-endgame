/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-crossjumping -Isrc/MMI3GApplication/nav */
void startTopic(int topic) __asm__("FUN_082a67ec");
int speakMessage(int message, int data) __asm__("FUN_082abd6c");
int speakAlternative(int message, int data) __asm__("FUN_082abdcc");

int speakTopic(void *caller, int kind, unsigned int topic) __asm__("FUN_082baba0");

int speakTopic(void *caller, int kind, unsigned int topic)
{
    int result = 0;
    if (kind == 1) {
        int message = 0;
        switch (topic) {
        case 1:
            message = 134;
            break;
        case 2:
            message = 135;
            break;
        case 3:
            message = 136;
            break;
        case 4:
            message = 137;
            break;
        case 5:
            message = 138;
            break;
        case 6:
            message = 139;
            break;
        }
        if (message)
            result = speakMessage(message, 0);
    } else if (kind == 2) {
        if (topic == 1) {
            startTopic(0);
            result = speakAlternative(2, 0);
        }
    }
    return result;
}
