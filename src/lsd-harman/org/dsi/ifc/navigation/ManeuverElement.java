/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.navigation;

import java.io.StringWriter;

public class ManeuverElement {
    public int element;
    public short direction;
    public short attribute;

    public ManeuverElement() {
        this.element = 0;
        this.direction = 0;
        this.attribute = 0;
    }

    public ManeuverElement(int n, short s, short s2) {
        this.element = n;
        this.direction = s;
        this.attribute = s2;
    }

    public int getElement() {
        return this.element;
    }

    public short getDirection() {
        return this.direction;
    }

    public short getAttribute() {
        return this.attribute;
    }

    public String toString() {
        StringWriter stringWriter = new StringWriter();
        stringWriter.write("ManeuverElement(");
        stringWriter.write(String.valueOf(this.element));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.direction));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.attribute));
        stringWriter.write(")");
        return stringWriter.toString();
    }
}

