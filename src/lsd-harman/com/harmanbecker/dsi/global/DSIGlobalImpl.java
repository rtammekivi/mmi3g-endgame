/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.global;

import com.harmanbecker.dsi.base.DSIBaseImpl;
import com.harmanbecker.dsi.base.DSIManager;
import org.dsi.ifc.base.DSIFatalException;
import org.dsi.ifc.base.DSIListener;
import org.dsi.ifc.base.DSINonFatalException;
import org.dsi.ifc.global.DSIGlobal;

public class DSIGlobalImpl
extends DSIBaseImpl {
    static final short COMPONENTTYPE_DSIGLOBAL = -2;

    public DSIGlobalImpl(DSIManager dSIManager) {
        super((short)-2, 0, dSIManager);
    }

    public void setNotification(DSIListener dSIListener) throws DSIFatalException, DSINonFatalException {
    }

    public final short[] getAllAttributes() {
        return null;
    }

    public final String getServiceAdapterVersion() {
        return null;
    }

    public Class getServiceAdapterInterfaceClass() {
        return DSIGlobal.class;
    }

    public int getChannelNumber() {
        return 0;
    }
}

