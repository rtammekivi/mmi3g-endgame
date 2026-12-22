/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */

void initializeNavSpeech() __asm__("FUN_08e5abcc");
void initializeNavSpeechModule() __asm__("FUN_08e5ac10");

void initializeNavSpeechModule()
{
    initializeNavSpeech();
}
