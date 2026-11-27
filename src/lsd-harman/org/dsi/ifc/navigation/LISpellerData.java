/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.navigation;

import java.io.Serializable;
import java.io.StringWriter;

public class LISpellerData
implements Serializable {
    private static final long serialVersionUID = 1L;
    public short[] spellerStateData;

    public LISpellerData() {
        this.spellerStateData = null;
    }

    public LISpellerData(short[] sArray) {
        this.spellerStateData = sArray;
    }

    public short[] getSpellerStateData() {
        return this.spellerStateData;
    }

    public String toString() {
        StringWriter stringWriter = new StringWriter();
        stringWriter.write("LISpellerData(");
        if (null == this.spellerStateData) {
            stringWriter.write("<null>");
        } else {
            for (int i = 0; i < this.spellerStateData.length; ++i) {
                stringWriter.write(String.valueOf(this.spellerStateData[i]));
            }
        }
        stringWriter.write(")");
        return stringWriter.toString();
    }
}

