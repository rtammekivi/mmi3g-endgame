/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.hmi.view;

import de.audi.tghu.hmi.view.WidgetStorageObject;

public class WidgetStorageObjectSpeller
extends WidgetStorageObject {
    private int characterSet;
    private int characterSetMain;
    private int controlSet;
    private int textfieldPosition = 0;

    public WidgetStorageObjectSpeller(String string, int n, int n2, int n3, int n4, int n5) {
        super(string, n);
        this.characterSet = n2;
        this.characterSetMain = n3;
        this.controlSet = n4;
        this.textfieldPosition = n5;
    }

    public void setValues(String string, int n, int n2, int n3, int n4, int n5) {
        this.string = string;
        this.value = n;
        this.characterSet = n2;
        this.characterSetMain = n3;
        this.controlSet = n4;
        this.textfieldPosition = n5;
    }

    public int getPosition() {
        return this.value;
    }

    public int getCharacterSet() {
        return this.characterSet;
    }

    public int getCharacterSetMain() {
        return this.characterSetMain;
    }

    public int getControlSet() {
        return this.controlSet;
    }

    public int getTextfieldCursorPosition() {
        return this.textfieldPosition;
    }
}

