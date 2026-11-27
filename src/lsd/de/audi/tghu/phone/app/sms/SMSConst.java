/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.phone.app.sms;

public abstract class SMSConst {
    public static final int SMS_NONE = 0;
    public static final int SMS_NEW = 1;
    public static final int SMS_FULL = 2;
    static final String TEXT_SEND_REPORT = "Sendebericht";
    static final int SMS_INPUT = 0;
    static final int SMS_OUTPUT = 1;
    static final int SMS_READABLE = 1;
    static final int SMS_UNREADABLE = 0;
    static final int SMS_EMPTY_YES = 1;
    static final int SMS_EMPTY_NO = 0;
    static final int SMS_REPORT_YES = 1;
    static final int SMS_REPORT_NO = 0;
    static final int SMS_TEMPLATE_MAX_NUM = 10;
    static final String[] STATIC_TEMPLATES = new String[]{"Komme sp\u00e4ter.", "Wie gehts dir?", "Bin unterwegs.", "Alles klar.", "Ich muss weg.", "Bin wieder hier."};
    static final String[] STATIC_TEMPLATE_NAMES = new String[]{"Vorlage 1", "Vorlage 2", "Vorlage 3", "Vorlage 4", "Vorlage 5", "Vorlage 6"};
    static final int NON_STATIC = 0;
    static final int STATIC = 1;
    static final int SMS_SENT_OK = 0;
    static final int SMS_SENT_ERROR = 0;
    static final int DATA_AVAILABLE = 1;
    static final int DATA_NOT_AVAILABLE = -1;
    static final int DATA_ANY = 0;
    static final int SPELLER_EMPTY = 0;
    static final int SPELLER_NOT_EMPTY = 1;
    public static final int SMS_EXTRACT_NUMBERS_MAX_COUNT = 10;
    public static final int SMS_NUMBER_MIN_LENGTH = 4;
}

