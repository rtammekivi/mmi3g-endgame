/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.google;

import org.dsi.ifc.base.StringUtils;
import org.dsi.ifc.google.GooglePOIValuelistElement;

public class GooglePOIValuelist {
    public GooglePOIValuelistElement[] list;

    public GooglePOIValuelist() {
        this.list = null;
    }

    public GooglePOIValuelist(GooglePOIValuelistElement[] googlePOIValuelistElementArray) {
        this.list = googlePOIValuelistElementArray;
    }

    public GooglePOIValuelistElement[] getList() {
        return this.list;
    }

    public String toString() {
        StringBuffer stringBuffer = new StringBuffer();
        stringBuffer.append("GooglePOIValuelistelement {");
        stringBuffer.append("list=");
        stringBuffer.append(StringUtils.arrayToString(this.list));
        stringBuffer.append(", ");
        stringBuffer.append("}");
        return stringBuffer.toString();
    }
}

