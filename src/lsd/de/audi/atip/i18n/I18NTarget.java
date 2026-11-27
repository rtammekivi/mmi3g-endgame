/*
 * Decompiled with CFR 0.152.
 */
package de.audi.atip.i18n;

import de.audi.atip.i18n.Language;

public interface I18NTarget {
    public static final int GERMAN = 0;
    public static final int ENGLISH_GB = 1;
    public static final int FRENCH = 2;
    public static final int SPANISH = 3;
    public static final int ITALIAN = 4;
    public static final int DUTCH = 6;
    public static final int PORTUGUESE = 5;
    public static final int RUSSIAN = 7;
    public static final int ENGLISH_US = 8;
    public static final Language[] LANGUAGES = new Language[]{new Language("de_DE", "Deutsch", null), new Language("en_GB", "English", null), new Language("fr_FR", "Fran\u00e7ais", null), new Language("es_ES", "Espa\u00f1ol", null), new Language("it_IT", "Italiano", null), new Language("pt_PT", "Portugu\u00eas", null), new Language("nl_NL", "Nederlands", null), new Language("ru_RU", "\u0440\u0443\u0441\u0441\u043a\u0438\u0439", null), new Language("en_SA", "English", "en_GB"), new Language("en_US", "English", null), new Language("fr_CA", "Fran\u00e7ais", null), new Language("es_US", "Espa\u00f1ol", null), new Language("ja_JP", "\u65e5\u672c\u8a9e", null), new Language("en_JP", "English", null), new Language("zh_CN", "\u4e2d\u6587", null), new Language("en_CN", "English", null), new Language("ko_KR", "\ud55c\uad6d\uc5b4", null), new Language("en_KR", "English", null)};

    public void setLanguage(int var1);
}

