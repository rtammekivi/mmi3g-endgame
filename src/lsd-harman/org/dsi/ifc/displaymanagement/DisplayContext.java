/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.displaymanagement;

import java.io.StringWriter;

public class DisplayContext {
    public int id;
    public int[] displayableList;

    public DisplayContext() {
        this.id = 0;
        this.displayableList = null;
    }

    public DisplayContext(int n, int[] nArray) {
        this.id = n;
        this.displayableList = nArray;
    }

    public int getId() {
        return this.id;
    }

    public int[] getDisplayableList() {
        return this.displayableList;
    }

    public String toString() {
        StringWriter stringWriter = new StringWriter();
        stringWriter.write("DisplayContext(");
        stringWriter.write(String.valueOf(this.id));
        stringWriter.write(",");
        if (null == this.displayableList) {
            stringWriter.write("<null>");
        } else {
            for (int i = 0; i < this.displayableList.length; ++i) {
                stringWriter.write(String.valueOf(this.displayableList[i]));
            }
        }
        stringWriter.write(")");
        return stringWriter.toString();
    }
}

