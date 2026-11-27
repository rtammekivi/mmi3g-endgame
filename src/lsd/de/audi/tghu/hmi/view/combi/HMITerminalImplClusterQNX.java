/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.hmi.view.combi;

import de.audi.tghu.hmi.view.AbstractCellFactory;
import de.audi.tghu.hmi.view.AnimationController;
import de.audi.tghu.hmi.view.HMITerminalImpl;
import de.audi.tghu.hmi.view.Layout;
import de.audi.tghu.hmi.view.RedrawContext;
import de.audi.tghu.hmi.view.WidgetPersistenceManager;
import de.audi.tghu.hmi.view.combi.AnimationControllerCombi;
import de.audi.tghu.hmi.view.combi.CellFactoryCombi;
import de.audi.tghu.hmi.view.combi.CombiStringUtility;
import de.audi.tghu.hmi.view.combi.HWGManagerCombi;
import de.audi.tghu.hmi.view.combi.LayoutCombi;

public class HMITerminalImplClusterQNX
extends HMITerminalImpl {
    public HMITerminalImplClusterQNX(int n, int n2, int n3) {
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
        this.cellFactory = this.generateCellFactory();
        this.layout = this.generateLayout();
        this.hwgManager = new HWGManagerCombi(this.terminalID);
        this.stringUtility = new CombiStringUtility(this);
        this.redrawContext = new RedrawContext();
        this.animationController = this.generateAnimationController();
        this.animationController.setTerminal(this);
        this.animationController.start();
        this.widgetPersistence = new WidgetPersistenceManager();
        this.started = true;
    }

    public void stop() {
        this.started = false;
        this.cellFactory.resetFactory();
    }
}

