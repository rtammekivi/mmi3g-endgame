/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.hmi.view.asia;

import de.audi.tghu.hmi.view.WidgetStorageObjectSpeller;

public class WidgetStorageObjectSpellerJapan
extends WidgetStorageObjectSpeller {
    private String spelledInRomaji = "";
    private String spelledInTextForConversion = "";
    private int subPosition = -1;
    private int spellerMode = 0;
    private boolean kanjiConversionActive = false;
    private int conversionCharIndexStartGlobal = 0;
    private int conversionCharIndexStartLocal = 0;
    private int conversionCharIndexEndGlobal = 0;
    private int conversionCharIndexEndLocal = 0;

    public WidgetStorageObjectSpellerJapan(String string, String string2, int n, int n2, int n3, int n4, int n5, int n6, boolean bl, String string3, int n7, int n8, int n9, int n10) {
        super(string, n, n3, n3, n4, n5);
        this.spelledInRomaji = string2;
        this.subPosition = n2;
        this.spellerMode = n6;
        this.kanjiConversionActive = bl;
        this.spelledInTextForConversion = string3;
        this.conversionCharIndexStartGlobal = n7;
        this.conversionCharIndexStartLocal = n8;
        this.conversionCharIndexEndGlobal = n9;
        this.conversionCharIndexEndLocal = n10;
    }

    public void setValues(String string, String string2, int n, int n2, int n3, int n4, int n5, int n6, boolean bl, String string3, int n7, int n8, int n9, int n10) {
        super.setValues(string, n, n3, n3, n4, n5);
        this.spelledInRomaji = string2;
        this.subPosition = n2;
        this.spellerMode = n6;
        this.kanjiConversionActive = bl;
        this.spelledInTextForConversion = string3;
        this.conversionCharIndexStartGlobal = n7;
        this.conversionCharIndexStartLocal = n8;
        this.conversionCharIndexEndGlobal = n9;
        this.conversionCharIndexEndLocal = n10;
    }

    public String getSpelledInRomaji() {
        return this.spelledInRomaji;
    }

    public int getSubPosition() {
        return this.subPosition;
    }

    public int getSpellerMode() {
        return this.spellerMode;
    }

    public boolean isKanjiConversionActive() {
        return this.kanjiConversionActive;
    }

    public String getSpelledInTextForConversion() {
        return this.spelledInTextForConversion;
    }

    public int getConversionCharIndexStartGlobal() {
        return this.conversionCharIndexStartGlobal;
    }

    public int getConversionCharIndexStartLocal() {
        return this.conversionCharIndexStartLocal;
    }

    public int getConversionCharIndexEndGlobal() {
        return this.conversionCharIndexEndGlobal;
    }

    public int getConversionCharIndexEndLocal() {
        return this.conversionCharIndexEndLocal;
    }
}

