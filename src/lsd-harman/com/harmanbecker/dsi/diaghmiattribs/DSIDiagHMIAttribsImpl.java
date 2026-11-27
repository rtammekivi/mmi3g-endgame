/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.diaghmiattribs;

import com.harmanbecker.dsi.base.DSIBaseImpl;
import com.harmanbecker.dsi.base.DSIManager;
import org.dsi.ifc.base.DSIFatalException;
import org.dsi.ifc.base.DSIListener;
import org.dsi.ifc.base.DSINonFatalException;
import org.dsi.ifc.diaghmiattribs.DSIDiagHMIAttribs;
import org.dsi.ifc.diaghmiattribs.DSIDiagHMIAttribsListener;

public class DSIDiagHMIAttribsImpl
extends DSIBaseImpl
implements DSIDiagHMIAttribs {
    public static final short COMPONENTTYPE = 60;
    public static final short ET_UNITTYPES = 1;

    public DSIDiagHMIAttribsImpl(DSIManager dSIManager) {
        super((short)60, 0, dSIManager);
    }

    public DSIDiagHMIAttribsImpl(DSIManager dSIManager, int n) {
        super((short)60, n, dSIManager);
    }

    public DSIDiagHMIAttribsImpl(DSIManager dSIManager, int n, int n2) {
        super((short)60, n, n2, dSIManager);
    }

    public String getServiceAdapterVersion() {
        return "4.0G1.138.3";
    }

    public Class getServiceAdapterInterfaceClass() {
        return DSIDiagHMIAttribs.class;
    }

    public void setNotification(DSIListener dSIListener) throws DSIFatalException, DSINonFatalException {
        this.setNotification(dSIListener, this.getAllAttributes(), DSIDiagHMIAttribsListener.class.getName());
    }

    public void setNotification(short[] sArray, DSIListener dSIListener) throws DSIFatalException, DSINonFatalException {
        this.setNotification(dSIListener, sArray, DSIDiagHMIAttribsListener.class.getName());
    }

    public short[] getAllAttributes() {
        if (null == this.attributes) {
            short[] sArray = new short[]{1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13};
            this.attributes = sArray;
        }
        return this.attributes;
    }
}

