/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.sdarstuner;

import java.io.StringWriter;

public class CategoryInfo {
    public short CategoryNumber;
    public String ShortLabel;
    public String FullLabel;

    public CategoryInfo() {
        this.CategoryNumber = 0;
        this.ShortLabel = null;
        this.FullLabel = null;
    }

    public CategoryInfo(short s, String string, String string2) {
        this.CategoryNumber = s;
        this.ShortLabel = string;
        this.FullLabel = string2;
    }

    public short getCategoryNumber() {
        return this.CategoryNumber;
    }

    public String getShortLabel() {
        return this.ShortLabel;
    }

    public String getFullLabel() {
        return this.FullLabel;
    }

    public String toString() {
        StringWriter stringWriter = new StringWriter();
        stringWriter.write("CategoryInfo(");
        stringWriter.write(String.valueOf(this.CategoryNumber));
        stringWriter.write(",");
        stringWriter.write(this.ShortLabel);
        stringWriter.write(",");
        stringWriter.write(this.FullLabel);
        stringWriter.write(")");
        return stringWriter.toString();
    }
}

