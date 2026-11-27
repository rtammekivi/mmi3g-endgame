/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.hmi.view.combi;

import de.audi.tghu.hmi.view.AbstractCellFactory;
import de.audi.tghu.hmi.view.AnimationController;
import de.audi.tghu.hmi.view.HMITerminalImpl;
import de.audi.tghu.hmi.view.Layout;
import de.audi.tghu.hmi.view.combi.AnimationControllerCombi;
import de.audi.tghu.hmi.view.combi.CellFactoryCombi;
import de.audi.tghu.hmi.view.combi.LayoutCombi;

public class HMITerminalImplClusterWin
extends HMITerminalImpl {
    public HMITerminalImplClusterWin(int n, int n2, int n3) {
        this.terminalID = n;
        this.imageCacheSizeStandard = n2;
        this.imageCacheSizePOI = n3;
    }

    protected Layout generateLayout() {
        return new LayoutCombi();
    }

    protected AbstractCellFactory generateCellFactory() {
        return new CellFactoryCombi(this);
    }

    protected AnimationController generateAnimationController() {
        return new AnimationControllerCombi();
    }

    public void start() {
        if (System.getProperty("showcombi") != null) {
            super.start();
        }
    }

    public void stop() {
        if (System.getProperty("showcombi") != null) {
            super.stop();
        }
    }
}

