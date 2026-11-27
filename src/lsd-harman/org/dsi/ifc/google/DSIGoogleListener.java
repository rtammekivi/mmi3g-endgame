/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.google;

import org.dsi.ifc.base.DSIListener;
import org.dsi.ifc.google.GooglePOIValuelist;

public interface DSIGoogleListener
extends DSIListener {
    public void poiResult(int var1);

    public void poiValueList(GooglePOIValuelist var1, int var2, int var3);
}

