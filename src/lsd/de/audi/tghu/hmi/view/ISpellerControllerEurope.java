/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.hmi.view;

import de.audi.tghu.hmi.view.ISpellerController;
import de.audi.tghu.hmi.view.ISpellerRendererEurope;

public interface ISpellerControllerEurope
extends ISpellerController {
    public static final int TEXT_SPELLER = 0;
    public static final int PIN_SPELLER = 1;
    public static final int PHONE_SPELLER = 2;
    public static final int MATCH_SPELLER = 3;
    public static final int DTMF_SPELLER = 4;
    public static final int TEXT_LIST_SPELLER = 5;
    public static final int PASSWORD_SPELLER = 6;
    public static final int SEARCH_SPELLER = 7;
    public static final int IMPORT_SPELLER = 8;
    public static final int BLUETOOTH_SPELLER = 9;
    public static final int EXIT_OK = 0;
    public static final int EXIT_LIST = 1;
    public static final int EXIT_IMPORT = 2;
    public static final int EXIT_OPTIONS = 3;
    public static final int EXIT_SEARCH = 4;
    public static final int EXIT_MAX = 5;
    public static final int CONTROL_ARROW_LEFT = 0;
    public static final int CONTROL_ARROW_RIGHT = 1;
    public static final int CONTROL_SHIFT = 2;
    public static final int CONTROL_SPECIAL_CS = 3;
    public static final int CONTROL_SPACE = 4;
    public static final int CONTROL_CHARSET_TOGGLE = 5;
    public static final int CONTROL_EXIT = 6;
    public static final int CONTROL_DELETE = 7;
    public static final int CONTROL_MAILBOX = 8;
    public static final int LETTERS_UPPER_CASE = 1;
    public static final int LETTERS_LOWER_CASE = 2;
    public static final int SPECIAL_CHARS_UC = 4;
    public static final int SPECIAL_CHARS_LC = 8;
    public static final int DIGITS_LARGE = 16;
    public static final int DIGITS_SMALL = 32;
    public static final int DIGITS_SMALL_MAILBOX = 64;
    public static final int LETTERS = 3;
    public static final int SPECIAL = 12;
    public static final int DIGITS = 112;

    public void setSpellerRenderer(ISpellerRendererEurope var1);
}

