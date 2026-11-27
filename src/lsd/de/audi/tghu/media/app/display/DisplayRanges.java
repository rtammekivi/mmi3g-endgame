/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.media.app.display;

import de.audi.atip.hmi.model.RangeListener;
import de.audi.atip.hmi.modelaccess.RangeModelApp;
import de.audi.tghu.media.app.display.DisplayManager;

public class DisplayRanges
implements RangeListener {
    public static final int DEFAULT = 0;
    private static final int MIN = -120;
    private static final int MAX = 120;
    private static final int STEPS = 10;
    private static final byte SETUP_TYPE_BRIGHTNESS = 1;
    private static final byte SETUP_TYPE_CONTRAST = 2;
    private static final byte SETUP_TYPE_COLOR = 3;
    private static final byte SETUP_TYPE_TINT = 4;
    private static final byte TINT_DISABLED = 0;
    private static final byte TINT_ENABLED = 1;
    private final DisplayManager manager;
    private boolean noDSIUpdatePending = true;
    private boolean settingsChanged = false;

    DisplayRanges(DisplayManager displayManager) {
        this.manager = displayManager;
        this.manager.mmb.displayBrightnessRange.setLimits(-120, 120, 10);
        this.manager.mmb.displayColourRange.setLimits(-120, 120, 10);
        this.manager.mmb.displayContrastRange.setLimits(-120, 120, 10);
        this.manager.mmb.displayTintRange.setLimits(-120, 120, 10);
        this.manager.mmb.displayBrightnessRange.setValue(0);
        this.manager.mmb.displayColourRange.setValue(0);
        this.manager.mmb.displayContrastRange.setValue(0);
        this.manager.mmb.displayTintRange.setValue(0);
        this.manager.mmb.displayBrightnessRange.setRangeListener(this);
        this.manager.mmb.displayColourRange.setRangeListener(this);
        this.manager.mmb.displayContrastRange.setRangeListener(this);
        this.manager.mmb.displayTintRange.setRangeListener(this);
        this.manager.mmb.displayTintRange.setStatus(0);
    }

    public void decrement(int n, int n2) {
        this.change(n, -n2);
    }

    public void increment(int n, int n2) {
        this.change(n, n2);
    }

    public void keyPressed(int n) {
    }

    public void keyReleased(int n) {
    }

    public void keyTyped(int n) {
        this.manager.updateDisplayContextModel();
        switch (n) {
            case 20057: {
                this.manager.logger.display.log(10000000, 131796);
                this.manager.mmb.displaySetupTypeChoice.setValue(1);
                this.manager.mmb.displayBrightnessRange.fireEvent(0);
                break;
            }
            case 20058: {
                this.manager.logger.display.log(10000000, 131797);
                this.manager.mmb.displaySetupTypeChoice.setValue(3);
                this.manager.mmb.displayColourRange.fireEvent(0);
                break;
            }
            case 20061: {
                this.manager.logger.display.log(10000000, 131798);
                this.manager.mmb.displaySetupTypeChoice.setValue(2);
                this.manager.mmb.displayContrastRange.fireEvent(0);
                break;
            }
            case 20063: {
                this.manager.logger.display.log(10000000, 131799);
                this.manager.mmb.displaySetupTypeChoice.setValue(4);
                this.manager.mmb.displayTintRange.fireEvent(0);
                break;
            }
            default: {
                this.manager.logger.display.log(10000, 131800, (long)n);
            }
        }
    }

    private int normalize(int n, RangeModelApp rangeModelApp) {
        int n2 = rangeModelApp.getStep();
        n = (int)Math.floor(n / n2);
        return n * n2;
    }

    void resetDSIUpdateState() {
        this.noDSIUpdatePending = true;
    }

    void setTintMode(boolean bl) {
        this.manager.logger.display.log(10000000, 131801, bl);
        if (bl) {
            this.manager.mmb.displayTintRange.setStatus(1);
        } else {
            this.manager.mmb.displayTintRange.setStatus(0);
        }
    }

    int getBrightness() {
        return this.manager.mmb.displayBrightnessRange.getValue();
    }

    void updateBrightness(int n) {
        n = this.normalize(n, this.manager.mmb.displayBrightnessRange);
        this.manager.mmb.displayBrightnessRange.setValue(n);
        this.noDSIUpdatePending = true;
    }

    int getColor() {
        return this.manager.mmb.displayColourRange.getValue();
    }

    void updateColor(int n) {
        n = this.normalize(n, this.manager.mmb.displayColourRange);
        this.manager.mmb.displayColourRange.setValue(n);
        this.noDSIUpdatePending = true;
    }

    int getContrast() {
        return this.manager.mmb.displayContrastRange.getValue();
    }

    void updateContrast(int n) {
        n = this.normalize(n, this.manager.mmb.displayContrastRange);
        this.manager.mmb.displayContrastRange.setValue(n);
        this.noDSIUpdatePending = true;
    }

    int getTint() {
        return this.manager.mmb.displayTintRange.getValue();
    }

    void updateTint(int n) {
        n = this.normalize(n, this.manager.mmb.displayTintRange);
        this.manager.mmb.displayTintRange.setValue(n);
        this.noDSIUpdatePending = true;
    }

    boolean haveSettingsChanged() {
        if (this.settingsChanged) {
            this.settingsChanged = false;
            return true;
        }
        return false;
    }

    private void change(int n, int n2) {
        if (this.noDSIUpdatePending) {
            this.noDSIUpdatePending = false;
            this.settingsChanged = true;
            switch (n) {
                case 20057:
                    int n3 = this.calculateNewValue(this.manager.mmb.displayBrightnessRange, n2, "Brightness");
                    this.manager.dsi.setBrightness(n3);
                    break;
                case 20058:
                    int n4 = this.calculateNewValue(this.manager.mmb.displayColourRange, n2, "Color");
                    this.manager.dsi.setColor(n4);
                    break;
                case 20061:
                    int n5 = this.calculateNewValue(this.manager.mmb.displayContrastRange, n2, "Contrast");
                    this.manager.dsi.setContrast(n5);
                    break;
                case 20063:
                    int n6 = this.calculateNewValue(this.manager.mmb.displayTintRange, n2, "Tint");
                    this.manager.dsi.setTint(n6);
                    break;
                default:
                    this.manager.logger.display.log(10000, 131802, (long)n);
            }
        }
    }

    private int calculateNewValue(RangeModelApp rangeModelApp, int n, String string) {
        int n2 = rangeModelApp.getValue() + n;
        int n3 = rangeModelApp.getMinimum();
        int n4 = rangeModelApp.getMaximum();
        if (n < 0 && n2 <= n3) {
            this.manager.logger.display.log(10000000, 131803, (Object)string, (long)n3);
            return n3;
        }
        if (n > 0 && n2 >= n4) {
            this.manager.logger.display.log(10000000, 131804, (Object)string, (long)n4);
            return n4;
        }
        this.manager.logger.display.log(10000000, 131805, (Object)string, (long)n);
        return n2;
    }
}

