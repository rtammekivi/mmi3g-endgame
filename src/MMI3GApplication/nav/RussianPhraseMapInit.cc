/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
#include "navRussianPhrases.h"

extern const PhraseMethod s_unknownRoadPhrase __asm__("d_094698fc");
extern const PhraseMethod s_roadPhraseMethod1 __asm__("d_09469904");
extern const PhraseMethod s_roadPhraseMethod10 __asm__("d_0946990c");
extern const PhraseMethod s_roadPhraseMethod15 __asm__("d_09469914");
extern const PhraseMethod s_roadPhraseMethod21 __asm__("d_0946991c");
extern const PhraseMethod s_roadPhraseMethod27 __asm__("d_09469924");
extern const PhraseMethod s_roadPhraseMethod33 __asm__("d_0946992c");
extern const PhraseMethod s_roadPhraseMethod45 __asm__("d_09469934");
extern const PhraseMethod s_roadPhraseMethod51 __asm__("d_0946993c");
extern const PhraseMethod s_roadPhraseMethod55 __asm__("d_09469944");
extern const PhraseMethod s_roadPhraseMethod69 __asm__("d_0946994c");
extern const PhraseMethod s_unknownManeuverPhrase __asm__("d_0946a6c0");
extern const PhraseMethod s_maneuverPhraseMethod134 __asm__("d_0946a6c8");
extern const PhraseMethod s_maneuverPhraseMethod117 __asm__("d_0946a6d0");
extern const PhraseMethod s_maneuverPhraseMethod140 __asm__("d_0946a6d8");
extern const PhraseMethod s_maneuverPhraseMethod125 __asm__("d_0946a6e0");
extern const PhraseMethod s_maneuverPhraseMethod129 __asm__("d_0946a6e8");
extern const PhraseMethod s_maneuverPhraseMethod121 __asm__("d_0946a6f0");
extern const PhraseMethod s_maneuverPhraseMethod1 __asm__("d_0946a6f8");
extern const PhraseMethod s_maneuverPhraseMethod5 __asm__("d_0946a700");
extern const PhraseMethod s_maneuverPhraseMethod6 __asm__("d_0946a708");
extern const PhraseMethod s_maneuverPhraseMethod10 __asm__("d_0946a710");
extern const PhraseMethod s_maneuverPhraseMethod12 __asm__("d_0946a718");
extern const PhraseMethod s_maneuverPhraseMethod15 __asm__("d_0946a720");
extern const PhraseMethod s_maneuverPhraseMethod23 __asm__("d_0946a728");
extern const PhraseMethod s_maneuverPhraseMethod31 __asm__("d_0946a730");
extern const PhraseMethod s_maneuverPhraseMethod40 __asm__("d_0946a738");
extern const PhraseMethod s_maneuverPhraseMethod44 __asm__("d_0946a740");
extern const PhraseMethod s_maneuverPhraseMethod48 __asm__("d_0946a748");
extern const PhraseMethod s_maneuverPhraseMethod64 __asm__("d_0946a750");
extern const PhraseMethod s_maneuverPhraseMethod68 __asm__("d_0946a758");
extern const PhraseMethod s_maneuverPhraseMethod88 __asm__("d_0946a760");
extern const PhraseMethod s_maneuverPhraseMethod60 __asm__("d_0946a768");
extern const PhraseMethod s_maneuverPhraseMethod52 __asm__("d_0946a770");
extern const PhraseMethod s_maneuverPhraseMethod56 __asm__("d_0946a778");
extern const PhraseMethod s_maneuverPhraseMethod82 __asm__("d_0946a780");
extern const PhraseMethod s_maneuverPhraseMethod76 __asm__("d_0946a788");
extern const PhraseMethod s_maneuverPhraseMethod92 __asm__("d_0946a790");
extern const PhraseMethod s_maneuverPhraseMethod113 __asm__("d_0946a798");

void setRoadPhrases(PhraseMethod *methods, int first, int last, PhraseMethod method) __asm__("FUN_082cf7e8");
void setManeuverPhrases(PhraseMethod *methods, int first, int last, PhraseMethod method) __asm__("FUN_082d10d0");

void initRoadPhrases(PhraseMethod *methods) __asm__("FUN_082cf818");
void initManeuverPhrases(PhraseMethod *methods) __asm__("FUN_082d1100");

void initRoadPhrases(PhraseMethod *methods)
{
    if (methods) {
        for (int i = 0; i < 75; i++) {
            methods[i] = 0;
        }
        setRoadPhrases(methods, 0, 0, s_unknownRoadPhrase);
        setRoadPhrases(methods, 74, 74, s_unknownRoadPhrase);
        setRoadPhrases(methods, 1, 9, s_roadPhraseMethod1);
        setRoadPhrases(methods, 10, 14, s_roadPhraseMethod10);
        setRoadPhrases(methods, 15, 20, s_roadPhraseMethod15);
        setRoadPhrases(methods, 21, 26, s_roadPhraseMethod21);
        setRoadPhrases(methods, 27, 32, s_roadPhraseMethod27);
        setRoadPhrases(methods, 33, 44, s_roadPhraseMethod33);
        setRoadPhrases(methods, 45, 50, s_roadPhraseMethod45);
        setRoadPhrases(methods, 51, 54, s_roadPhraseMethod51);
        setRoadPhrases(methods, 55, 68, s_roadPhraseMethod55);
        setRoadPhrases(methods, 69, 73, s_roadPhraseMethod69);
    }
}

void initManeuverPhrases(PhraseMethod *methods)
{
    if (methods) {
        for (int i = 0; i < 148; i++) {
            methods[i] = 0;
        }
        setManeuverPhrases(methods, 0, 0, s_unknownManeuverPhrase);
        setManeuverPhrases(methods, 147, 147, s_unknownManeuverPhrase);
        setManeuverPhrases(methods, 134, 139, s_maneuverPhraseMethod134);
        setManeuverPhrases(methods, 117, 120, s_maneuverPhraseMethod117);
        setManeuverPhrases(methods, 140, 146, s_maneuverPhraseMethod140);
        setManeuverPhrases(methods, 125, 128, s_maneuverPhraseMethod125);
        setManeuverPhrases(methods, 129, 133, s_maneuverPhraseMethod129);
        setManeuverPhrases(methods, 121, 124, s_maneuverPhraseMethod121);
        setManeuverPhrases(methods, 1, 4, s_maneuverPhraseMethod1);
        setManeuverPhrases(methods, 5, 5, s_maneuverPhraseMethod5);
        setManeuverPhrases(methods, 6, 9, s_maneuverPhraseMethod6);
        setManeuverPhrases(methods, 10, 11, s_maneuverPhraseMethod10);
        setManeuverPhrases(methods, 12, 14, s_maneuverPhraseMethod12);
        setManeuverPhrases(methods, 15, 22, s_maneuverPhraseMethod15);
        setManeuverPhrases(methods, 23, 30, s_maneuverPhraseMethod23);
        setManeuverPhrases(methods, 31, 39, s_maneuverPhraseMethod31);
        setManeuverPhrases(methods, 40, 43, s_maneuverPhraseMethod40);
        setManeuverPhrases(methods, 44, 47, s_maneuverPhraseMethod44);
        setManeuverPhrases(methods, 48, 51, s_maneuverPhraseMethod48);
        setManeuverPhrases(methods, 64, 67, s_maneuverPhraseMethod64);
        setManeuverPhrases(methods, 68, 75, s_maneuverPhraseMethod68);
        setManeuverPhrases(methods, 88, 91, s_maneuverPhraseMethod88);
        setManeuverPhrases(methods, 60, 63, s_maneuverPhraseMethod60);
        setManeuverPhrases(methods, 52, 55, s_maneuverPhraseMethod52);
        setManeuverPhrases(methods, 56, 59, s_maneuverPhraseMethod56);
        setManeuverPhrases(methods, 82, 87, s_maneuverPhraseMethod82);
        setManeuverPhrases(methods, 76, 81, s_maneuverPhraseMethod76);
        setManeuverPhrases(methods, 92, 112, s_maneuverPhraseMethod92);
        setManeuverPhrases(methods, 113, 116, s_maneuverPhraseMethod113);
    }
}
