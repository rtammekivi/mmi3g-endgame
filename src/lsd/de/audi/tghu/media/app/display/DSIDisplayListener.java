/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.media.app.display;

import de.audi.tghu.media.app.display.DisplayManager;
import org.dsi.ifc.displaymanagement.DSIDisplayManagementListener;

public class DSIDisplayListener
implements DSIDisplayManagementListener {
    private final DisplayManager manager;

    DSIDisplayListener(DisplayManager displayManager) {
        this.manager = displayManager;
    }

    public void getBrightness(int n, int n2) {
        this.manager.logger.display.log(10000000, 131791, (long)n, (long)n2);
        this.manager.ranges.updateBrightness(n2);
    }

    public void getContrast(int n, int n2) {
        this.manager.logger.display.log(10000000, 131792, (long)n, (long)n2);
        this.manager.ranges.updateContrast(n2);
    }

    public void getColor(int n, int n2) {
        this.manager.logger.display.log(10000000, 131793, (long)n, (long)n2);
        this.manager.ranges.updateColor(n2);
    }

    public void getTint(int n, int n2) {
        this.manager.logger.display.log(10000000, 131794, (long)n, (long)n2);
        this.manager.ranges.updateTint(n2);
    }

    public void asyncException(int n, String string, int n2) {
        this.manager.logger.display.log(10000000, 131795, (Object)string, (long)n, (long)n2);
    }

    public void activeContext(int n, int n2) {
    }

    public void getExtents(int n, int n2, int n3) {
    }

    public void fadeStarted(int n, int n2) {
    }

    public void fadeComplete(int n, int n2) {
    }

    public void getDisplayPower(int n, int n2) {
    }
}

