/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.keypanel;

import java.io.StringWriter;

public class KeyInfo {
    public int keyboardID;
    public int keyEvent;
    public int keyEventType;

    public KeyInfo() {
        this.keyboardID = 0;
        this.keyEvent = 0;
        this.keyEventType = 0;
    }

    public KeyInfo(int n, int n2, int n3) {
        this.keyboardID = n;
        this.keyEvent = n2;
        this.keyEventType = n3;
    }

    public int getKeyboardID() {
        return this.keyboardID;
    }

    public int getKeyEvent() {
        return this.keyEvent;
    }

    public int getKeyEventType() {
        return this.keyEventType;
    }

    public String toString() {
        StringWriter stringWriter = new StringWriter();
        stringWriter.write("KeyInfo(");
        stringWriter.write(String.valueOf(this.keyboardID));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.keyEvent));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.keyEventType));
        stringWriter.write(")");
        return stringWriter.toString();
    }
}

