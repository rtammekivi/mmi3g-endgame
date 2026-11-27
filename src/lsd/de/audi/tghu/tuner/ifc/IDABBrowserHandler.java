/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.tuner.ifc;

import org.dsi.ifc.base.DSIBase;
import org.dsi.ifc.base.DSIListener;

public interface IDABBrowserHandler {
    public void setDeviceService(DSIBase var1);

    public int browserEntered();

    public int browserLeft();

    public int reloadURL();

    public int loadURL(String var1);

    public void deleteHistory();

    public DSIListener getDSIListener();
}

