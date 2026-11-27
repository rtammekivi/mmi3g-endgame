/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.carclimate;

import java.io.StringWriter;

public class ACSetupInfo {
    public int row;
    public int column;
    public int dropDownBoxRow;
    public boolean gUIDataValid;

    public ACSetupInfo() {
        this.row = 0;
        this.column = 0;
        this.dropDownBoxRow = 0;
        this.gUIDataValid = false;
    }

    public ACSetupInfo(int n, int n2, int n3, boolean bl) {
        this.row = n;
        this.column = n2;
        this.dropDownBoxRow = n3;
        this.gUIDataValid = bl;
    }

    public int getRow() {
        return this.row;
    }

    public int getColumn() {
        return this.column;
    }

    public int getDropDownBoxRow() {
        return this.dropDownBoxRow;
    }

    public boolean isGUIDataValid() {
        return this.gUIDataValid;
    }

    public String toString() {
        StringWriter stringWriter = new StringWriter();
        stringWriter.write("ACSetupInfo(");
        stringWriter.write(String.valueOf(this.row));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.column));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.dropDownBoxRow));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.gUIDataValid));
        stringWriter.write(")");
        return stringWriter.toString();
    }
}

