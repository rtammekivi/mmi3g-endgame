/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.media.app.display;

import de.audi.tghu.media.app.display.DisplayManager;
import org.dsi.ifc.displaymanagement.DSIDisplayManagement;

public class DSIDisplayHandler {
    private static final int NO_VALUE = Integer.MIN_VALUE;
    private static final int CALL_COLOR_SET = 0;
    private static final int CALL_CONTRAST_SET = 1;
    private static final int CALL_TINT_SET = 2;
    private static final int CALL_BRIGHTNESS_SET = 3;
    private static final int CALL_COLOR_GET = 4;
    private static final int CALL_CONTRAST_GET = 5;
    private static final int CALL_TINT_GET = 6;
    private static final int CALL_BRIGHTNESS_GET = 7;
    private final DisplayManager manager;
    private DSIDisplayManagement dsi;

    DSIDisplayHandler(DisplayManager displayManager) {
        this.manager = displayManager;
    }

    void register(DSIDisplayManagement dSIDisplayManagement) {
        this.dsi = dSIDisplayManagement;
    }

    void getSettings(int n) {
        if (this.dsi == null) {
            this.manager.logger.display.log(100000, 131779);
            return;
        }
        try {
            this.manager.logger.display.log(10000000, 131780, (long)n);
            this.dsi.getBrightness(n);
            this.manager.logger.display.log(10000000, 131781, (long)n);
            this.dsi.getColor(n);
            this.manager.logger.display.log(10000000, 131782, (long)n);
            this.dsi.getContrast(n);
            this.manager.logger.display.log(10000000, 131783, (long)n);
            this.dsi.getTint(n);
        }
        catch (Exception exception) {
            this.manager.logger.display.log(10000, 131784, (Throwable)exception);
        }
    }

    void setColor(int n) {
        this.callDSI(0, n, "setColor");
        this.callDSI(4, Integer.MIN_VALUE, "getColor");
    }

    void setContrast(int n) {
        this.callDSI(1, n, "setContrast");
        this.callDSI(5, Integer.MIN_VALUE, "getContrast");
    }

    void setTint(int n) {
        this.callDSI(2, n, "setTint");
        this.callDSI(6, Integer.MIN_VALUE, "getTint");
    }

    void setBrightness(int n) {
        this.callDSI(3, n, "setBrightness");
        this.callDSI(7, Integer.MIN_VALUE, "getBrightness");
    }

    private void callDSI(int n, int n2, String string) {
        if (this.dsi == null) {
            this.manager.logger.display.log(10000, 131785, (Object)string);
            return;
        }
        int n3 = this.manager.getActiveDisplayable();
        if (n3 == -1) {
            this.manager.logger.display.log(10000, 131786, (Object)string);
            return;
        }
        if (n2 == Integer.MIN_VALUE) {
            this.manager.logger.display.log(10000000, 131787, (Object)string, (long)n3, (long)n2);
        } else {
            this.manager.logger.display.log(10000000, 131788, (Object)string, (long)n3, (long)n2);
        }
        try {
            switch (n) {
                case 0: {
                    this.dsi.setColor(n3, n2);
                    break;
                }
                case 1: {
                    this.dsi.setContrast(n3, n2);
                    break;
                }
                case 3: {
                    this.dsi.setBrightness(n3, n2);
                    break;
                }
                case 2: {
                    this.dsi.setTint(n3, n2);
                    break;
                }
                case 4: {
                    this.dsi.getColor(n3);
                    break;
                }
                case 5: {
                    this.dsi.getContrast(n3);
                    break;
                }
                case 7: {
                    this.dsi.getBrightness(n3);
                    break;
                }
                case 6: {
                    this.dsi.getTint(n3);
                    break;
                }
                default: {
                    this.manager.logger.display.log(10000, 131789, (long)n);
                    break;
                }
            }
        }
        catch (Exception exception) {
            this.manager.logger.display.log(10000, 131790, (Object)string, (Throwable)exception);
        }
    }
}

