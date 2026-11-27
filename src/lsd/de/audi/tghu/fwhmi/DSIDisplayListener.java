/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.fwhmi;

import de.audi.atip.base.Framework;
import de.audi.atip.log.LogChannel;
import de.audi.tghu.fwhmi.DisplayManager;
import org.dsi.ifc.displaymanagement.DSIDisplayManagementListener;

public class DSIDisplayListener
implements DSIDisplayManagementListener {
    DisplayManager manager;
    LogChannel log;

    public DSIDisplayListener(DisplayManager displayManager) {
        this.manager = displayManager;
        this.log = Framework.getLogChannel("Fw.Display");
    }

    public void getExtents(int n, int n2, int n3) {
    }

    public void activeContext(int n, int n2) {
        this.log.log(10000000, 2032329, (long)n2, (long)n);
        this.manager.setActiveContext(n);
    }

    public void fadeStarted(int n, int n2) {
    }

    public void fadeComplete(int n, int n2) {
    }

    public void getDisplayPower(int n, int n2) {
    }

    public void getBrightness(int n, int n2) {
        this.log.log(10000000, 2032330, (long)n, (long)n2);
    }

    public void getContrast(int n, int n2) {
        this.log.log(10000000, 2032331, (long)n, (long)n2);
    }

    public void getColor(int n, int n2) {
        this.log.log(10000000, 2032332, (long)n, (long)n2);
    }

    public void getTint(int n, int n2) {
    }

    public void asyncException(int n, String string, int n2) {
        this.log.log(10000, "DSIDisplayListener#asyncException errorCode: %2, errorMessage: %1, requestType: %3", (Object)string, (long)n, (long)n2);
    }
}

