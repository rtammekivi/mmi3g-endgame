/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.hmi.view.asia;

import de.audi.tghu.hmi.view.ISpellerController;
import de.audi.tghu.hmi.view.asia.ISpellerRendererJapan;

public interface ISpellerControllerJapan
extends ISpellerController {
    public static final int TEXT_SPELLER = 0;
    public static final int PIN_SPELLER = 1;
    public static final int PHONE_SPELLER = 2;
    public static final int MATCH_SPELLER_NAV = 3;
    public static final int MATCH_SPELLER_ADB = 4;
    public static final int PHONETIC_EDIT_SPELLER = 5;
    public static final int IP_SPELLER = 6;
    public static final int ZIP_PHONE_CHOME_SPELLER = 7;
    public static final int MAP_CODE_SPELLER = 8;
    public static final int CONTROL_HIKARO_TOGGLE = 0;
    public static final int CONTROL_ARROW_LEFT = 1;
    public static final int CONTROL_ARROW_RIGHT = 2;
    public static final int CONTROL_EXIT = 3;
    public static final int CONTROL_SHIFT = 4;
    public static final int CONTROL_SPACE = 5;
    public static final int CONTROL_DELETE = 6;
    public static final int CONTROL_NUM_LET_TOGGLE = 7;
    public static final int CONTROL_KANJI_CONV = 8;
    public static final int HIRAGANA = 1;
    public static final int KATAKANA = 2;
    public static final int LATIN_UPPER_CASE = 4;
    public static final int LATIN_LOWER_CASE = 8;
    public static final int ROMAJI_UPPER_CASE = 16;
    public static final int ROMAJI_LOWER_CASE = 32;
    public static final int DIGITS_LARGE = 64;
    public static final int DIGITS_SMALL = 128;
    public static final int DIGITS_SMALL_MAILBOX = 256;
    public static final int DIGITS_SMALL_MAP_CODE = 512;
    public static final int LETTERS = 3;
    public static final int LATIN = 12;
    public static final int ROMAJI = 48;
    public static final int DIGITS = 960;
    public static final int EXIT_OK = 0;
    public static final int EXIT_LIST = 1;
    public static final int EXIT_IMPORT = 2;
    public static final int EXIT_OPTIONS = 3;
    public static final int EXIT_SEARCH = 4;
    public static final int EXIT_MAX = 5;
    public static final int MODE_SPELLER = 0;
    public static final int MODE_KANJI_CONV = 1;

    public void setSpellerRenderer(ISpellerRendererJapan var1);

    public boolean isKanjiConversionActive();
}

