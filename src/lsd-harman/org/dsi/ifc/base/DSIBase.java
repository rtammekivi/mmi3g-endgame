/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.base;

import org.dsi.ifc.base.DSIFatalException;
import org.dsi.ifc.base.DSIListener;
import org.dsi.ifc.base.DSINonFatalException;

public interface DSIBase {
    public static final String DEVICE_NAME = "DEVICE_NAME";
    public static final String DEVICE_INSTANCE = "DEVICE_INSTANCE";
    public static final int DEVICETYPE_INVALID = -1;

    public String getServiceAdapterVersion();

    public void setNotification(short[] var1, DSIListener var2) throws DSIFatalException, DSINonFatalException;

    public void setNotification(short var1, DSIListener var2) throws DSIFatalException, DSINonFatalException;

    public void setNotification(DSIListener var1) throws DSIFatalException, DSINonFatalException;

    public void clearNotification(short[] var1, DSIListener var2) throws DSIFatalException, DSINonFatalException;

    public void clearNotification(short var1, DSIListener var2) throws DSIFatalException, DSINonFatalException;

    public void clearNotification(DSIListener var1) throws DSIFatalException, DSINonFatalException;

    public String getName();
}

