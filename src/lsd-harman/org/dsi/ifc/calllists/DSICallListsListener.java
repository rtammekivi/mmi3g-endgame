/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.calllists;

import org.dsi.ifc.base.DSIListener;
import org.dsi.ifc.calllists.ListEntry;

public interface DSICallListsListener
extends DSIListener {
    public void updateMEDataValidity(int var1, int var2);

    public void updateLastDialedNumbersHU(ListEntry[] var1, int var2);

    public void updateLastDialedNumbersME(ListEntry[] var1, int var2);

    public void updateLastAnsweredNumbersHU(ListEntry[] var1, int var2);

    public void updateLastAnsweredNumbersME(ListEntry[] var1, int var2);

    public void updateMissedNumbersHU(ListEntry[] var1, int var2);

    public void updateMissedNumbersME(ListEntry[] var1, int var2);

    public void updateMissedCallIndicator(int var1, int var2);

    public void updateIsReverted(boolean var1, int var2);
}

