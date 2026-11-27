/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.hmi.view.asia;

import de.audi.tghu.hmi.view.WidgetStorageObjectSpeller;

public class WidgetStorageObjectSpellerChina
extends WidgetStorageObjectSpeller {
    private String spelledInPinYin = "";
    private int spellerMode = 0;
    private boolean focusOnMatrix = false;

    public WidgetStorageObjectSpellerChina(String string, String string2, int n, int n2, int n3, int n4, int n5, int n6, boolean bl) {
        super(string, n, n2, n3, n4, n5);
        this.spelledInPinYin = string2;
        this.spellerMode = n6;
        this.focusOnMatrix = bl;
    }

    public void setValues(String string, String string2, int n, int n2, int n3, int n4, int n5, int n6, boolean bl) {
        super.setValues(string, n, n2, n3, n4, n5);
        this.spelledInPinYin = string2;
        this.spellerMode = n6;
        this.focusOnMatrix = bl;
    }

    public String getSpelledInPinYin() {
        return this.spelledInPinYin;
    }

    public int getSpellerMode() {
        return this.spellerMode;
    }

    public boolean isFocusOnMatrix() {
        return this.focusOnMatrix;
    }
}

