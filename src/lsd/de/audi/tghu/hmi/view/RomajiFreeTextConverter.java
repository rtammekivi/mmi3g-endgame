/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.hmi.view;

import de.audi.tghu.hmi.view.AbstractWidget;

public class RomajiFreeTextConverter {
    public static final int CONVERSION_VALID_ROMAJI_INDEX = 0;
    public static final int CONVERSION_FULL_MATCH_KANAS = 1;
    public static final int HIRAGANA = 1;
    public static final int KATAKANA = 2;
    public static final int FORMAT_HIRAGANA = 1;
    public static final int FORMAT_KATAKANA = 2;
    public static final int FORMAT_HW_KATAKANA = 3;
    public static final int FORMAT_KANA = 4;
    public static final int AVAILABLE_DAKUTEN = 1;
    public static final int AVAILABLE_HANDAKUTEN = 2;
    public static final char DAKUTEN = '\u309b';
    public static final char HANDAKUTEN = '\u309c';
    public static final char DAKUTEN_HW_KATAKANA = '\uff9e';
    public static final char HANDAKUTEN_HW_KATAKANA = '\uff9f';
    private static final String STRING_AEIOU = "aeiou";
    private static final String STRING_AEIOUY = "aeiouy";
    private static final String STRING_ALL_CHARS = "abcdefghijklmnopqrstuvwxyz";
    private static final int UNICODE_HIRAGANA_KATAKANA_OFFSET = 96;
    private static final StringBuffer kanaConversionBuffer = new StringBuffer(64);

    public static final void convertRomajis(String string, String[] stringArray) {
        String string2 = STRING_ALL_CHARS;
        String string3 = null;
        int n = string.length();
        if (n > 0) {
            block0 : switch (string.charAt(0)) {
                case 'A': {
                    string3 = "\u3042";
                    break;
                }
                case 'B': {
                    if (n > 1) {
                        switch (string.charAt(1)) {
                            case 'A': {
                                string3 = "\u3070";
                                break block0;
                            }
                            case 'B': {
                                if (n > 2) {
                                    switch (string.charAt(2)) {
                                        case 'A': {
                                            string3 = "\u3063\u3070";
                                            break block0;
                                        }
                                        case 'E': {
                                            string3 = "\u3063\u3079";
                                            break block0;
                                        }
                                        case 'I': {
                                            string3 = "\u3063\u3073";
                                            break block0;
                                        }
                                        case 'O': {
                                            string3 = "\u3063\u307c";
                                            break block0;
                                        }
                                        case 'U': {
                                            string3 = "\u3063\u3076";
                                            break block0;
                                        }
                                        case 'Y': {
                                            if (n > 3) {
                                                switch (string.charAt(3)) {
                                                    case 'A': {
                                                        string3 = "\u3063\u3073\u3083";
                                                        break block0;
                                                    }
                                                    case 'E': {
                                                        string3 = "\u3063\u3073\u3047";
                                                        break block0;
                                                    }
                                                    case 'I': {
                                                        string3 = "\u3063\u3073\u3043";
                                                        break block0;
                                                    }
                                                    case 'O': {
                                                        string3 = "\u3063\u3073\u3087";
                                                        break block0;
                                                    }
                                                    case 'U': {
                                                        string3 = "\u3063\u3073\u3085";
                                                        break block0;
                                                    }
                                                }
                                                AbstractWidget.logChannel.log(10000, "SpellerControllerJapan#getValidRomajis unknown character sequence entered: %1", (Object)string);
                                                break block0;
                                            }
                                            string2 = STRING_AEIOU;
                                            break block0;
                                        }
                                    }
                                    AbstractWidget.logChannel.log(10000, "SpellerControllerJapan#getValidRomajis unknown character sequence entered: %1", (Object)string);
                                    break block0;
                                }
                                string2 = STRING_AEIOUY;
                                break block0;
                            }
                            case 'E': {
                                string3 = "\u3079";
                                break block0;
                            }
                            case 'I': {
                                string3 = "\u3073";
                                break block0;
                            }
                            case 'O': {
                                string3 = "\u307c";
                                break block0;
                            }
                            case 'U': {
                                string3 = "\u3076";
                                break block0;
                            }
                            case 'Y': {
                                if (n > 2) {
                                    switch (string.charAt(2)) {
                                        case 'A': {
                                            string3 = "\u3073\u3083";
                                            break block0;
                                        }
                                        case 'E': {
                                            string3 = "\u3073\u3047";
                                            break block0;
                                        }
                                        case 'I': {
                                            string3 = "\u3073\u3043";
                                            break block0;
                                        }
                                        case 'O': {
                                            string3 = "\u3073\u3087";
                                            break block0;
                                        }
                                        case 'U': {
                                            string3 = "\u3073\u3085";
                                            break block0;
                                        }
                                    }
                                    AbstractWidget.logChannel.log(10000, "SpellerControllerJapan#getValidRomajis unknown character sequence entered: %1", (Object)string);
                                    break block0;
                                }
                                string2 = STRING_AEIOU;
                                break block0;
                            }
                        }
                        AbstractWidget.logChannel.log(10000, "SpellerControllerJapan#getValidRomajis unknown character sequence entered: %1", (Object)string);
                        break;
                    }
                    string2 = "abeiouy";
                    break;
                }
                case 'C': {
                    if (n > 1) {
                        switch (string.charAt(1)) {
                            case 'A': {
                                string3 = "\u304b";
                                break block0;
                            }
                            case 'C': {
                                if (n > 2) {
                                    switch (string.charAt(2)) {
                                        case 'A': {
                                            string3 = "\u3063\u304b";
                                            break block0;
                                        }
                                        case 'E': {
                                            string3 = "\u3063\u305b";
                                            break block0;
                                        }
                                        case 'H': {
                                            if (n > 3) {
                                                switch (string.charAt(3)) {
                                                    case 'A': {
                                                        string3 = "\u3063\u3061\u3083";
                                                        break block0;
                                                    }
                                                    case 'E': {
                                                        string3 = "\u3063\u3061\u3047";
                                                        break block0;
                                                    }
                                                    case 'I': {
                                                        string3 = "\u3063\u3061";
                                                        break block0;
                                                    }
                                                    case 'O': {
                                                        string3 = "\u3063\u3061\u3087";
                                                        break block0;
                                                    }
                                                    case 'U': {
                                                        string3 = "\u3063\u3061\u3085";
                                                        break block0;
                                                    }
                                                }
                                                AbstractWidget.logChannel.log(10000, "SpellerControllerJapan#getValidRomajis unknown character sequence entered: %1", (Object)string);
                                                break block0;
                                            }
                                            string2 = STRING_AEIOU;
                                            break block0;
                                        }
                                        case 'I': {
                                            string3 = "\u3063\u3057";
                                            break block0;
                                        }
                                        case 'O': {
                                            string3 = "\u3063\u3053";
                                            break block0;
                                        }
                                        case 'U': {
                                            string3 = "\u3063\u304f";
                                            break block0;
                                        }
                                        case 'Y': {
                                            if (n > 3) {
                                                switch (string.charAt(3)) {
                                                    case 'A': {
                                                        string3 = "\u3063\u3061\u3083";
                                                        break block0;
                                                    }
                                                    case 'E': {
                                                        string3 = "\u3063\u3061\u3047";
                                                        break block0;
                                                    }
                                                    case 'I': {
                                                        string3 = "\u3063\u3061\u3043";
                                                        break block0;
                                                    }
                                                    case 'O': {
                                                        string3 = "\u3063\u3061\u3087";
                                                        break block0;
                                                    }
                                                    case 'U': {
                                                        string3 = "\u3063\u3061\u3085";
                                                        break block0;
                                                    }
                                                }
                                                AbstractWidget.logChannel.log(10000, "SpellerControllerJapan#getValidRomajis unknown character sequence entered: %1", (Object)string);
                                                break block0;
                                            }
                                            string2 = STRING_AEIOU;
                                            break block0;
                                        }
                                    }
                                    AbstractWidget.logChannel.log(10000, "SpellerControllerJapan#getValidRomajis unknown character sequence entered: %1", (Object)string);
                                    break block0;
                                }
                                string2 = "aehiouy";
                                break block0;
                            }
                            case 'E': {
                                string3 = "\u305b";
                                break block0;
                            }
                            case 'H': {
                                if (n > 2) {
                                    switch (string.charAt(2)) {
                                        case 'A': {
                                            string3 = "\u3061\u3083";
                                            break block0;
                                        }
                                        case 'E': {
                                            string3 = "\u3061\u3047";
                                            break block0;
                                        }
                                        case 'I': {
                                            string3 = "\u3061";
                                            break block0;
                                        }
                                        case 'O': {
                                            string3 = "\u3061\u3087";
                                            break block0;
                                        }
                                        case 'U': {
                                            string3 = "\u3061\u3085";
                                            break block0;
                                        }
                                    }
                                    AbstractWidget.logChannel.log(10000, "SpellerControllerJapan#getValidRomajis unknown character sequence entered: %1", (Object)string);
                                    break block0;
                                }
                                string2 = STRING_AEIOU;
                                break block0;
                            }
                            case 'I': {
                                string3 = "\u3057";
                                break block0;
                            }
                            case 'O': {
                                string3 = "\u3053";
                                break block0;
                            }
                            case 'U': {
                                string3 = "\u304f";
                                break block0;
                            }
                            case 'Y': {
                                if (n > 2) {
                                    switch (string.charAt(2)) {
                                        case 'A': {
                                            string3 = "\u3061\u3083";
                                            break block0;
                                        }
                                        case 'E': {
                                            string3 = "\u3061\u3047";
                                            break block0;
                                        }
                                        case 'I': {
                                            string3 = "\u3061\u3043";
                                            break block0;
                                        }
                                        case 'O': {
                                            string3 = "\u3061\u3087";
                                            break block0;
                                        }
                                        case 'U': {
                                            string3 = "\u3061\u3085";
                                            break block0;
                                        }
                                    }
                                    AbstractWidget.logChannel.log(10000, "SpellerControllerJapan#getValidRomajis unknown character sequence entered: %1", (Object)string);
                                    break block0;
                                }
                                string2 = STRING_AEIOU;
                                break block0;
                            }
                        }
                        AbstractWidget.logChannel.log(10000, "SpellerControllerJapan#getValidRomajis unknown character sequence entered: %1", (Object)string);
                        break;
                    }
                    string2 = "acehiouy";
                    break;
                }
                case 'D': {
                    if (n > 1) {
                        switch (string.charAt(1)) {
                            case 'A': {
                                string3 = "\u3060";
                                break block0;
                            }
                            case 'D': {
                                if (n > 2) {
                                    switch (string.charAt(2)) {
                                        case 'A': {
                                            string3 = "\u3063\u3060";
                                            break block0;
                                        }
                                        case 'E': {
                                            string3 = "\u3063\u3067";
                                            break block0;
                                        }
                                        case 'H': {
                                            if (n > 3) {
                                                switch (string.charAt(3)) {
                                                    case 'A': {
                                                        string3 = "\u3063\u3067\u3083";
                                                        break block0;
                                                    }
                                                    case 'E': {
                                                        string3 = "\u3063\u3067\u3047";
                                                        break block0;
                                                    }
                                                    case 'I': {
                                                        string3 = "\u3063\u3067\u3043";
                                                        break block0;
                                                    }
                                                    case 'O': {
                                                        string3 = "\u3063\u3067\u3087";
                                                        break block0;
                                                    }
                                                    case 'U': {
                                                        string3 = "\u3063\u3067\u3085";
                                                        break block0;
                                                    }
                                                }
                                                AbstractWidget.logChannel.log(10000, "SpellerControllerJapan#getValidRomajis unknown character sequence entered: %1", (Object)string);
                                                break block0;
                                            }
                                            string2 = STRING_AEIOU;
                                            break block0;
                                        }
                                        case 'I': {
                                            string3 = "\u3063\u3062";
                                            break block0;
                                        }
                                        case 'O': {
                                            string3 = "\u3063\u3069";
                                            break block0;
                                        }
                                        case 'U': {
                                            string3 = "\u3063\u3065";
                                            break block0;
                                        }
                                        case 'W': {
                                            if (n > 3) {
                                                switch (string.charAt(3)) {
                                                    case 'A': {
                                                        string3 = "\u3063\u3069\u3041";
                                                        break block0;
                                                    }
                                                    case 'E': {
                                                        string3 = "\u3063\u3069\u3047";
                                                        break block0;
                                                    }
                                                    case 'I': {
                                                        string3 = "\u3063\u3069\u3043";
                                                        break block0;
                                                    }
                                                    case 'O': {
                                                        string3 = "\u3063\u3069\u3049";
                                                        break block0;
                                                    }
                                                    case 'U': {
                                                        string3 = "\u3063\u3069\u3045";
                                                        break block0;
                                                    }
                                                }
                                                AbstractWidget.logChannel.log(10000, "SpellerControllerJapan#getValidRomajis unknown character sequence entered: %1", (Object)string);
                                                break block0;
                                            }
                                            string2 = STRING_AEIOU;
                                            break block0;
                                        }
                                        case 'Y': {
                                            if (n > 3) {
                                                switch (string.charAt(3)) {
                                                    case 'A': {
                                                        string3 = "\u3063\u3062\u3083";
                                                        break block0;
                                                    }
                                                    case 'E': {
                                                        string3 = "\u3063\u3062\u3047";
                                                        break block0;
                                                    }
                                                    case 'I': {
                                                        string3 = "\u3063\u3062\u3043";
                                                        break block0;
                                                    }
                                                    case 'O': {
                                                        string3 = "\u3063\u3062\u3087";
                                                        break block0;
                                                    }
                                                    case 'U': {
                                                        string3 = "\u3063\u3062\u3085";
                                                        break block0;
                                                    }
                                                }
                                                AbstractWidget.logChannel.log(10000, "SpellerControllerJapan#getValidRomajis unknown character sequence entered: %1", (Object)string);
                                                break block0;
                                            }
                                            string2 = STRING_AEIOU;
                                            break block0;
                                        }
                                    }
                                    AbstractWidget.logChannel.log(10000, "SpellerControllerJapan#getValidRomajis unknown character sequence entered: %1", (Object)string);
                                    break block0;
                                }
                                string2 = "aehiouwy";
                                break block0;
                            }
                            case 'E': {
                                string3 = "\u3079";
                                break block0;
                            }
                            case 'H': {
                                string3 = "\u3073";
                                break block0;
                            }
                            case 'I': {
                                string3 = "\u3062";
                                break block0;
                            }
                            case 'O': {
                                string3 = "\u3069";
                                break block0;
                            }
                            case 'U': {
                                string3 = "\u3065";
                                break block0;
                            }
                            case 'W': {
                                if (n > 2) {
                                    switch (string.charAt(2)) {
                                        case 'A': {
                                            string3 = "\u3069\u3041";
                                            break block0;
                                        }
                                        case 'E': {
                                            string3 = "\u3069\u3047";
                                            break block0;
                                        }
                                        case 'I': {
                                            string3 = "\u3069\u3043";
                                            break block0;
                                        }
                                        case 'O': {
                                            string3 = "\u3069\u3049";
                                            break block0;
                                        }
                                        case 'U': {
                                            string3 = "\u3069\u3045";
                                            break block0;
                                        }
                                    }
                                    AbstractWidget.logChannel.log(10000, "SpellerControllerJapan#getValidRomajis unknown character sequence entered: %1", (Object)string);
                                    break block0;
                                }
                                string2 = STRING_AEIOU;
                                break block0;
                            }
                            case 'Y': {
                                if (n > 2) {
                                    switch (string.charAt(2)) {
                                        case 'A': {
                                            string3 = "\u3062\u3083";
                                            break block0;
                                        }
                                        case 'E': {
                                            string3 = "\u3062\u3047";
                                            break block0;
                                        }
                                        case 'I': {
                                            string3 = "\u3062\u3043";
                                            break block0;
                                        }
                                        case 'O': {
                                            string3 = "\u3062\u3087";
                                            break block0;
                                        }
                                        case 'U': {
                                            string3 = "\u3062\u3085";
                                            break block0;
                                        }
                                    }
                                    AbstractWidget.logChannel.log(10000, "SpellerControllerJapan#getValidRomajis unknown character sequence entered: %1", (Object)string);
                                    break block0;
                                }
                                string2 = STRING_AEIOU;
                                break block0;
                            }
                        }
                        AbstractWidget.logChannel.log(10000, "SpellerControllerJapan#getValidRomajis unknown character sequence entered: %1", (Object)string);
                        break;
                    }
                    string2 = "adehiouwy";
                    break;
                }
                case 'E': {
                    string3 = "\u3048";
                    break;
                }
                case 'F': {
                    if (n > 1) {
                        switch (string.charAt(1)) {
                            case 'A': {
                                string3 = "\u3075\u3041";
                                break block0;
                            }
                            case 'E': {
                                string3 = "\u3075\u3047";
                                break block0;
                            }
                            case 'F': {
                                if (n > 2) {
                                    switch (string.charAt(2)) {
                                        case 'A': {
                                            string3 = "\u3063\u3075\u3041";
                                            break block0;
                                        }
                                        case 'E': {
                                            string3 = "\u3063\u3075\u3047";
                                            break block0;
                                        }
                                        case 'I': {
                                            string3 = "\u3063\u3075\u3043";
                                            break block0;
                                        }
                                        case 'O': {
                                            string3 = "\u3063\u3075\u3049";
                                            break block0;
                                        }
                                        case 'U': {
                                            string3 = "\u3063\u3075";
                                            break block0;
                                        }
                                        case 'W': {
                                            if (n > 3) {
                                                switch (string.charAt(3)) {
                                                    case 'A': {
                                                        string3 = "\u3063\u3075\u3041";
                                                        break block0;
                                                    }
                                                    case 'E': {
                                                        string3 = "\u3063\u3075\u3047";
                                                        break block0;
                                                    }
                                                    case 'I': {
                                                        string3 = "\u3063\u3075\u3043";
                                                        break block0;
                                                    }
                                                    case 'O': {
                                                        string3 = "\u3063\u3075\u3049";
                                                        break block0;
                                                    }
                                                    case 'U': {
                                                        string3 = "\u3063\u3075\u3045";
                                                        break block0;
                                                    }
                                                }
                                                AbstractWidget.logChannel.log(10000, "SpellerControllerJapan#getValidRomajis unknown character sequence entered: %1", (Object)string);
                                                break block0;
                                            }
                                            string2 = STRING_AEIOU;
                                            break block0;
                                        }
                                        case 'Y': {
                                            if (n > 3) {
                                                switch (string.charAt(3)) {
                                                    case 'A': {
                                                        string3 = "\u3063\u3075\u3083";
                                                        break block0;
                                                    }
                                                    case 'E': {
                                                        string3 = "\u3063\u3075\u3047";
                                                        break block0;
                                                    }
                                                    case 'I': {
                                                        string3 = "\u3063\u3075\u3043";
                                                        break block0;
                                                    }
                                                    case 'O': {
                                                        string3 = "\u3063\u3075\u3087";
                                                        break block0;
                                                    }
                                                    case 'U': {
                                                        string3 = "\u3063\u3075\u3085";
                                                        break block0;
                                                    }
                                                }
                                                AbstractWidget.logChannel.log(10000, "SpellerControllerJapan#getValidRomajis unknown character sequence entered: %1", (Object)string);
                                                break block0;
                                            }
                                            string2 = STRING_AEIOU;
                                            break block0;
                                        }
                                    }
                                    AbstractWidget.logChannel.log(10000, "SpellerControllerJapan#getValidRomajis unknown character sequence entered: %1", (Object)string);
                                    break block0;
                                }
                                string2 = "aeiouwy";
                                break block0;
                            }
                            case 'I': {
                                string3 = "\u3075\u3047";
                                break block0;
                            }
                            case 'O': {
                                string3 = "\u3075\u3049";
                                break block0;
                            }
                            case 'U': {
                                string3 = "\u3075";
                                break block0;
                            }
                            case 'W': {
                                if (n > 2) {
                                    switch (string.charAt(2)) {
                                        case 'A': {
                                            string3 = "\u3075\u3041";
                                            break block0;
                                        }
                                        case 'E': {
                                            string3 = "\u3075\u3047";
                                            break block0;
                                        }
                                        case 'I': {
                                            string3 = "\u3075\u3043";
                                            break block0;
                                        }
                                        case 'O': {
                                            string3 = "\u3075\u3049";
                                            break block0;
                                        }
                                        case 'U': {
                                            string3 = "\u3075\u3045";
                                            break block0;
                                        }
                                    }
                                    AbstractWidget.logChannel.log(10000, "SpellerControllerJapan#getValidRomajis unknown character sequence entered: %1", (Object)string);
                                    break block0;
                                }
                                string2 = STRING_AEIOU;
                                break block0;
                            }
                            case 'Y': {
                                if (n > 2) {
                                    switch (string.charAt(2)) {
                                        case 'A': {
                                            string3 = "\u3075\u3083";
                                            break block0;
                                        }
                                        case 'E': {
                                            string3 = "\u3075\u3047";
                                            break block0;
                                        }
                                        case 'I': {
                                            string3 = "\u3075\u3043";
                                            break block0;
                                        }
                                        case 'O': {
                                            string3 = "\u3075\u3087";
                                            break block0;
                                        }
                                        case 'U': {
                                            string3 = "\u3075\u3085";
                                            break block0;
                                        }
                                    }
                                    AbstractWidget.logChannel.log(10000, "SpellerControllerJapan#getValidRomajis unknown character sequence entered: %1", (Object)string);
                                    break block0;
                                }
                                string2 = STRING_AEIOU;
                                break block0;
                            }
                        }
                        AbstractWidget.logChannel.log(10000, "SpellerControllerJapan#getValidRomajis unknown character sequence entered: %1", (Object)string);
                        break;
                    }
                    string2 = "aefiouwy";
                    break;
                }
                case 'G': {
                    if (n > 1) {
                        switch (string.charAt(1)) {
                            case 'A': {
                                string3 = "\u304c";
                                break block0;
                            }
                            case 'E': {
                                string3 = "\u3052";
                                break block0;
                            }
                            case 'G': {
                                if (n > 2) {
                                    switch (string.charAt(2)) {
                                        case 'A': {
                                            string3 = "\u3063\u304c";
                                            break block0;
                                        }
                                        case 'E': {
                                            string3 = "\u3063\u3052";
                                            break block0;
                                        }
                                        case 'I': {
                                            string3 = "\u3063\u304e";
                                            break block0;
                                        }
                                        case 'O': {
                                            string3 = "\u3063\u3054";
                                            break block0;
                                        }
                                        case 'U': {
                                            string3 = "\u3063\u3050";
                                            break block0;
                                        }
                                        case 'W': {
                                            if (n > 3) {
                                                switch (string.charAt(3)) {
                                                    case 'A': {
                                                        string3 = "\u3063\u3050\u3041";
                                                        break block0;
                                                    }
                                                    case 'E': {
                                                        string3 = "\u3063\u3050\u3047";
                                                        break block0;
                                                    }
                                                    case 'I': {
                                                        string3 = "\u3063\u3050\u3043";
                                                        break block0;
                                                    }
                                                    case 'O': {
                                                        string3 = "\u3063\u3050\u3049";
                                                        break block0;
                                                    }
                                                    case 'U': {
                                                        string3 = "\u3063\u3050\u3045";
                                                        break block0;
                                                    }
                                                }
                                                AbstractWidget.logChannel.log(10000, "SpellerControllerJapan#getValidRomajis unknown character sequence entered: %1", (Object)string);
                                                break block0;
                                            }
                                            string2 = STRING_AEIOU;
                                            break block0;
                                        }
                                        case 'Y': {
                                            if (n > 3) {
                                                switch (string.charAt(3)) {
                                                    case 'A': {
                                                        string3 = "\u3063\u304e\u3083";
                                                        break block0;
                                                    }
                                                    case 'E': {
                                                        string3 = "\u3063\u304e\u3047";
                                                        break block0;
                                                    }
                                                    case 'I': {
                                                        string3 = "\u3063\u304e\u3043";
                                                        break block0;
                                                    }
                                                    case 'O': {
                                                        string3 = "\u3063\u304e\u3087";
                                                        break block0;
                                                    }
                                                    case 'U': {
                                                        string3 = "\u3063\u304e\u3085";
                                                        break block0;
                                                    }
                                                }
                                                AbstractWidget.logChannel.log(10000, "SpellerControllerJapan#getValidRomajis unknown character sequence entered: %1", (Object)string);
                                                break block0;
                                            }
                                            string2 = STRING_AEIOU;
                                            break block0;
                                        }
                                    }
                                    AbstractWidget.logChannel.log(10000, "SpellerControllerJapan#getValidRomajis unknown character sequence entered: %1", (Object)string);
                                    break block0;
                                }
                                string2 = "aeiouwy";
                                break block0;
                            }
                            case 'I': {
                                string3 = "\u304e";
                                break block0;
                            }
                            case 'O': {
                                string3 = "\u3054";
                                break block0;
                            }
                            case 'U': {
                                string3 = "\u3050";
                                break block0;
                            }
                            case 'W': {
                                if (n > 3) {
                                    switch (string.charAt(3)) {
                                        case 'A': {
                                            string3 = "\u3050\u3041";
                                            break block0;
                                        }
                                        case 'E': {
                                            string3 = "\u3050\u3047";
                                            break block0;
                                        }
                                        case 'I': {
                                            string3 = "\u3050\u3043";
                                            break block0;
                                        }
                                        case 'O': {
                                            string3 = "\u3050\u3049";
                                            break block0;
                                        }
                                        case 'U': {
                                            string3 = "\u3050\u3045";
                                            break block0;
                                        }
                                    }
                                    AbstractWidget.logChannel.log(10000, "SpellerControllerJapan#getValidRomajis unknown character sequence entered: %1", (Object)string);
                                    break block0;
                                }
                                string2 = STRING_AEIOU;
                                break block0;
                            }
                            case 'Y': {
                                if (n > 2) {
                                    switch (string.charAt(2)) {
                                        case 'A': {
                                            string3 = "\u304e\u3083";
                                            break block0;
                                        }
                                        case 'E': {
                                            string3 = "\u304e\u3047";
                                            break block0;
                                        }
                                        case 'I': {
                                            string3 = "\u304e\u3043";
                                            break block0;
                                        }
                                        case 'O': {
                                            string3 = "\u304e\u3087";
                                            break block0;
                                        }
                                        case 'U': {
                                            string3 = "\u304e\u3085";
                                            break block0;
                                        }
                                    }
                                    AbstractWidget.logChannel.log(10000, "SpellerControllerJapan#getValidRomajis unknown character sequence entered: %1", (Object)string);
                                    break block0;
                                }
                                string2 = STRING_AEIOU;
                                break block0;
                            }
                        }
                        AbstractWidget.logChannel.log(10000, "SpellerControllerJapan#getValidRomajis unknown character sequence entered: %1", (Object)string);
                        break;
                    }
                    string2 = "aegiouwy";
                    break;
                }
                case 'H': {
                    if (n > 1) {
                        switch (string.charAt(1)) {
                            case 'A': {
                                string3 = "\u306f";
                                break block0;
                            }
                            case 'E': {
                                string3 = "\u3078";
                                break block0;
                            }
                            case 'H': {
                                if (n > 2) {
                                    switch (string.charAt(2)) {
                                        case 'A': {
                                            string3 = "\u3063\u306f";
                                            break block0;
                                        }
                                        case 'E': {
                                            string3 = "\u3063\u3078";
                                            break block0;
                                        }
                                        case 'I': {
                                            string3 = "\u3063\u3072";
                                            break block0;
                                        }
                                        case 'O': {
                                            string3 = "\u3063\u307b";
                                            break block0;
                                        }
                                        case 'U': {
                                            string3 = "\u3063\u3075";
                                            break block0;
                                        }
                                        case 'Y': {
                                            if (n > 3) {
                                                switch (string.charAt(3)) {
                                                    case 'A': {
                                                        string3 = "\u3063\u3072\u3083";
                                                        break block0;
                                                    }
                                                    case 'E': {
                                                        string3 = "\u3063\u3072\u3047";
                                                        break block0;
                                                    }
                                                    case 'I': {
                                                        string3 = "\u3063\u3072\u3043";
                                                        break block0;
                                                    }
                                                    case 'O': {
                                                        string3 = "\u3063\u3072\u3087";
                                                        break block0;
                                                    }
                                                    case 'U': {
                                                        string3 = "\u3063\u3072\u3085";
                                                        break block0;
                                                    }
                                                }
                                                AbstractWidget.logChannel.log(10000, "SpellerControllerJapan#getValidRomajis unknown character sequence entered: %1", (Object)string);
                                                break block0;
                                            }
                                            string2 = STRING_AEIOU;
                                            break block0;
                                        }
                                    }
                                    AbstractWidget.logChannel.log(10000, "SpellerControllerJapan#getValidRomajis unknown character sequence entered: %1", (Object)string);
                                    break block0;
                                }
                                string2 = STRING_AEIOUY;
                                break block0;
                            }
                            case 'I': {
                                string3 = "\u3072";
                                break block0;
                            }
                            case 'O': {
                                string3 = "\u307b";
                                break block0;
                            }
                            case 'U': {
                                string3 = "\u3075";
                                break block0;
                            }
                            case 'Y': {
                                if (n > 2) {
                                    switch (string.charAt(2)) {
                                        case 'A': {
                                            string3 = "\u3072\u3083";
                                            break block0;
                                        }
                                        case 'E': {
                                            string3 = "\u3072\u3047";
                                            break block0;
                                        }
                                        case 'I': {
                                            string3 = "\u3072\u3043";
                                            break block0;
                                        }
                                        case 'O': {
                                            string3 = "\u3072\u3087";
                                            break block0;
                                        }
                                        case 'U': {
                                            string3 = "\u3072\u3085";
                                            break block0;
                                        }
                                    }
                                    AbstractWidget.logChannel.log(10000, "SpellerControllerJapan#getValidRomajis unknown character sequence entered: %1", (Object)string);
                                    break block0;
                                }
                                string2 = STRING_AEIOU;
                                break block0;
                            }
                        }
                        AbstractWidget.logChannel.log(10000, "SpellerControllerJapan#getValidRomajis unknown character sequence entered: %1", (Object)string);
                        break;
                    }
                    string2 = "aehiouy";
                    break;
                }
                case 'I': {
                    string3 = "\u3044";
                    break;
                }
                case 'J': {
                    if (n > 1) {
                        switch (string.charAt(1)) {
                            case 'A': {
                                string3 = "\u3058\u3083";
                                break block0;
                            }
                            case 'E': {
                                string3 = "\u3058\u3047";
                                break block0;
                            }
                            case 'I': {
                                string3 = "\u3058";
                                break block0;
                            }
                            case 'J': {
                                if (n > 2) {
                                    switch (string.charAt(2)) {
                                        case 'A': {
                                            string3 = "\u3063\u3058\u3083";
                                            break block0;
                                        }
                                        case 'E': {
                                            string3 = "\u3063\u3058\u3047";
                                            break block0;
                                        }
                                        case 'I': {
                                            string3 = "\u3063\u3058";
                                            break block0;
                                        }
                                        case 'O': {
                                            string3 = "\u3063\u3058\u3087";
                                            break block0;
                                        }
                                        case 'U': {
                                            string3 = "\u3063\u3058\u3085";
                                            break block0;
                                        }
                                        case 'Y': {
                                            if (n > 3) {
                                                switch (string.charAt(3)) {
                                                    case 'A': {
                                                        string3 = "\u3063\u3058\u3083";
                                                        break block0;
                                                    }
                                                    case 'E': {
                                                        string3 = "\u3063\u3058\u3047";
                                                        break block0;
                                                    }
                                                    case 'I': {
                                                        string3 = "\u3063\u3058\u3043";
                                                        break block0;
                                                    }
                                                    case 'O': {
                                                        string3 = "\u3063\u3058\u3087";
                                                        break block0;
                                                    }
                                                    case 'U': {
                                                        string3 = "\u3063\u3058\u3085";
                                                        break block0;
                                                    }
                                                }
                                                AbstractWidget.logChannel.log(10000, "SpellerControllerJapan#getValidRomajis unknown character sequence entered: %1", (Object)string);
                                                break block0;
                                            }
                                            string2 = STRING_AEIOU;
                                            break block0;
                                        }
                                    }
                                    AbstractWidget.logChannel.log(10000, "SpellerControllerJapan#getValidRomajis unknown character sequence entered: %1", (Object)string);
                                    break block0;
                                }
                                string2 = STRING_AEIOUY;
                                break block0;
                            }
                            case 'O': {
                                string3 = "\u3058\u3087";
                                break block0;
                            }
                            case 'U': {
                                string3 = "\u3058\u3085";
                                break block0;
                            }
                            case 'Y': {
                                if (n > 2) {
                                    switch (string.charAt(2)) {
                                        case 'A': {
                                            string3 = "\u3058\u3083";
                                            break block0;
                                        }
                                        case 'E': {
                                            string3 = "\u3058\u3047";
                                            break block0;
                                        }
                                        case 'I': {
                                            string3 = "\u3058\u3043";
                                            break block0;
                                        }
                                        case 'O': {
                                            string3 = "\u3058\u3087";
                                            break block0;
                                        }
                                        case 'U': {
                                            string3 = "\u3058\u3085";
                                            break block0;
                                        }
                                    }
                                    AbstractWidget.logChannel.log(10000, "SpellerControllerJapan#getValidRomajis unknown character sequence entered: %1", (Object)string);
                                    break block0;
                                }
                                string2 = STRING_AEIOU;
                                break block0;
                            }
                        }
                        AbstractWidget.logChannel.log(10000, "SpellerControllerJapan#getValidRomajis unknown character sequence entered: %1", (Object)string);
                        break;
                    }
                    string2 = "aeijouy";
                    break;
                }
                case 'K': {
                    if (n > 1) {
                        switch (string.charAt(1)) {
                            case 'A': {
                                string3 = "\u304b";
                                break block0;
                            }
                            case 'E': {
                                string3 = "\u3051";
                                break block0;
                            }
                            case 'I': {
                                string3 = "\u304d";
                                break block0;
                            }
                            case 'K': {
                                if (n > 2) {
                                    switch (string.charAt(2)) {
                                        case 'A': {
                                            string3 = "\u3063\u304b";
                                            break block0;
                                        }
                                        case 'E': {
                                            string3 = "\u3063\u3051";
                                            break block0;
                                        }
                                        case 'I': {
                                            string3 = "\u3063\u304d";
                                            break block0;
                                        }
                                        case 'O': {
                                            string3 = "\u3063\u3053";
                                            break block0;
                                        }
                                        case 'U': {
                                            string3 = "\u3063\u304f";
                                            break block0;
                                        }
                                        case 'W': {
                                            string3 = "\u3063\u304f\u3041";
                                            break block0;
                                        }
                                        case 'Y': {
                                            if (n > 3) {
                                                switch (string.charAt(3)) {
                                                    case 'A': {
                                                        string3 = "\u3063\u304d\u3083";
                                                        break block0;
                                                    }
                                                    case 'E': {
                                                        string3 = "\u3063\u304d\u3047";
                                                        break block0;
                                                    }
                                                    case 'I': {
                                                        string3 = "\u3063\u304d\u3043";
                                                        break block0;
                                                    }
                                                    case 'O': {
                                                        string3 = "\u3063\u304d\u3087";
                                                        break block0;
                                                    }
                                                    case 'U': {
                                                        string3 = "\u3063\u304d\u3085";
                                                        break block0;
                                                    }
                                                }
                                                AbstractWidget.logChannel.log(10000, "SpellerControllerJapan#getValidRomajis unknown character sequence entered: %1", (Object)string);
                                                break block0;
                                            }
                                            string2 = STRING_AEIOU;
                                            break block0;
                                        }
                                    }
                                    AbstractWidget.logChannel.log(10000, "SpellerControllerJapan#getValidRomajis unknown character sequence entered: %1", (Object)string);
                                    break block0;
                                }
                                string2 = "aeiouwy";
                                break block0;
                            }
                            case 'O': {
                                string3 = "\u3053";
                                break block0;
                            }
                            case 'U': {
                                string3 = "\u304f";
                                break block0;
                            }
                            case 'W': {
                                string3 = "\u304f\u3041";
                                break block0;
                            }
                            case 'Y': {
                                if (n > 2) {
                                    switch (string.charAt(2)) {
                                        case 'A': {
                                            string3 = "\u304d\u3083";
                                            break block0;
                                        }
                                        case 'E': {
                                            string3 = "\u304d\u3047";
                                            break block0;
                                        }
                                        case 'I': {
                                            string3 = "\u304d\u3043";
                                            break block0;
                                        }
                                        case 'O': {
                                            string3 = "\u304d\u3087";
                                            break block0;
                                        }
                                        case 'U': {
                                            string3 = "\u304d\u3085";
                                            break block0;
                                        }
                                    }
                                    AbstractWidget.logChannel.log(10000, "SpellerControllerJapan#getValidRomajis unknown character sequence entered: %1", (Object)string);
                                    break block0;
                                }
                                string2 = STRING_AEIOU;
                                break block0;
                            }
                        }
                        AbstractWidget.logChannel.log(10000, "SpellerControllerJapan#getValidRomajis unknown character sequence entered: %1", (Object)string);
                        break;
                    }
                    string2 = "aeikouwy";
                    break;
                }
                case 'L': {
                    if (n > 1) {
                        switch (string.charAt(1)) {
                            case 'A': {
                                string3 = "\u3041";
                                break block0;
                            }
                            case 'E': {
                                string3 = "\u3047";
                                break block0;
                            }
                            case 'I': {
                                string3 = "\u3043";
                                break block0;
                            }
                            case 'K': {
                                if (n > 2) {
                                    switch (string.charAt(2)) {
                                        case 'A': {
                                            string3 = "\u30f5";
                                            break block0;
                                        }
                                        case 'E': {
                                            string3 = "\u30f6";
                                            break block0;
                                        }
                                    }
                                    AbstractWidget.logChannel.log(10000, "SpellerControllerJapan#getValidRomajis unknown character sequence entered: %1", (Object)string);
                                    break block0;
                                }
                                string2 = "ae";
                                break block0;
                            }
                            case 'L': {
                                if (n > 2) {
                                    switch (string.charAt(2)) {
                                        case 'A': {
                                            string3 = "\u3063\u3041";
                                            break block0;
                                        }
                                        case 'E': {
                                            string3 = "\u3063\u3047";
                                            break block0;
                                        }
                                        case 'I': {
                                            string3 = "\u3063\u3043";
                                            break block0;
                                        }
                                        case 'K': {
                                            if (n > 3) {
                                                switch (string.charAt(3)) {
                                                    case 'A': {
                                                        string3 = "\u3063\u30f5";
                                                        break block0;
                                                    }
                                                    case 'E': {
                                                        string3 = "\u3063\u30f6";
                                                        break block0;
                                                    }
                                                }
                                                AbstractWidget.logChannel.log(10000, "SpellerControllerJapan#getValidRomajis unknown character sequence entered: %1", (Object)string);
                                                break block0;
                                            }
                                            string2 = "ae";
                                            break block0;
                                        }
                                        case 'O': {
                                            string3 = "\u3063\u3049";
                                            break block0;
                                        }
                                        case 'T': {
                                            string3 = "\u3063\u3063";
                                            break block0;
                                        }
                                        case 'U': {
                                            string3 = "\u3063\u3045";
                                            break block0;
                                        }
                                        case 'Y': {
                                            if (n > 3) {
                                                switch (string.charAt(3)) {
                                                    case 'A': {
                                                        string3 = "\u3063\u3083";
                                                        break block0;
                                                    }
                                                    case 'E': {
                                                        string3 = "\u3063\u3047";
                                                        break block0;
                                                    }
                                                    case 'I': {
                                                        string3 = "\u3063\u3043";
                                                        break block0;
                                                    }
                                                    case 'O': {
                                                        string3 = "\u3063\u3087";
                                                        break block0;
                                                    }
                                                    case 'U': {
                                                        string3 = "\u3063\u3085";
                                                        break block0;
                                                    }
                                                }
                                                AbstractWidget.logChannel.log(10000, "SpellerControllerJapan#getValidRomajis unknown character sequence entered: %1", (Object)string);
                                                break block0;
                                            }
                                            string2 = STRING_AEIOU;
                                            break block0;
                                        }
                                    }
                                    AbstractWidget.logChannel.log(10000, "SpellerControllerJapan#getValidRomajis unknown character sequence entered: %1", (Object)string);
                                    break block0;
                                }
                                string2 = "aeikotuy";
                                break block0;
                            }
                            case 'O': {
                                string3 = "\u3049";
                                break block0;
                            }
                            case 'T': {
                                string3 = "\u3063";
                                break block0;
                            }
                            case 'U': {
                                string3 = "\u3045";
                                break block0;
                            }
                            case 'Y': {
                                if (n > 2) {
                                    switch (string.charAt(2)) {
                                        case 'A': {
                                            string3 = "\u3083";
                                            break block0;
                                        }
                                        case 'E': {
                                            string3 = "\u3047";
                                            break block0;
                                        }
                                        case 'I': {
                                            string3 = "\u3043";
                                            break block0;
                                        }
                                        case 'O': {
                                            string3 = "\u3087";
                                            break block0;
                                        }
                                        case 'U': {
                                            string3 = "\u3085";
                                            break block0;
                                        }
                                    }
                                    AbstractWidget.logChannel.log(10000, "SpellerControllerJapan#getValidRomajis unknown character sequence entered: %1", (Object)string);
                                    break block0;
                                }
                                string2 = STRING_AEIOU;
                                break block0;
                            }
                        }
                        AbstractWidget.logChannel.log(10000, "SpellerControllerJapan#getValidRomajis unknown character sequence entered: %1", (Object)string);
                        break;
                    }
                    string2 = "aeiklotuy";
                    break;
                }
                case 'M': {
                    if (n > 1) {
                        switch (string.charAt(1)) {
                            case 'A': {
                                string3 = "\u307e";
                                break block0;
                            }
                            case 'E': {
                                string3 = "\u3081";
                                break block0;
                            }
                            case 'I': {
                                string3 = "\u307f";
                                break block0;
                            }
                            case 'M': {
                                if (n > 2) {
                                    switch (string.charAt(2)) {
                                        case 'A': {
                                            string3 = "\u3063\u307e";
                                            break block0;
                                        }
                                        case 'E': {
                                            string3 = "\u3063\u3081";
                                            break block0;
                                        }
                                        case 'I': {
                                            string3 = "\u3063\u307f";
                                            break block0;
                                        }
                                        case 'O': {
                                            string3 = "\u3063\u3082";
                                            break block0;
                                        }
                                        case 'U': {
                                            string3 = "\u3063\u3080";
                                            break block0;
                                        }
                                        case 'Y': {
                                            if (n > 3) {
                                                switch (string.charAt(3)) {
                                                    case 'A': {
                                                        string3 = "\u3063\u307f\u3083";
                                                        break block0;
                                                    }
                                                    case 'E': {
                                                        string3 = "\u3063\u307f\u3047";
                                                        break block0;
                                                    }
                                                    case 'I': {
                                                        string3 = "\u3063\u307f\u3043";
                                                        break block0;
                                                    }
                                                    case 'O': {
                                                        string3 = "\u3063\u307f\u3087";
                                                        break block0;
                                                    }
                                                    case 'U': {
                                                        string3 = "\u3063\u307f\u3085";
                                                        break block0;
                                                    }
                                                }
                                                AbstractWidget.logChannel.log(10000, "SpellerControllerJapan#getValidRomajis unknown character sequence entered: %1", (Object)string);
                                                break block0;
                                            }
                                            string2 = STRING_AEIOU;
                                            break block0;
                                        }
                                    }
                                    AbstractWidget.logChannel.log(10000, "SpellerControllerJapan#getValidRomajis unknown character sequence entered: %1", (Object)string);
                                    break block0;
                                }
                                string2 = STRING_AEIOUY;
                                break block0;
                            }
                            case 'O': {
                                string3 = "\u3082";
                                break block0;
                            }
                            case 'U': {
                                string3 = "\u3080";
                                break block0;
                            }
                            case 'Y': {
                                if (n > 2) {
                                    switch (string.charAt(2)) {
                                        case 'A': {
                                            string3 = "\u307f\u3083";
                                            break block0;
                                        }
                                        case 'E': {
                                            string3 = "\u307f\u3047";
                                            break block0;
                                        }
                                        case 'I': {
                                            string3 = "\u307f\u3043";
                                            break block0;
                                        }
                                        case 'O': {
                                            string3 = "\u307f\u3087";
                                            break block0;
                                        }
                                        case 'U': {
                                            string3 = "\u307f\u3085";
                                            break block0;
                                        }
                                    }
                                    AbstractWidget.logChannel.log(10000, "SpellerControllerJapan#getValidRomajis unknown character sequence entered: %1", (Object)string);
                                    break block0;
                                }
                                string2 = STRING_AEIOU;
                                break block0;
                            }
                        }
                        AbstractWidget.logChannel.log(10000, "SpellerControllerJapan#getValidRomajis unknown character sequence entered: %1", (Object)string);
                        break;
                    }
                    string2 = "aeimouy";
                    break;
                }
                case 'N': {
                    if (n > 1) {
                        switch (string.charAt(1)) {
                            case 'A': {
                                string3 = "\u306a";
                                break block0;
                            }
                            case 'E': {
                                string3 = "\u306d";
                                break block0;
                            }
                            case 'I': {
                                string3 = "\u306b";
                                break block0;
                            }
                            case 'N': {
                                string3 = "\u3093";
                                break block0;
                            }
                            case 'O': {
                                string3 = "\u306e";
                                break block0;
                            }
                            case 'U': {
                                string3 = "\u306c";
                                break block0;
                            }
                            case 'Y': {
                                if (n > 2) {
                                    switch (string.charAt(2)) {
                                        case 'A': {
                                            string3 = "\u306b\u3083";
                                            break block0;
                                        }
                                        case 'E': {
                                            string3 = "\u306b\u3047";
                                            break block0;
                                        }
                                        case 'I': {
                                            string3 = "\u306b\u3043";
                                            break block0;
                                        }
                                        case 'O': {
                                            string3 = "\u306b\u3087";
                                            break block0;
                                        }
                                        case 'U': {
                                            string3 = "\u306b\u3085";
                                            break block0;
                                        }
                                    }
                                    AbstractWidget.logChannel.log(10000, "SpellerControllerJapan#getValidRomajis unknown character sequence entered: %1", (Object)string);
                                    break block0;
                                }
                                string2 = STRING_AEIOU;
                                break block0;
                            }
                        }
                        AbstractWidget.logChannel.log(10000, "SpellerControllerJapan#getValidRomajis unknown character sequence entered: %1", (Object)string);
                        break;
                    }
                    string2 = "aeinouy'";
                    break;
                }
                case 'O': {
                    string3 = "\u304a";
                    break;
                }
                case 'P': {
                    if (n > 1) {
                        switch (string.charAt(1)) {
                            case 'A': {
                                string3 = "\u3071";
                                break block0;
                            }
                            case 'E': {
                                string3 = "\u307a";
                                break block0;
                            }
                            case 'I': {
                                string3 = "\u3074";
                                break block0;
                            }
                            case 'O': {
                                string3 = "\u307d";
                                break block0;
                            }
                            case 'P': {
                                if (n > 2) {
                                    switch (string.charAt(2)) {
                                        case 'A': {
                                            string3 = "\u3063\u3071";
                                            break block0;
                                        }
                                        case 'E': {
                                            string3 = "\u3063\u307a";
                                            break block0;
                                        }
                                        case 'I': {
                                            string3 = "\u3063\u3074";
                                            break block0;
                                        }
                                        case 'O': {
                                            string3 = "\u3063\u307d";
                                            break block0;
                                        }
                                        case 'U': {
                                            string3 = "\u3063\u3077";
                                            break block0;
                                        }
                                        case 'Y': {
                                            if (n > 3) {
                                                switch (string.charAt(3)) {
                                                    case 'A': {
                                                        string3 = "\u3063\u3074\u3083";
                                                        break block0;
                                                    }
                                                    case 'E': {
                                                        string3 = "\u3063\u3074\u3047";
                                                        break block0;
                                                    }
                                                    case 'I': {
                                                        string3 = "\u3063\u3074\u3043";
                                                        break block0;
                                                    }
                                                    case 'O': {
                                                        string3 = "\u3063\u3074\u3087";
                                                        break block0;
                                                    }
                                                    case 'U': {
                                                        string3 = "\u3063\u3074\u3085";
                                                        break block0;
                                                    }
                                                }
                                                AbstractWidget.logChannel.log(10000, "SpellerControllerJapan#getValidRomajis unknown character sequence entered: %1", (Object)string);
                                                break block0;
                                            }
                                            string2 = STRING_AEIOU;
                                            break block0;
                                        }
                                    }
                                    AbstractWidget.logChannel.log(10000, "SpellerControllerJapan#getValidRomajis unknown character sequence entered: %1", (Object)string);
                                    break block0;
                                }
                                string2 = STRING_AEIOUY;
                                break block0;
                            }
                            case 'U': {
                                string3 = "\u3077";
                                break block0;
                            }
                            case 'Y': {
                                if (n > 2) {
                                    switch (string.charAt(2)) {
                                        case 'A': {
                                            string3 = "\u3074\u3083";
                                            break block0;
                                        }
                                        case 'E': {
                                            string3 = "\u3074\u3047";
                                            break block0;
                                        }
                                        case 'I': {
                                            string3 = "\u3074\u3043";
                                            break block0;
                                        }
                                        case 'O': {
                                            string3 = "\u3074\u3087";
                                            break block0;
                                        }
                                        case 'U': {
                                            string3 = "\u3074\u3085";
                                            break block0;
                                        }
                                    }
                                    AbstractWidget.logChannel.log(10000, "SpellerControllerJapan#getValidRomajis unknown character sequence entered: %1", (Object)string);
                                    break block0;
                                }
                                string2 = STRING_AEIOU;
                                break block0;
                            }
                        }
                        AbstractWidget.logChannel.log(10000, "SpellerControllerJapan#getValidRomajis unknown character sequence entered: %1", (Object)string);
                        break;
                    }
                    string2 = "aeiopuy";
                    break;
                }
                case 'Q': {
                    if (n > 1) {
                        switch (string.charAt(1)) {
                            case 'A': {
                                string3 = "\u304f\u3041";
                                break block0;
                            }
                            case 'E': {
                                string3 = "\u304f\u3047";
                                break block0;
                            }
                            case 'I': {
                                string3 = "\u304f\u3043";
                                break block0;
                            }
                            case 'O': {
                                string3 = "\u304f\u3049";
                                break block0;
                            }
                            case 'Q': {
                                if (n > 2) {
                                    switch (string.charAt(2)) {
                                        case 'A': {
                                            string3 = "\u3063\u304f\u3041";
                                            break block0;
                                        }
                                        case 'E': {
                                            string3 = "\u3063\u304f\u3047";
                                            break block0;
                                        }
                                        case 'I': {
                                            string3 = "\u3063\u304f\u3043";
                                            break block0;
                                        }
                                        case 'O': {
                                            string3 = "\u3063\u304f\u3049";
                                            break block0;
                                        }
                                        case 'U': {
                                            string3 = "\u3063\u304f";
                                            break block0;
                                        }
                                        case 'W': {
                                            if (n > 3) {
                                                switch (string.charAt(3)) {
                                                    case 'A': {
                                                        string3 = "\u3063\u304f\u3041";
                                                        break block0;
                                                    }
                                                    case 'E': {
                                                        string3 = "\u3063\u304f\u3047";
                                                        break block0;
                                                    }
                                                    case 'I': {
                                                        string3 = "\u3063\u304f\u3043";
                                                        break block0;
                                                    }
                                                    case 'O': {
                                                        string3 = "\u3063\u304f\u3049";
                                                        break block0;
                                                    }
                                                    case 'U': {
                                                        string3 = "\u3063\u304f\u3045";
                                                        break block0;
                                                    }
                                                }
                                                AbstractWidget.logChannel.log(10000, "SpellerControllerJapan#getValidRomajis unknown character sequence entered: %1", (Object)string);
                                                break block0;
                                            }
                                            string2 = STRING_AEIOU;
                                            break block0;
                                        }
                                        case 'Y': {
                                            if (n > 3) {
                                                switch (string.charAt(3)) {
                                                    case 'A': {
                                                        string3 = "\u3063\u304f\u3083";
                                                        break block0;
                                                    }
                                                    case 'E': {
                                                        string3 = "\u3063\u304f\u3047";
                                                        break block0;
                                                    }
                                                    case 'I': {
                                                        string3 = "\u3063\u304f\u3043";
                                                        break block0;
                                                    }
                                                    case 'O': {
                                                        string3 = "\u3063\u304f\u3087";
                                                        break block0;
                                                    }
                                                    case 'U': {
                                                        string3 = "\u3063\u304f\u3085";
                                                        break block0;
                                                    }
                                                }
                                                AbstractWidget.logChannel.log(10000, "SpellerControllerJapan#getValidRomajis unknown character sequence entered: %1", (Object)string);
                                                break block0;
                                            }
                                            string2 = STRING_AEIOU;
                                            break block0;
                                        }
                                    }
                                    AbstractWidget.logChannel.log(10000, "SpellerControllerJapan#getValidRomajis unknown character sequence entered: %1", (Object)string);
                                    break block0;
                                }
                                string2 = "aeiouwy";
                                break block0;
                            }
                            case 'U': {
                                string3 = "\u304f";
                                break block0;
                            }
                            case 'W': {
                                if (n > 2) {
                                    switch (string.charAt(2)) {
                                        case 'A': {
                                            string3 = "\u304f\u3041";
                                            break block0;
                                        }
                                        case 'E': {
                                            string3 = "\u304f\u3047";
                                            break block0;
                                        }
                                        case 'I': {
                                            string3 = "\u304f\u3043";
                                            break block0;
                                        }
                                        case 'O': {
                                            string3 = "\u304f\u3049";
                                            break block0;
                                        }
                                        case 'U': {
                                            string3 = "\u304f\u3045";
                                            break block0;
                                        }
                                    }
                                    AbstractWidget.logChannel.log(10000, "SpellerControllerJapan#getValidRomajis unknown character sequence entered: %1", (Object)string);
                                    break block0;
                                }
                                string2 = STRING_AEIOU;
                                break block0;
                            }
                            case 'Y': {
                                if (n > 2) {
                                    switch (string.charAt(2)) {
                                        case 'A': {
                                            string3 = "\u304f\u3083";
                                            break block0;
                                        }
                                        case 'E': {
                                            string3 = "\u304f\u3047";
                                            break block0;
                                        }
                                        case 'I': {
                                            string3 = "\u304f\u3043";
                                            break block0;
                                        }
                                        case 'O': {
                                            string3 = "\u304f\u3087";
                                            break block0;
                                        }
                                        case 'U': {
                                            string3 = "\u304f\u3085";
                                            break block0;
                                        }
                                    }
                                    AbstractWidget.logChannel.log(10000, "SpellerControllerJapan#getValidRomajis unknown character sequence entered: %1", (Object)string);
                                    break block0;
                                }
                                string2 = STRING_AEIOU;
                                break block0;
                            }
                        }
                        AbstractWidget.logChannel.log(10000, "SpellerControllerJapan#getValidRomajis unknown character sequence entered: %1", (Object)string);
                        break;
                    }
                    string2 = "aeioquwy";
                    break;
                }
                case 'R': {
                    if (n > 1) {
                        switch (string.charAt(1)) {
                            case 'A': {
                                string3 = "\u3089";
                                break block0;
                            }
                            case 'E': {
                                string3 = "\u308c";
                                break block0;
                            }
                            case 'I': {
                                string3 = "\u308a";
                                break block0;
                            }
                            case 'O': {
                                string3 = "\u308d";
                                break block0;
                            }
                            case 'R': {
                                if (n > 2) {
                                    switch (string.charAt(2)) {
                                        case 'A': {
                                            string3 = "\u3063\u3089";
                                            break block0;
                                        }
                                        case 'E': {
                                            string3 = "\u3063\u308c";
                                            break block0;
                                        }
                                        case 'I': {
                                            string3 = "\u3063\u308a";
                                            break block0;
                                        }
                                        case 'O': {
                                            string3 = "\u3063\u308d";
                                            break block0;
                                        }
                                        case 'U': {
                                            string3 = "\u3063\u308b";
                                            break block0;
                                        }
                                        case 'Y': {
                                            if (n > 3) {
                                                switch (string.charAt(3)) {
                                                    case 'A': {
                                                        string3 = "\u3063\u308a\u3083";
                                                        break block0;
                                                    }
                                                    case 'E': {
                                                        string3 = "\u3063\u308a\u3047";
                                                        break block0;
                                                    }
                                                    case 'I': {
                                                        string3 = "\u3063\u308a\u3043";
                                                        break block0;
                                                    }
                                                    case 'O': {
                                                        string3 = "\u3063\u308a\u3087";
                                                        break block0;
                                                    }
                                                    case 'U': {
                                                        string3 = "\u3063\u308a\u3085";
                                                        break block0;
                                                    }
                                                }
                                                AbstractWidget.logChannel.log(10000, "SpellerControllerJapan#getValidRomajis unknown character sequence entered: %1", (Object)string);
                                                break block0;
                                            }
                                            string2 = STRING_AEIOU;
                                            break block0;
                                        }
                                    }
                                    AbstractWidget.logChannel.log(10000, "SpellerControllerJapan#getValidRomajis unknown character sequence entered: %1", (Object)string);
                                    break block0;
                                }
                                string2 = STRING_AEIOUY;
                                break block0;
                            }
                            case 'U': {
                                string3 = "\u308b";
                                break block0;
                            }
                            case 'Y': {
                                if (n > 2) {
                                    switch (string.charAt(2)) {
                                        case 'A': {
                                            string3 = "\u308a\u3083";
                                            break block0;
                                        }
                                        case 'E': {
                                            string3 = "\u308a\u3047";
                                            break block0;
                                        }
                                        case 'I': {
                                            string3 = "\u308a\u3043";
                                            break block0;
                                        }
                                        case 'O': {
                                            string3 = "\u308a\u3087";
                                            break block0;
                                        }
                                        case 'U': {
                                            string3 = "\u308a\u3085";
                                            break block0;
                                        }
                                    }
                                    AbstractWidget.logChannel.log(10000, "SpellerControllerJapan#getValidRomajis unknown character sequence entered: %1", (Object)string);
                                    break block0;
                                }
                                string2 = STRING_AEIOU;
                                break block0;
                            }
                        }
                        AbstractWidget.logChannel.log(10000, "SpellerControllerJapan#getValidRomajis unknown character sequence entered: %1", (Object)string);
                        break;
                    }
                    string2 = "aeioruy";
                    break;
                }
                case 'S': {
                    if (n > 1) {
                        switch (string.charAt(1)) {
                            case 'A': {
                                string3 = "\u3055";
                                break block0;
                            }
                            case 'E': {
                                string3 = "\u305b";
                                break block0;
                            }
                            case 'H': {
                                if (n > 2) {
                                    switch (string.charAt(2)) {
                                        case 'A': {
                                            string3 = "\u3057\u3083";
                                            break block0;
                                        }
                                        case 'E': {
                                            string3 = "\u304f\u3047";
                                            break block0;
                                        }
                                        case 'I': {
                                            string3 = "\u304f\u3043";
                                            break block0;
                                        }
                                        case 'O': {
                                            string3 = "\u304f\u3049";
                                            break block0;
                                        }
                                        case 'U': {
                                            string3 = "\u304f\u3045";
                                            break block0;
                                        }
                                    }
                                    AbstractWidget.logChannel.log(10000, "SpellerControllerJapan#getValidRomajis unknown character sequence entered: %1", (Object)string);
                                    break block0;
                                }
                                string2 = STRING_AEIOU;
                                break block0;
                            }
                            case 'I': {
                                string3 = "\u3057";
                                break block0;
                            }
                            case 'O': {
                                string3 = "\u305d";
                                break block0;
                            }
                            case 'S': {
                                if (n > 2) {
                                    switch (string.charAt(2)) {
                                        case 'A': {
                                            string3 = "\u3063\u3055";
                                            break block0;
                                        }
                                        case 'E': {
                                            string3 = "\u3063\u305b";
                                            break block0;
                                        }
                                        case 'H': {
                                            if (n > 3) {
                                                switch (string.charAt(3)) {
                                                    case 'A': {
                                                        string3 = "\u3063\u3057\u3083";
                                                        break block0;
                                                    }
                                                    case 'E': {
                                                        string3 = "\u3063\u3057\u3047";
                                                        break block0;
                                                    }
                                                    case 'I': {
                                                        string3 = "\u3063\u3057";
                                                        break block0;
                                                    }
                                                    case 'O': {
                                                        string3 = "\u3063\u3057\u3087";
                                                        break block0;
                                                    }
                                                    case 'U': {
                                                        string3 = "\u3063\u3057\u3085";
                                                        break block0;
                                                    }
                                                }
                                                AbstractWidget.logChannel.log(10000, "SpellerControllerJapan#getValidRomajis unknown character sequence entered: %1", (Object)string);
                                                break block0;
                                            }
                                            string2 = STRING_AEIOU;
                                            break block0;
                                        }
                                        case 'I': {
                                            string3 = "\u3063\u3057";
                                            break block0;
                                        }
                                        case 'O': {
                                            string3 = "\u3063\u305d";
                                            break block0;
                                        }
                                        case 'U': {
                                            string3 = "\u3063\u3059";
                                            break block0;
                                        }
                                        case 'W': {
                                            if (n > 3) {
                                                switch (string.charAt(3)) {
                                                    case 'A': {
                                                        string3 = "\u3063\u3059\u3041";
                                                        break block0;
                                                    }
                                                    case 'E': {
                                                        string3 = "\u3063\u3059\u3047";
                                                        break block0;
                                                    }
                                                    case 'I': {
                                                        string3 = "\u3063\u3059\u3043";
                                                        break block0;
                                                    }
                                                    case 'O': {
                                                        string3 = "\u3063\u3059\u3049";
                                                        break block0;
                                                    }
                                                    case 'U': {
                                                        string3 = "\u3063\u3059\u3045";
                                                        break block0;
                                                    }
                                                }
                                                AbstractWidget.logChannel.log(10000, "SpellerControllerJapan#getValidRomajis unknown character sequence entered: %1", (Object)string);
                                                break block0;
                                            }
                                            string2 = STRING_AEIOU;
                                            break block0;
                                        }
                                        case 'Y': {
                                            if (n > 3) {
                                                switch (string.charAt(3)) {
                                                    case 'A': {
                                                        string3 = "\u3063\u3057\u3083";
                                                        break block0;
                                                    }
                                                    case 'E': {
                                                        string3 = "\u3063\u3057\u3047";
                                                        break block0;
                                                    }
                                                    case 'I': {
                                                        string3 = "\u3063\u3057\u3043";
                                                        break block0;
                                                    }
                                                    case 'O': {
                                                        string3 = "\u3063\u3057\u3087";
                                                        break block0;
                                                    }
                                                    case 'U': {
                                                        string3 = "\u3063\u3057\u3085";
                                                        break block0;
                                                    }
                                                }
                                                AbstractWidget.logChannel.log(10000, "SpellerControllerJapan#getValidRomajis unknown character sequence entered: %1", (Object)string);
                                                break block0;
                                            }
                                            string2 = STRING_AEIOU;
                                            break block0;
                                        }
                                    }
                                    AbstractWidget.logChannel.log(10000, "SpellerControllerJapan#getValidRomajis unknown character sequence entered: %1", (Object)string);
                                    break block0;
                                }
                                string2 = "aehiouwy";
                                break block0;
                            }
                            case 'U': {
                                string3 = "\u3059";
                                break block0;
                            }
                            case 'W': {
                                if (n > 2) {
                                    switch (string.charAt(2)) {
                                        case 'A': {
                                            string3 = "\u3059\u3041";
                                            break block0;
                                        }
                                        case 'E': {
                                            string3 = "\u3059\u3047";
                                            break block0;
                                        }
                                        case 'I': {
                                            string3 = "\u3059\u3043";
                                            break block0;
                                        }
                                        case 'O': {
                                            string3 = "\u3059\u3049";
                                            break block0;
                                        }
                                        case 'U': {
                                            string3 = "\u3059\u3045";
                                            break block0;
                                        }
                                    }
                                    AbstractWidget.logChannel.log(10000, "SpellerControllerJapan#getValidRomajis unknown character sequence entered: %1", (Object)string);
                                    break block0;
                                }
                                string2 = STRING_AEIOU;
                                break block0;
                            }
                            case 'Y': {
                                if (n > 2) {
                                    switch (string.charAt(2)) {
                                        case 'A': {
                                            string3 = "\u3057\u3083";
                                            break block0;
                                        }
                                        case 'E': {
                                            string3 = "\u3057\u3047";
                                            break block0;
                                        }
                                        case 'I': {
                                            string3 = "\u3057\u3043";
                                            break block0;
                                        }
                                        case 'O': {
                                            string3 = "\u3057\u3087";
                                            break block0;
                                        }
                                        case 'U': {
                                            string3 = "\u3057\u3085";
                                            break block0;
                                        }
                                    }
                                    AbstractWidget.logChannel.log(10000, "SpellerControllerJapan#getValidRomajis unknown character sequence entered: %1", (Object)string);
                                    break block0;
                                }
                                string2 = STRING_AEIOU;
                                break block0;
                            }
                        }
                        AbstractWidget.logChannel.log(10000, "SpellerControllerJapan#getValidRomajis unknown character sequence entered: %1", (Object)string);
                        break;
                    }
                    string2 = "aehiosuwy";
                    break;
                }
                case 'T': {
                    if (n > 1) {
                        switch (string.charAt(1)) {
                            case 'A': {
                                string3 = "\u305f";
                                break block0;
                            }
                            case 'E': {
                                string3 = "\u3066";
                                break block0;
                            }
                            case 'H': {
                                if (n > 2) {
                                    switch (string.charAt(2)) {
                                        case 'A': {
                                            string3 = "\u3066\u3083";
                                            break block0;
                                        }
                                        case 'E': {
                                            string3 = "\u3066\u3047";
                                            break block0;
                                        }
                                        case 'I': {
                                            string3 = "\u3066\u3043";
                                            break block0;
                                        }
                                        case 'O': {
                                            string3 = "\u3066\u3087";
                                            break block0;
                                        }
                                        case 'U': {
                                            string3 = "\u3066\u3085";
                                            break block0;
                                        }
                                    }
                                    AbstractWidget.logChannel.log(10000, "SpellerControllerJapan#getValidRomajis unknown character sequence entered: %1", (Object)string);
                                    break block0;
                                }
                                string2 = STRING_AEIOU;
                                break block0;
                            }
                            case 'I': {
                                string3 = "\u3061";
                                break block0;
                            }
                            case 'O': {
                                string3 = "\u3068";
                                break block0;
                            }
                            case 'S': {
                                if (n > 2) {
                                    switch (string.charAt(2)) {
                                        case 'A': {
                                            string3 = "\u3063\u3041";
                                            break block0;
                                        }
                                        case 'E': {
                                            string3 = "\u3063\u3047";
                                            break block0;
                                        }
                                        case 'I': {
                                            string3 = "\u3063\u3043";
                                            break block0;
                                        }
                                        case 'O': {
                                            string3 = "\u3063\u3049";
                                            break block0;
                                        }
                                        case 'U': {
                                            string3 = "\u3063";
                                            break block0;
                                        }
                                    }
                                    AbstractWidget.logChannel.log(10000, "SpellerControllerJapan#getValidRomajis unknown character sequence entered: %1", (Object)string);
                                    break block0;
                                }
                                string2 = STRING_AEIOU;
                                break block0;
                            }
                            case 'T': {
                                if (n > 2) {
                                    switch (string.charAt(2)) {
                                        case 'A': {
                                            string3 = "\u3063\u305f";
                                            break block0;
                                        }
                                        case 'E': {
                                            string3 = "\u3063\u3066";
                                            break block0;
                                        }
                                        case 'H': {
                                            if (n > 3) {
                                                switch (string.charAt(3)) {
                                                    case 'A': {
                                                        string3 = "\u3063\u3066\u3083";
                                                        break block0;
                                                    }
                                                    case 'E': {
                                                        string3 = "\u3063\u3066\u3047";
                                                        break block0;
                                                    }
                                                    case 'I': {
                                                        string3 = "\u3063\u3066\u3043";
                                                        break block0;
                                                    }
                                                    case 'O': {
                                                        string3 = "\u3063\u3066\u3087";
                                                        break block0;
                                                    }
                                                    case 'U': {
                                                        string3 = "\u3063\u3066\u3085";
                                                        break block0;
                                                    }
                                                }
                                                AbstractWidget.logChannel.log(10000, "SpellerControllerJapan#getValidRomajis unknown character sequence entered: %1", (Object)string);
                                                break block0;
                                            }
                                            string2 = STRING_AEIOU;
                                            break block0;
                                        }
                                        case 'I': {
                                            string3 = "\u3063\u3061";
                                            break block0;
                                        }
                                        case 'O': {
                                            string3 = "\u3063\u3068";
                                            break block0;
                                        }
                                        case 'S': {
                                            if (n > 3) {
                                                switch (string.charAt(3)) {
                                                    case 'A': {
                                                        string3 = "\u3063\u3064\u3041";
                                                        break block0;
                                                    }
                                                    case 'E': {
                                                        string3 = "\u3063\u3064\u3047";
                                                        break block0;
                                                    }
                                                    case 'I': {
                                                        string3 = "\u3063\u3064\u3043";
                                                        break block0;
                                                    }
                                                    case 'O': {
                                                        string3 = "\u3063\u3064\u3049";
                                                        break block0;
                                                    }
                                                    case 'U': {
                                                        string3 = "\u3063\u3064";
                                                        break block0;
                                                    }
                                                }
                                                AbstractWidget.logChannel.log(10000, "SpellerControllerJapan#getValidRomajis unknown character sequence entered: %1", (Object)string);
                                                break block0;
                                            }
                                            string2 = STRING_AEIOU;
                                            break block0;
                                        }
                                        case 'U': {
                                            string3 = "\u3063\u3064";
                                            break block0;
                                        }
                                        case 'W': {
                                            if (n > 3) {
                                                switch (string.charAt(3)) {
                                                    case 'A': {
                                                        string3 = "\u3063\u3068\u3041";
                                                        break block0;
                                                    }
                                                    case 'E': {
                                                        string3 = "\u3063\u3068\u3047";
                                                        break block0;
                                                    }
                                                    case 'I': {
                                                        string3 = "\u3063\u3068\u3043";
                                                        break block0;
                                                    }
                                                    case 'O': {
                                                        string3 = "\u3063\u3068\u3049";
                                                        break block0;
                                                    }
                                                    case 'U': {
                                                        string3 = "\u3063\u3068\u3045";
                                                        break block0;
                                                    }
                                                }
                                                AbstractWidget.logChannel.log(10000, "SpellerControllerJapan#getValidRomajis unknown character sequence entered: %1", (Object)string);
                                                break block0;
                                            }
                                            string2 = STRING_AEIOU;
                                            break block0;
                                        }
                                        case 'Y': {
                                            if (n > 3) {
                                                switch (string.charAt(3)) {
                                                    case 'A': {
                                                        string3 = "\u3063\u3061\u3083";
                                                        break block0;
                                                    }
                                                    case 'E': {
                                                        string3 = "\u3063\u3061\u3047";
                                                        break block0;
                                                    }
                                                    case 'I': {
                                                        string3 = "\u3063\u3061\u3043";
                                                        break block0;
                                                    }
                                                    case 'O': {
                                                        string3 = "\u3063\u3061\u3087";
                                                        break block0;
                                                    }
                                                    case 'U': {
                                                        string3 = "\u3063\u3061\u3085";
                                                        break block0;
                                                    }
                                                }
                                                AbstractWidget.logChannel.log(10000, "SpellerControllerJapan#getValidRomajis unknown character sequence entered: %1", (Object)string);
                                                break block0;
                                            }
                                            string2 = STRING_AEIOU;
                                            break block0;
                                        }
                                    }
                                    AbstractWidget.logChannel.log(10000, "SpellerControllerJapan#getValidRomajis unknown character sequence entered: %1", (Object)string);
                                    break block0;
                                }
                                string2 = "aehiosuwy";
                                break block0;
                            }
                            case 'U': {
                                string3 = "\u3063";
                                break block0;
                            }
                            case 'W': {
                                if (n > 2) {
                                    switch (string.charAt(2)) {
                                        case 'A': {
                                            string3 = "\u3068\u3041";
                                            break block0;
                                        }
                                        case 'E': {
                                            string3 = "\u3068\u3047";
                                            break block0;
                                        }
                                        case 'I': {
                                            string3 = "\u3068\u3043";
                                            break block0;
                                        }
                                        case 'O': {
                                            string3 = "\u3068\u3049";
                                            break block0;
                                        }
                                        case 'U': {
                                            string3 = "\u3068\u3045";
                                            break block0;
                                        }
                                    }
                                    AbstractWidget.logChannel.log(10000, "SpellerControllerJapan#getValidRomajis unknown character sequence entered: %1", (Object)string);
                                    break block0;
                                }
                                string2 = STRING_AEIOU;
                                break block0;
                            }
                            case 'Y': {
                                if (n > 2) {
                                    switch (string.charAt(2)) {
                                        case 'A': {
                                            string3 = "\u3061\u3083";
                                            break block0;
                                        }
                                        case 'E': {
                                            string3 = "\u3061\u3047";
                                            break block0;
                                        }
                                        case 'I': {
                                            string3 = "\u3061\u3043";
                                            break block0;
                                        }
                                        case 'O': {
                                            string3 = "\u3061\u3087";
                                            break block0;
                                        }
                                        case 'U': {
                                            string3 = "\u3061\u3085";
                                            break block0;
                                        }
                                    }
                                    AbstractWidget.logChannel.log(10000, "SpellerControllerJapan#getValidRomajis unknown character sequence entered: %1", (Object)string);
                                    break block0;
                                }
                                string2 = STRING_AEIOU;
                                break block0;
                            }
                        }
                        AbstractWidget.logChannel.log(10000, "SpellerControllerJapan#getValidRomajis unknown character sequence entered: %1", (Object)string);
                        break;
                    }
                    string2 = "aehiostuwy";
                    break;
                }
                case 'U': {
                    string3 = "\u3046";
                    break;
                }
                case 'V': {
                    if (n > 1) {
                        switch (string.charAt(1)) {
                            case 'A': {
                                string3 = "\u30f4\u3041";
                                break block0;
                            }
                            case 'E': {
                                string3 = "\u30f4\u3047";
                                break block0;
                            }
                            case 'I': {
                                string3 = "\u30f4\u3043";
                                break block0;
                            }
                            case 'O': {
                                string3 = "\u30f4\u3049";
                                break block0;
                            }
                            case 'U': {
                                string3 = "\u30f4";
                                break block0;
                            }
                            case 'V': {
                                if (n > 2) {
                                    switch (string.charAt(2)) {
                                        case 'A': {
                                            string3 = "\u3063\u30f4\u3041";
                                            break block0;
                                        }
                                        case 'E': {
                                            string3 = "\u3063\u30f4\u3047";
                                            break block0;
                                        }
                                        case 'I': {
                                            string3 = "\u3063\u30f4\u3043";
                                            break block0;
                                        }
                                        case 'O': {
                                            string3 = "\u3063\u30f4\u3049";
                                            break block0;
                                        }
                                        case 'U': {
                                            string3 = "\u3063\u30f4";
                                            break block0;
                                        }
                                        case 'Y': {
                                            if (n > 3) {
                                                switch (string.charAt(3)) {
                                                    case 'A': {
                                                        string3 = "\u3063\u30f4\u3083";
                                                        break block0;
                                                    }
                                                    case 'E': {
                                                        string3 = "\u3063\u30f4\u3047";
                                                        break block0;
                                                    }
                                                    case 'I': {
                                                        string3 = "\u3063\u30f4\u3043";
                                                        break block0;
                                                    }
                                                    case 'O': {
                                                        string3 = "\u3063\u30f4\u3087";
                                                        break block0;
                                                    }
                                                    case 'U': {
                                                        string3 = "\u3063\u30f4\u3085";
                                                        break block0;
                                                    }
                                                }
                                                AbstractWidget.logChannel.log(10000, "SpellerControllerJapan#getValidRomajis unknown character sequence entered: %1", (Object)string);
                                                break block0;
                                            }
                                            string2 = STRING_AEIOU;
                                            break block0;
                                        }
                                    }
                                    AbstractWidget.logChannel.log(10000, "SpellerControllerJapan#getValidRomajis unknown character sequence entered: %1", (Object)string);
                                    break block0;
                                }
                                string2 = STRING_AEIOUY;
                                break block0;
                            }
                            case 'Y': {
                                if (n > 2) {
                                    switch (string.charAt(2)) {
                                        case 'A': {
                                            string3 = "\u30f4\u3083";
                                            break block0;
                                        }
                                        case 'E': {
                                            string3 = "\u30f4\u3047";
                                            break block0;
                                        }
                                        case 'I': {
                                            string3 = "\u30f4\u3043";
                                            break block0;
                                        }
                                        case 'O': {
                                            string3 = "\u30f4\u3087";
                                            break block0;
                                        }
                                        case 'U': {
                                            string3 = "\u30f4\u3085";
                                            break block0;
                                        }
                                    }
                                    AbstractWidget.logChannel.log(10000, "SpellerControllerJapan#getValidRomajis unknown character sequence entered: %1", (Object)string);
                                    break block0;
                                }
                                string2 = STRING_AEIOU;
                                break block0;
                            }
                        }
                        AbstractWidget.logChannel.log(10000, "SpellerControllerJapan#getValidRomajis unknown character sequence entered: %1", (Object)string);
                        break;
                    }
                    string2 = "aeiouvy";
                    break;
                }
                case 'W': {
                    if (n > 1) {
                        switch (string.charAt(1)) {
                            case 'A': {
                                string3 = "\u308f";
                                break block0;
                            }
                            case 'E': {
                                string3 = "\u3046\u3047";
                                break block0;
                            }
                            case 'H': {
                                if (n > 2) {
                                    switch (string.charAt(2)) {
                                        case 'A': {
                                            string3 = "\u3046\u3041";
                                            break block0;
                                        }
                                        case 'E': {
                                            string3 = "\u3046\u3047";
                                            break block0;
                                        }
                                        case 'I': {
                                            string3 = "\u3046\u3043";
                                            break block0;
                                        }
                                        case 'O': {
                                            string3 = "\u3046\u3049";
                                            break block0;
                                        }
                                        case 'U': {
                                            string3 = "\u3046";
                                            break block0;
                                        }
                                    }
                                    AbstractWidget.logChannel.log(10000, "SpellerControllerJapan#getValidRomajis unknown character sequence entered: %1", (Object)string);
                                    break block0;
                                }
                                string2 = STRING_AEIOU;
                                break block0;
                            }
                            default: {
                                AbstractWidget.logChannel.log(10000, "SpellerControllerJapan#getValidRomajis unknown character sequence entered: %1", (Object)string);
                                break block0;
                            }
                            case 'I': {
                                string3 = "\u3046\u3047";
                                break block0;
                            }
                            case 'O': {
                                string3 = "\u3092";
                                break block0;
                            }
                            case 'U': {
                                string3 = "\u3046";
                                break block0;
                            }
                            case 'W': 
                        }
                        if (n > 2) {
                            switch (string.charAt(2)) {
                                case 'A': {
                                    string3 = "\u3063\u308f";
                                    break block0;
                                }
                                case 'E': {
                                    string3 = "\u3063\u3046\u3047";
                                    break block0;
                                }
                                case 'H': {
                                    if (n > 3) {
                                        switch (string.charAt(3)) {
                                            case 'A': {
                                                string3 = "\u3063\u3046\u3041";
                                                break block0;
                                            }
                                            case 'E': {
                                                string3 = "\u3063\u3046\u3047";
                                                break block0;
                                            }
                                            case 'I': {
                                                string3 = "\u3063\u3046\u3043";
                                                break block0;
                                            }
                                            case 'O': {
                                                string3 = "\u3063\u3046\u3049";
                                                break block0;
                                            }
                                            case 'U': {
                                                string3 = "\u3063\u3046";
                                                break block0;
                                            }
                                        }
                                        AbstractWidget.logChannel.log(10000, "SpellerControllerJapan#getValidRomajis unknown character sequence entered: %1", (Object)string);
                                        break block0;
                                    }
                                    string2 = STRING_AEIOU;
                                    break block0;
                                }
                                case 'I': {
                                    string3 = "\u3063\u3073";
                                    break block0;
                                }
                                case 'O': {
                                    string3 = "\u3063\u3092";
                                    break block0;
                                }
                                case 'U': {
                                    string3 = "\u3063\u3046";
                                    break block0;
                                }
                            }
                            AbstractWidget.logChannel.log(10000, "SpellerControllerJapan#getValidRomajis unknown character sequence entered: %1", (Object)string);
                            break;
                        }
                        string2 = "aehiou";
                        break;
                    }
                    string2 = "aehiouw";
                    break;
                }
                case 'X': {
                    if (n > 1) {
                        switch (string.charAt(1)) {
                            case 'A': {
                                string3 = "\u3041";
                                break block0;
                            }
                            case 'E': {
                                string3 = "\u3047";
                                break block0;
                            }
                            case 'I': {
                                string3 = "\u3043";
                                break block0;
                            }
                            case 'K': {
                                if (n > 2) {
                                    switch (string.charAt(2)) {
                                        case 'A': {
                                            string3 = "\u30f5";
                                            break block0;
                                        }
                                        case 'E': {
                                            string3 = "\u30f6";
                                            break block0;
                                        }
                                    }
                                    AbstractWidget.logChannel.log(10000, "SpellerControllerJapan#getValidRomajis unknown character sequence entered: %1", (Object)string);
                                    break block0;
                                }
                                string2 = STRING_AEIOUY;
                                break block0;
                            }
                            case 'N': {
                                string3 = "\u3093";
                                break block0;
                            }
                            case 'O': {
                                string3 = "\u3049";
                                break block0;
                            }
                            case 'T': {
                                string3 = "\u3063";
                                break block0;
                            }
                            case 'U': {
                                string3 = "\u3045";
                                break block0;
                            }
                            case 'X': {
                                if (n > 2) {
                                    switch (string.charAt(2)) {
                                        case 'A': {
                                            string3 = "\u3063\u3041";
                                            break block0;
                                        }
                                        case 'E': {
                                            string3 = "\u3063\u3047";
                                            break block0;
                                        }
                                        case 'I': {
                                            string3 = "\u3063\u3043";
                                            break block0;
                                        }
                                        case 'K': {
                                            if (n > 3) {
                                                switch (string.charAt(3)) {
                                                    case 'A': {
                                                        string3 = "\u3063\u30f5";
                                                        break block0;
                                                    }
                                                    case 'E': {
                                                        string3 = "\u3063\u30f6";
                                                        break block0;
                                                    }
                                                }
                                                AbstractWidget.logChannel.log(10000, "SpellerControllerJapan#getValidRomajis unknown character sequence entered: %1", (Object)string);
                                                break block0;
                                            }
                                            string2 = STRING_AEIOUY;
                                            break block0;
                                        }
                                        case 'N': {
                                            string3 = "\u3063\u3093";
                                            break block0;
                                        }
                                        case 'O': {
                                            string3 = "\u3063\u3049";
                                            break block0;
                                        }
                                        case 'T': {
                                            string3 = "\u3063\u3063";
                                            break block0;
                                        }
                                        case 'U': {
                                            string3 = "\u3063\u3045";
                                            break block0;
                                        }
                                        case 'Y': {
                                            if (n > 3) {
                                                switch (string.charAt(3)) {
                                                    case 'A': {
                                                        string3 = "\u3063\u3083";
                                                        break block0;
                                                    }
                                                    case 'E': {
                                                        string3 = "\u3063\u3047";
                                                        break block0;
                                                    }
                                                    case 'I': {
                                                        string3 = "\u3063\u3043";
                                                        break block0;
                                                    }
                                                    case 'O': {
                                                        string3 = "\u3063\u3087";
                                                        break block0;
                                                    }
                                                    case 'U': {
                                                        string3 = "\u3063\u3085";
                                                        break block0;
                                                    }
                                                }
                                                AbstractWidget.logChannel.log(10000, "SpellerControllerJapan#getValidRomajis unknown character sequence entered: %1", (Object)string);
                                                break block0;
                                            }
                                            string2 = STRING_AEIOU;
                                            break block0;
                                        }
                                    }
                                    AbstractWidget.logChannel.log(10000, "SpellerControllerJapan#getValidRomajis unknown character sequence entered: %1", (Object)string);
                                    break block0;
                                }
                                string2 = "abeiknotuy";
                                break block0;
                            }
                            case 'Y': {
                                if (n > 2) {
                                    switch (string.charAt(2)) {
                                        case 'A': {
                                            string3 = "\u3083";
                                            break block0;
                                        }
                                        case 'E': {
                                            string3 = "\u3047";
                                            break block0;
                                        }
                                        case 'I': {
                                            string3 = "\u3043";
                                            break block0;
                                        }
                                        case 'O': {
                                            string3 = "\u3087";
                                            break block0;
                                        }
                                        case 'U': {
                                            string3 = "\u3085";
                                            break block0;
                                        }
                                    }
                                    AbstractWidget.logChannel.log(10000, "SpellerControllerJapan#getValidRomajis unknown character sequence entered: %1", (Object)string);
                                    break block0;
                                }
                                string2 = STRING_AEIOU;
                                break block0;
                            }
                        }
                        AbstractWidget.logChannel.log(10000, "SpellerControllerJapan#getValidRomajis unknown character sequence entered: %1", (Object)string);
                        break;
                    }
                    string2 = "abeiknotuxy";
                    break;
                }
                case 'Y': {
                    if (n > 1) {
                        switch (string.charAt(1)) {
                            case 'A': {
                                string3 = "\u3084";
                                break block0;
                            }
                            case 'E': {
                                string3 = "\u3043\u3047";
                                break block0;
                            }
                            case 'I': {
                                string3 = "\u3044";
                                break block0;
                            }
                            case 'O': {
                                string3 = "\u3088";
                                break block0;
                            }
                            case 'U': {
                                string3 = "\u3086";
                                break block0;
                            }
                            case 'Y': {
                                if (n > 2) {
                                    switch (string.charAt(2)) {
                                        case 'A': {
                                            string3 = "\u3063\u3084";
                                            break block0;
                                        }
                                        case 'E': {
                                            string3 = "\u3063\u3043\u3047";
                                            break block0;
                                        }
                                        case 'I': {
                                            string3 = "\u3063\u3044";
                                            break block0;
                                        }
                                        case 'O': {
                                            string3 = "\u3063\u3088";
                                            break block0;
                                        }
                                        case 'U': {
                                            string3 = "\u3063\u3086";
                                            break block0;
                                        }
                                    }
                                    AbstractWidget.logChannel.log(10000, "SpellerControllerJapan#getValidRomajis unknown character sequence entered: %1", (Object)string);
                                    break block0;
                                }
                                string2 = STRING_AEIOU;
                                break block0;
                            }
                        }
                        AbstractWidget.logChannel.log(10000, "SpellerControllerJapan#getValidRomajis unknown character sequence entered: %1", (Object)string);
                        break;
                    }
                    string2 = STRING_AEIOUY;
                    break;
                }
                case 'Z': {
                    if (n > 1) {
                        switch (string.charAt(1)) {
                            case 'A': {
                                string3 = "\u3056";
                                break block0;
                            }
                            case 'E': {
                                string3 = "\u305c";
                                break block0;
                            }
                            case 'I': {
                                string3 = "\u3058";
                                break block0;
                            }
                            case 'O': {
                                string3 = "\u305e";
                                break block0;
                            }
                            case 'U': {
                                string3 = "\u305a";
                                break block0;
                            }
                            case 'Y': {
                                if (n > 2) {
                                    switch (string.charAt(2)) {
                                        case 'A': {
                                            string3 = "\u3058\u3083";
                                            break block0;
                                        }
                                        case 'E': {
                                            string3 = "\u3058\u3047";
                                            break block0;
                                        }
                                        case 'I': {
                                            string3 = "\u3058\u3043";
                                            break block0;
                                        }
                                        case 'O': {
                                            string3 = "\u3058\u3087";
                                            break block0;
                                        }
                                        case 'U': {
                                            string3 = "\u3058\u3085";
                                            break block0;
                                        }
                                    }
                                    AbstractWidget.logChannel.log(10000, "SpellerControllerJapan#getValidRomajis unknown character sequence entered: %1", (Object)string);
                                    break block0;
                                }
                                string2 = STRING_AEIOU;
                                break block0;
                            }
                            case 'Z': {
                                if (n > 2) {
                                    switch (string.charAt(2)) {
                                        case 'A': {
                                            string3 = "\u3063\u3056";
                                            break block0;
                                        }
                                        case 'E': {
                                            string3 = "\u3063\u305c";
                                            break block0;
                                        }
                                        case 'I': {
                                            string3 = "\u3063\u3058";
                                            break block0;
                                        }
                                        case 'O': {
                                            string3 = "\u3063\u305e";
                                            break block0;
                                        }
                                        case 'U': {
                                            string3 = "\u3063\u305a";
                                            break block0;
                                        }
                                        case 'Y': {
                                            if (n > 3) {
                                                switch (string.charAt(3)) {
                                                    case 'A': {
                                                        string3 = "\u3063\u3058\u3083";
                                                        break block0;
                                                    }
                                                    case 'E': {
                                                        string3 = "\u3063\u3058\u3047";
                                                        break block0;
                                                    }
                                                    case 'I': {
                                                        string3 = "\u3063\u3058\u3043";
                                                        break block0;
                                                    }
                                                    case 'O': {
                                                        string3 = "\u3063\u3058\u3087";
                                                        break block0;
                                                    }
                                                    case 'U': {
                                                        string3 = "\u3063\u3058\u3085";
                                                        break block0;
                                                    }
                                                }
                                                AbstractWidget.logChannel.log(10000, "SpellerControllerJapan#getValidRomajis unknown character sequence entered: %1", (Object)string);
                                                break block0;
                                            }
                                            string2 = STRING_AEIOU;
                                            break block0;
                                        }
                                    }
                                    AbstractWidget.logChannel.log(10000, "SpellerControllerJapan#getValidRomajis unknown character sequence entered: %1", (Object)string);
                                    break block0;
                                }
                                string2 = STRING_AEIOUY;
                                break block0;
                            }
                        }
                        AbstractWidget.logChannel.log(10000, "SpellerControllerJapan#getValidRomajis unknown character sequence entered: %1", (Object)string);
                        break;
                    }
                    string2 = "aeiouyz";
                    break;
                }
                default: {
                    AbstractWidget.logChannel.log(10000, "RomajiFreeTextConverter#convertRomajis unknown character sequence entered: %1", (Object)string);
                }
            }
        }
        stringArray[0] = string2.toUpperCase();
        stringArray[1] = string3;
    }

    public static char getKanaWithPronunciationElement(char c, char c2) {
        block0 : switch (c2) {
            case '\u309b': {
                switch (c) {
                    case '\u3046': {
                        c = (char)12436;
                        break block0;
                    }
                    case '\u304b': {
                        c = (char)12364;
                        break block0;
                    }
                    case '\u304d': {
                        c = (char)12366;
                        break block0;
                    }
                    case '\u304f': {
                        c = (char)12368;
                        break block0;
                    }
                    case '\u3051': {
                        c = (char)12370;
                        break block0;
                    }
                    case '\u3053': {
                        c = (char)12372;
                        break block0;
                    }
                    case '\u3055': {
                        c = (char)12374;
                        break block0;
                    }
                    case '\u3057': {
                        c = (char)12376;
                        break block0;
                    }
                    case '\u3059': {
                        c = (char)12378;
                        break block0;
                    }
                    case '\u305b': {
                        c = (char)12380;
                        break block0;
                    }
                    case '\u305d': {
                        c = (char)12382;
                        break block0;
                    }
                    case '\u305f': {
                        c = (char)12384;
                        break block0;
                    }
                    case '\u3061': {
                        c = (char)12386;
                        break block0;
                    }
                    case '\u3064': {
                        c = (char)12389;
                        break block0;
                    }
                    case '\u3066': {
                        c = (char)12391;
                        break block0;
                    }
                    case '\u3068': {
                        c = (char)12393;
                        break block0;
                    }
                    case '\u306f': {
                        c = (char)12400;
                        break block0;
                    }
                    case '\u3072': {
                        c = (char)12403;
                        break block0;
                    }
                    case '\u3075': {
                        c = (char)12406;
                        break block0;
                    }
                    case '\u3078': {
                        c = (char)12409;
                        break block0;
                    }
                    case '\u307b': {
                        c = (char)12412;
                        break block0;
                    }
                    case '\u30a6': {
                        c = (char)12532;
                        break block0;
                    }
                    case '\u30ab': {
                        c = (char)12460;
                        break block0;
                    }
                    case '\u30ad': {
                        c = (char)12462;
                        break block0;
                    }
                    case '\u30af': {
                        c = (char)12464;
                        break block0;
                    }
                    case '\u30b1': {
                        c = (char)12466;
                        break block0;
                    }
                    case '\u30b3': {
                        c = (char)12468;
                        break block0;
                    }
                    case '\u30b5': {
                        c = (char)12470;
                        break block0;
                    }
                    case '\u30b7': {
                        c = (char)12472;
                        break block0;
                    }
                    case '\u30b9': {
                        c = (char)12474;
                        break block0;
                    }
                    case '\u30bb': {
                        c = (char)12476;
                        break block0;
                    }
                    case '\u30bd': {
                        c = (char)12478;
                        break block0;
                    }
                    case '\u30bf': {
                        c = (char)12480;
                        break block0;
                    }
                    case '\u30c1': {
                        c = (char)12482;
                        break block0;
                    }
                    case '\u30c4': {
                        c = (char)12485;
                        break block0;
                    }
                    case '\u30c6': {
                        c = (char)12487;
                        break block0;
                    }
                    case '\u30c8': {
                        c = (char)12489;
                        break block0;
                    }
                    case '\u30cf': {
                        c = (char)12496;
                        break block0;
                    }
                    case '\u30d2': {
                        c = (char)12499;
                        break block0;
                    }
                    case '\u30d5': {
                        c = (char)12502;
                        break block0;
                    }
                    case '\u30d8': {
                        c = (char)12505;
                        break block0;
                    }
                    case '\u30db': {
                        c = (char)12508;
                        break block0;
                    }
                }
                break;
            }
            case '\u309c': {
                switch (c) {
                    case '\u306f': {
                        c = (char)12401;
                        break block0;
                    }
                    case '\u3072': {
                        c = (char)12404;
                        break block0;
                    }
                    case '\u3075': {
                        c = (char)12407;
                        break block0;
                    }
                    case '\u3078': {
                        c = (char)12410;
                        break block0;
                    }
                    case '\u307b': {
                        c = (char)12413;
                        break block0;
                    }
                    case '\u30cf': {
                        c = (char)12497;
                        break block0;
                    }
                    case '\u30d2': {
                        c = (char)12500;
                        break block0;
                    }
                    case '\u30d5': {
                        c = (char)12503;
                        break block0;
                    }
                    case '\u30d8': {
                        c = (char)12506;
                        break block0;
                    }
                    case '\u30db': {
                        c = (char)12509;
                        break block0;
                    }
                }
                break;
            }
            default: {
                AbstractWidget.logChannel.log(10000, "RomajiFreeTextConverter#getHiraganaWithPronunciationElement unknown pronunciationElement: %1 ", c);
            }
        }
        return c;
    }

    private static final void resetKanaConversionBuffer() {
        kanaConversionBuffer.delete(0, kanaConversionBuffer.length());
    }

    public static char getHiragana(char c) {
        char c2 = c;
        if ('\u30a0' < c && c < '\u30f4') {
            c2 = (char)(c - 96);
        }
        return c2;
    }

    public static char getKatakana(char c) {
        char c2 = c;
        if ('\u3040' < c && c < '\u3094') {
            c2 = (char)(c + 96);
        }
        return c2;
    }

    public static String convertString(int n, int n2, String string) {
        RomajiFreeTextConverter.resetKanaConversionBuffer();
        int n3 = string.length();
        block0 : switch (n) {
            case 1: {
                switch (n2) {
                    case 2: {
                        for (int i = 0; i < n3; ++i) {
                            kanaConversionBuffer.append(RomajiFreeTextConverter.getKatakana(string.charAt(i)));
                        }
                        break block0;
                    }
                    case 3: {
                        for (int i = 0; i < n3; ++i) {
                            kanaConversionBuffer.append(RomajiFreeTextConverter.getHWKatakana(string.charAt(i)));
                        }
                        break block0;
                    }
                    case 4: {
                        AbstractWidget.logChannel.log(10000, "RomajiFreeTextConverter#convertString FORMAT_KANA is not valid - it can be used as source-format only ! Destination format: %3 source format: %2 - source string: %1", (Object)string, (long)n, (long)n2);
                        kanaConversionBuffer.append(string);
                        break;
                    }
                    default: {
                        AbstractWidget.logChannel.log(10000, "RomajiFreeTextConverter#convertString unknown destination format: %3 source format: %2 - source string: %1", (Object)string, (long)n, (long)n2);
                        kanaConversionBuffer.append(string);
                        break;
                    }
                }
                break;
            }
            case 2: {
                switch (n2) {
                    case 1: {
                        for (int i = 0; i < n3; ++i) {
                            kanaConversionBuffer.append(RomajiFreeTextConverter.getHiragana(string.charAt(i)));
                        }
                        break block0;
                    }
                    case 3: {
                        for (int i = 0; i < n3; ++i) {
                            kanaConversionBuffer.append(RomajiFreeTextConverter.getHWKatakana(string.charAt(i)));
                        }
                        break block0;
                    }
                    case 4: {
                        AbstractWidget.logChannel.log(10000, "RomajiFreeTextConverter#convertString FORMAT_KANA is not valid - it can be used as source-format only ! Destination format: %3 source format: %2 - source string: %1", (Object)string, (long)n, (long)n2);
                        kanaConversionBuffer.append(string);
                        break;
                    }
                    default: {
                        AbstractWidget.logChannel.log(10000, "RomajiFreeTextConverter#convertString unknown destination format: %3 source format: %2 - source string: %1", (Object)string, (long)n, (long)n2);
                        kanaConversionBuffer.append(string);
                        break;
                    }
                }
                break;
            }
            case 3: {
                switch (n2) {
                    case 1: {
                        for (int i = 0; i < n3; ++i) {
                            kanaConversionBuffer.append(RomajiFreeTextConverter.getHiraganaFromHWKatakana(string.charAt(i)));
                        }
                        break block0;
                    }
                    case 2: {
                        for (int i = 0; i < n3; ++i) {
                            char c = RomajiFreeTextConverter.getHiraganaFromHWKatakana(string.charAt(i));
                            kanaConversionBuffer.append(RomajiFreeTextConverter.getKatakana(c));
                        }
                        break block0;
                    }
                    case 4: {
                        AbstractWidget.logChannel.log(10000, "RomajiFreeTextConverter#convertString FORMAT_KANA is not valid - it can be used as source-format only ! Destination format: %3 source format: %2 - source string: %1", (Object)string, (long)n, (long)n2);
                        kanaConversionBuffer.append(string);
                        break;
                    }
                    default: {
                        AbstractWidget.logChannel.log(10000000, "RomajiFreeTextConverter#convertString unknown destination format: %3 source format: %2 - source string: %1", (Object)string, (long)n, (long)n2);
                        kanaConversionBuffer.append(string);
                        break;
                    }
                }
                break;
            }
            case 4: {
                switch (n2) {
                    case 1: {
                        for (int i = 0; i < n3; ++i) {
                            kanaConversionBuffer.append(RomajiFreeTextConverter.getHiragana(string.charAt(i)));
                        }
                        break block0;
                    }
                    case 2: {
                        for (int i = 0; i < n3; ++i) {
                            kanaConversionBuffer.append(RomajiFreeTextConverter.getKatakana(string.charAt(i)));
                        }
                        break block0;
                    }
                    case 3: {
                        for (int i = 0; i < n3; ++i) {
                            kanaConversionBuffer.append(RomajiFreeTextConverter.getHWKatakana(string.charAt(i)));
                        }
                        break block0;
                    }
                    case 4: {
                        AbstractWidget.logChannel.log(10000000, "RomajiFreeTextConverter#convertString conversion from FORMAT_KANA to FORMAT_KANA has no effect. Destination format: %3 source format: %2 - source string: %1", (Object)string, (long)n, (long)n2);
                        kanaConversionBuffer.append(string);
                        break;
                    }
                    default: {
                        AbstractWidget.logChannel.log(10000000, "RomajiFreeTextConverter#convertString unknown destination format: %3 source format: %2 - source string: %1", (Object)string, (long)n, (long)n2);
                        kanaConversionBuffer.append(string);
                        break;
                    }
                }
                break;
            }
            default: {
                AbstractWidget.logChannel.log(10000, "RomajiFreeTextConverter#convertString unknown source format: %2 destination format: %3 - source string: %1", (Object)string, (long)n, (long)n2);
                kanaConversionBuffer.append(string);
            }
        }
        return kanaConversionBuffer.toString();
    }

    public static char getHiraganaFromHWKatakana(char c) {
        char c2 = c;
        switch (c) {
            case '\uff67': {
                c2 = '\u3041';
                break;
            }
            case '\uff68': {
                c2 = '\u3043';
                break;
            }
            case '\uff69': {
                c2 = '\u3045';
                break;
            }
            case '\uff6a': {
                c2 = '\u3047';
                break;
            }
            case '\uff6b': {
                c2 = '\u3049';
                break;
            }
            case '\uff6c': {
                c2 = '\u3083';
                break;
            }
            case '\uff6d': {
                c2 = '\u3085';
                break;
            }
            case '\uff6e': {
                c2 = '\u3087';
                break;
            }
            case '\uff6f': {
                c2 = '\u3063';
                break;
            }
            case '\uff70': {
                c2 = '\u30fc';
                break;
            }
            case '\uff71': {
                c2 = '\u3042';
                break;
            }
            case '\uff72': {
                c2 = '\u3044';
                break;
            }
            case '\uff73': {
                c2 = '\u3046';
                break;
            }
            case '\uff74': {
                c2 = '\u3048';
                break;
            }
            case '\uff75': {
                c2 = '\u304a';
                break;
            }
            case '\uff76': {
                c2 = '\u304b';
                break;
            }
            case '\uff77': {
                c2 = '\u304d';
                break;
            }
            case '\uff78': {
                c2 = '\u304f';
                break;
            }
            case '\uff79': {
                c2 = '\u3051';
                break;
            }
            case '\uff7a': {
                c2 = '\u3053';
                break;
            }
            case '\uff7b': {
                c2 = '\u3055';
                break;
            }
            case '\uff7c': {
                c2 = '\u3057';
                break;
            }
            case '\uff7d': {
                c2 = '\u3059';
                break;
            }
            case '\uff7e': {
                c2 = '\u305b';
                break;
            }
            case '\uff7f': {
                c2 = '\u305d';
                break;
            }
            case '\uff80': {
                c2 = '\u305f';
                break;
            }
            case '\uff81': {
                c2 = '\u3061';
                break;
            }
            case '\uff82': {
                c2 = '\u3064';
                break;
            }
            case '\uff83': {
                c2 = '\u3066';
                break;
            }
            case '\uff84': {
                c2 = '\u3068';
                break;
            }
            case '\uff85': {
                c2 = '\u306a';
                break;
            }
            case '\uff86': {
                c2 = '\u306b';
                break;
            }
            case '\uff87': {
                c2 = '\u306c';
                break;
            }
            case '\uff88': {
                c2 = '\u306d';
                break;
            }
            case '\uff89': {
                c2 = '\u306e';
                break;
            }
            case '\uff8a': {
                c2 = '\u306f';
                break;
            }
            case '\uff8b': {
                c2 = '\u3072';
                break;
            }
            case '\uff8c': {
                c2 = '\u3075';
                break;
            }
            case '\uff8d': {
                c2 = '\u3078';
                break;
            }
            case '\uff8e': {
                c2 = '\u307b';
                break;
            }
            case '\uff8f': {
                c2 = '\u307e';
                break;
            }
            case '\uff90': {
                c2 = '\u307f';
                break;
            }
            case '\uff91': {
                c2 = '\u3080';
                break;
            }
            case '\uff92': {
                c2 = '\u3081';
                break;
            }
            case '\uff93': {
                c2 = '\u3082';
                break;
            }
            case '\uff94': {
                c2 = '\u3084';
                break;
            }
            case '\uff95': {
                c2 = '\u3086';
                break;
            }
            case '\uff96': {
                c2 = '\u3088';
                break;
            }
            case '\uff97': {
                c2 = '\u3089';
                break;
            }
            case '\uff98': {
                c2 = '\u308a';
                break;
            }
            case '\uff99': {
                c2 = '\u308b';
                break;
            }
            case '\uff9a': {
                c2 = '\u308c';
                break;
            }
            case '\uff9b': {
                c2 = '\u308d';
                break;
            }
            case '\uff9c': {
                c2 = '\u308f';
                break;
            }
            case '\uff66': {
                c2 = '\u3092';
                break;
            }
            case '\uff9d': {
                c2 = '\u3093';
                break;
            }
            case '\uff9e': {
                c2 = '\u309b';
                break;
            }
            case '\uff9f': {
                c2 = '\u309c';
                break;
            }
            default: {
                AbstractWidget.logChannel.log(10000000, "RomajiFreeTextConverter#getHiraganaFromHWKatakana character has not been converted: %1", c);
            }
        }
        return c2;
    }

    public static char getHWKatakana(char c) {
        char c2 = c;
        switch (c2) {
            case '\u3041': 
            case '\u30a1': {
                c2 = '\uff67';
                break;
            }
            case '\u3043': 
            case '\u30a3': {
                c2 = '\uff68';
                break;
            }
            case '\u3045': 
            case '\u30a5': {
                c2 = '\uff69';
                break;
            }
            case '\u3047': 
            case '\u30a7': {
                c2 = '\uff6a';
                break;
            }
            case '\u3049': 
            case '\u30a9': {
                c2 = '\uff6b';
                break;
            }
            case '\u3083': 
            case '\u30e3': {
                c2 = '\uff6c';
                break;
            }
            case '\u3085': 
            case '\u30e5': {
                c2 = '\uff6d';
                break;
            }
            case '\u3087': 
            case '\u30e7': {
                c2 = '\uff6e';
                break;
            }
            case '\u3063': 
            case '\u30c3': {
                c2 = '\uff6f';
                break;
            }
            case '\u30fc': {
                c2 = '\uff70';
                break;
            }
            case '\u3042': 
            case '\u30a2': {
                c2 = '\uff71';
                break;
            }
            case '\u3044': 
            case '\u30a4': {
                c2 = '\uff72';
                break;
            }
            case '\u3046': 
            case '\u30a6': {
                c2 = '\uff73';
                break;
            }
            case '\u3048': 
            case '\u30a8': {
                c2 = '\uff74';
                break;
            }
            case '\u304a': 
            case '\u30aa': {
                c2 = '\uff75';
                break;
            }
            case '\u304b': 
            case '\u30ab': {
                c2 = '\uff76';
                break;
            }
            case '\u304d': 
            case '\u30ad': {
                c2 = '\uff77';
                break;
            }
            case '\u304f': 
            case '\u30af': {
                c2 = '\uff78';
                break;
            }
            case '\u3051': 
            case '\u30b1': {
                c2 = '\uff79';
                break;
            }
            case '\u3053': 
            case '\u30b3': {
                c2 = '\uff7a';
                break;
            }
            case '\u3055': 
            case '\u30b5': {
                c2 = '\uff7b';
                break;
            }
            case '\u3057': 
            case '\u30b7': {
                c2 = '\uff7c';
                break;
            }
            case '\u3059': 
            case '\u30b9': {
                c2 = '\uff7d';
                break;
            }
            case '\u305b': 
            case '\u30bb': {
                c2 = '\uff7e';
                break;
            }
            case '\u305d': 
            case '\u30bd': {
                c2 = '\uff7f';
                break;
            }
            case '\u305f': 
            case '\u30bf': {
                c2 = '\uff80';
                break;
            }
            case '\u3061': 
            case '\u30c1': {
                c2 = '\uff81';
                break;
            }
            case '\u3064': 
            case '\u30c4': {
                c2 = '\uff82';
                break;
            }
            case '\u3066': 
            case '\u30c6': {
                c2 = '\uff83';
                break;
            }
            case '\u3068': 
            case '\u30c8': {
                c2 = '\uff84';
                break;
            }
            case '\u306a': 
            case '\u30ca': {
                c2 = '\uff85';
                break;
            }
            case '\u306b': 
            case '\u30cb': {
                c2 = '\uff86';
                break;
            }
            case '\u306c': 
            case '\u30cc': {
                c2 = '\uff87';
                break;
            }
            case '\u306d': 
            case '\u30cd': {
                c2 = '\uff88';
                break;
            }
            case '\u306e': 
            case '\u30ce': {
                c2 = '\uff89';
                break;
            }
            case '\u306f': 
            case '\u30cf': {
                c2 = '\uff8a';
                break;
            }
            case '\u3072': 
            case '\u30d2': {
                c2 = '\uff8b';
                break;
            }
            case '\u3075': 
            case '\u30d5': {
                c2 = '\uff8c';
                break;
            }
            case '\u3078': 
            case '\u30d8': {
                c2 = '\uff8d';
                break;
            }
            case '\u307b': 
            case '\u30db': {
                c2 = '\uff8e';
                break;
            }
            case '\u307e': 
            case '\u30de': {
                c2 = '\uff8f';
                break;
            }
            case '\u307f': 
            case '\u30df': {
                c2 = '\uff90';
                break;
            }
            case '\u3080': 
            case '\u30e0': {
                c2 = '\uff91';
                break;
            }
            case '\u3081': 
            case '\u30e1': {
                c2 = '\uff92';
                break;
            }
            case '\u3082': 
            case '\u30e2': {
                c2 = '\uff93';
                break;
            }
            case '\u3084': 
            case '\u30e4': {
                c2 = '\uff94';
                break;
            }
            case '\u3086': 
            case '\u30e6': {
                c2 = '\uff95';
                break;
            }
            case '\u3088': 
            case '\u30e8': {
                c2 = '\uff96';
                break;
            }
            case '\u3089': 
            case '\u30e9': {
                c2 = '\uff97';
                break;
            }
            case '\u308a': 
            case '\u30ea': {
                c2 = '\uff98';
                break;
            }
            case '\u308b': 
            case '\u30eb': {
                c2 = '\uff99';
                break;
            }
            case '\u308c': 
            case '\u30ec': {
                c2 = '\uff9a';
                break;
            }
            case '\u308d': 
            case '\u30ed': {
                c2 = '\uff9b';
                break;
            }
            case '\u308f': 
            case '\u30ef': {
                c2 = '\uff9c';
                break;
            }
            case '\u3092': 
            case '\u30f2': {
                c2 = '\uff66';
                break;
            }
            case '\u3093': 
            case '\u30f3': {
                c2 = '\uff9d';
                break;
            }
            case '\u309b': {
                c2 = '\uff9e';
                break;
            }
            case '\u309c': {
                c2 = '\uff9f';
                break;
            }
            default: {
                AbstractWidget.logChannel.log(10000000, "RomajiFreeTextConverter#getHiraganaFromHWKatakana character has not been converted: %1", c2);
            }
        }
        return c2;
    }

    public static String addPronunciationElementCharacters(final String s) {
        resetKanaConversionBuffer();
        for (int length = s.length(), i = 0; i < length; ++i) {
            final char char1 = s.charAt(i);
            RomajiFreeTextConverter.kanaConversionBuffer.append(char1);
            char kanaWithPronunciationElement = getKanaWithPronunciationElement(char1, '\u309b');
            if (kanaWithPronunciationElement != char1) {
                RomajiFreeTextConverter.kanaConversionBuffer.append(kanaWithPronunciationElement);
            }
            kanaWithPronunciationElement = getKanaWithPronunciationElement(char1, '\u309c');
            if (kanaWithPronunciationElement != char1) {
                RomajiFreeTextConverter.kanaConversionBuffer.append(kanaWithPronunciationElement);
            }
        }
        return RomajiFreeTextConverter.kanaConversionBuffer.toString();
    }

    public static char getBaseCharacter(char c) {
        char c2;
        switch (c) {
            case '\u3094': {
                c2 = '\u3046';
                break;
            }
            case '\u304c': {
                c2 = '\u304b';
                break;
            }
            case '\u304e': {
                c2 = '\u304d';
                break;
            }
            case '\u3050': {
                c2 = '\u304f';
                break;
            }
            case '\u3052': {
                c2 = '\u3051';
                break;
            }
            case '\u3054': {
                c2 = '\u3053';
                break;
            }
            case '\u3056': {
                c2 = '\u3055';
                break;
            }
            case '\u3058': {
                c2 = '\u3057';
                break;
            }
            case '\u305a': {
                c2 = '\u3059';
                break;
            }
            case '\u305c': {
                c2 = '\u305b';
                break;
            }
            case '\u305e': {
                c2 = '\u305d';
                break;
            }
            case '\u3060': {
                c2 = '\u305f';
                break;
            }
            case '\u3062': {
                c2 = '\u3061';
                break;
            }
            case '\u3065': {
                c2 = '\u3064';
                break;
            }
            case '\u3067': {
                c2 = '\u3066';
                break;
            }
            case '\u3069': {
                c2 = '\u3068';
                break;
            }
            case '\u3070': 
            case '\u3071': {
                c2 = '\u306f';
                break;
            }
            case '\u3073': 
            case '\u3074': {
                c2 = '\u3072';
                break;
            }
            case '\u3076': 
            case '\u3077': {
                c2 = '\u3075';
                break;
            }
            case '\u3079': 
            case '\u307a': {
                c2 = '\u3078';
                break;
            }
            case '\u307c': 
            case '\u307d': {
                c2 = '\u307b';
                break;
            }
            case '\u30f4': {
                c2 = '\u30a6';
                break;
            }
            case '\u30ac': {
                c2 = '\u30ab';
                break;
            }
            case '\u30ae': {
                c2 = '\u30ad';
                break;
            }
            case '\u30b0': {
                c2 = '\u30af';
                break;
            }
            case '\u30b2': {
                c2 = '\u30b1';
                break;
            }
            case '\u30b4': {
                c2 = '\u30b3';
                break;
            }
            case '\u30b6': {
                c2 = '\u30b5';
                break;
            }
            case '\u30b8': {
                c2 = '\u30b7';
                break;
            }
            case '\u30ba': {
                c2 = '\u30b9';
                break;
            }
            case '\u30bc': {
                c2 = '\u30bb';
                break;
            }
            case '\u30be': {
                c2 = '\u30bd';
                break;
            }
            case '\u30c0': {
                c2 = '\u30bf';
                break;
            }
            case '\u30c2': {
                c2 = '\u30c1';
                break;
            }
            case '\u30c5': {
                c2 = '\u30c4';
                break;
            }
            case '\u30c7': {
                c2 = '\u30c6';
                break;
            }
            case '\u30c9': {
                c2 = '\u30c8';
                break;
            }
            case '\u30d0': 
            case '\u30d1': {
                c2 = '\u30cf';
                break;
            }
            case '\u30d3': 
            case '\u30d4': {
                c2 = '\u30d2';
                break;
            }
            case '\u30d6': 
            case '\u30d7': {
                c2 = '\u30d5';
                break;
            }
            case '\u30d9': 
            case '\u30da': {
                c2 = '\u30d8';
                break;
            }
            case '\u30dc': 
            case '\u30dd': {
                c2 = '\u30db';
                break;
            }
            default: {
                c2 = c;
            }
        }
        return c2;
    }

    public static char getPronunciationElement(char c) {
        char c2;
        switch (c) {
            case '\u304c': 
            case '\u304e': 
            case '\u3050': 
            case '\u3052': 
            case '\u3054': 
            case '\u3056': 
            case '\u3058': 
            case '\u305a': 
            case '\u305c': 
            case '\u305e': 
            case '\u3060': 
            case '\u3062': 
            case '\u3065': 
            case '\u3067': 
            case '\u3069': 
            case '\u3070': 
            case '\u3073': 
            case '\u3076': 
            case '\u3079': 
            case '\u307c': 
            case '\u3094': 
            case '\u30ac': 
            case '\u30ae': 
            case '\u30b0': 
            case '\u30b2': 
            case '\u30b4': 
            case '\u30b6': 
            case '\u30b8': 
            case '\u30ba': 
            case '\u30bc': 
            case '\u30be': 
            case '\u30c0': 
            case '\u30c2': 
            case '\u30c5': 
            case '\u30c7': 
            case '\u30c9': 
            case '\u30d0': 
            case '\u30d3': 
            case '\u30d6': 
            case '\u30d9': 
            case '\u30dc': 
            case '\u30f4': {
                c2 = '\u309b';
                break;
            }
            case '\u3071': 
            case '\u3074': 
            case '\u3077': 
            case '\u307a': 
            case '\u307d': 
            case '\u30d1': 
            case '\u30d4': 
            case '\u30d7': 
            case '\u30da': 
            case '\u30dd': {
                c2 = '\u309c';
                break;
            }
            default: {
                c2 = c;
            }
        }
        return c2;
    }

    public static int getPronunciationElementForKana(char c) {
        int n = 0;
        switch (c) {
            case '\u3046': 
            case '\u304b': 
            case '\u304d': 
            case '\u304f': 
            case '\u3051': 
            case '\u3053': 
            case '\u3055': 
            case '\u3057': 
            case '\u3059': 
            case '\u305b': 
            case '\u305d': 
            case '\u305f': 
            case '\u3061': 
            case '\u3064': 
            case '\u3066': 
            case '\u3068': 
            case '\u30a6': 
            case '\u30ab': 
            case '\u30ad': 
            case '\u30af': 
            case '\u30b1': 
            case '\u30b3': 
            case '\u30b5': 
            case '\u30b7': 
            case '\u30b9': 
            case '\u30bb': 
            case '\u30bd': 
            case '\u30bf': 
            case '\u30c1': 
            case '\u30c4': 
            case '\u30c6': 
            case '\u30c8': {
                n |= 1;
                break;
            }
            case '\u306f': 
            case '\u3072': 
            case '\u3075': 
            case '\u3078': 
            case '\u307b': 
            case '\u30cf': 
            case '\u30d2': 
            case '\u30d5': 
            case '\u30d8': 
            case '\u30db': {
                n |= 3;
                break;
            }
            default:
        }
        return n;
    }

    public static int getPronunciationElementForHWKatakana(char c) {
        int n = 0;
        switch (c) {
            case '\uff73': 
            case '\uff76': 
            case '\uff77': 
            case '\uff78': 
            case '\uff79': 
            case '\uff7a': 
            case '\uff7b': 
            case '\uff7c': 
            case '\uff7d': 
            case '\uff7e': 
            case '\uff7f': 
            case '\uff80': 
            case '\uff81': 
            case '\uff82': 
            case '\uff83': 
            case '\uff84': {
                n |= 1;
                break;
            }
            case '\uff8a': 
            case '\uff8b': 
            case '\uff8c': 
            case '\uff8d': 
            case '\uff8e': {
                n |= 3;
                break;
            }
            default:
        }
        return n;
    }
}

