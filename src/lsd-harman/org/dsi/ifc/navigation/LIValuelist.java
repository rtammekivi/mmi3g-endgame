/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.navigation;

import java.io.StringWriter;
import org.dsi.ifc.navigation.LIValuelistelement;

public class LIValuelist {
    public LIValuelistelement[] list;
    public boolean hasNextPage;
    public boolean hasPrevPage;

    public LIValuelist() {
        this.list = null;
        this.hasNextPage = false;
        this.hasPrevPage = false;
    }

    public LIValuelist(LIValuelistelement[] lIValuelistelementArray, boolean bl, boolean bl2) {
        this.list = lIValuelistelementArray;
        this.hasNextPage = bl;
        this.hasPrevPage = bl2;
    }

    public LIValuelistelement[] getList() {
        return this.list;
    }

    public boolean isHasNextPage() {
        return this.hasNextPage;
    }

    public boolean isHasPrevPage() {
        return this.hasPrevPage;
    }

    public String toString() {
        StringWriter stringWriter = new StringWriter();
        stringWriter.write("LIValuelist(");
        if (null == this.list) {
            stringWriter.write("<null>");
        } else {
            for (int i = 0; i < this.list.length; ++i) {
                stringWriter.write(this.list[i].toString());
            }
        }
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.hasNextPage));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.hasPrevPage));
        stringWriter.write(")");
        return stringWriter.toString();
    }
}

