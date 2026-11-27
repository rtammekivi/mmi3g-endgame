/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.hmi.view.combi;

import de.audi.tghu.hmi.view.HWGManager;
import de.audi.tghu.hmi.view.ScreenWidget;

public class HWGManagerCombi
extends HWGManager {
    private int menuClippingY;

    public HWGManagerCombi(int n) {
        super(n);
    }

    public void newScreenConnected(ScreenWidget screenWidget) {
    }

    public void makeContextCurrent() {
    }

    public void clearStandardContainerComposites() {
    }

    public void setMenuClipping(int n, float f, float f2, int n2, int n3) {
        this.menuClippingY = (int)f;
    }

    public int getMenuClippingY() {
        return this.menuClippingY;
    }
}

