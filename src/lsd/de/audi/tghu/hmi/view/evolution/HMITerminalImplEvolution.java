/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.hmi.view.evolution;

import de.audi.atip.sysapp.SysConst;
import de.audi.tghu.hmi.view.AbstractCellFactory;
import de.audi.tghu.hmi.view.AnimationController;
import de.audi.tghu.hmi.view.HMITerminalImpl;
import de.audi.tghu.hmi.view.Layout;
import de.audi.tghu.hmi.view.Theme;
import de.audi.tghu.hmi.view.evolution.AnimationControllerEvolution;
import de.audi.tghu.hmi.view.evolution.CellFactoryEvolution;
import de.audi.tghu.hmi.view.evolution.LayoutEvolution;

public class HMITerminalImplEvolution
extends HMITerminalImpl {
    static {
        Theme.enable();
    }

    public HMITerminalImplEvolution(int n, int n2, int n3, int n4) {
        this.terminalID = n;
        this.imageCacheSizeStandard = n2;
        this.imageCacheSizePOI = n3;
        this.imageCacheSizeRessourceIcons = n4;
    }

    protected Layout generateLayout() {
        return new LayoutEvolution();
    }

    protected AbstractCellFactory generateCellFactory() {
        return new CellFactoryEvolution(this);
    }

    protected AnimationController generateAnimationController() {
        return new AnimationControllerEvolution();
    }

    public void start() {
        super.start();
        this.stringUtility.setAbbreviationMode(0);
    }

    protected String getBinSizes() {
        int n = SysConst.getSysConst(30);
        if (n == 3 || n == 4) {
            return System.getProperty("binSizes", "1-600:2-4-2,1-600:17-4-2,1-600:18-4-2,1-600:49-4-2,1-82:33-32-2,1-33:33-60-15,1-64:64-25-5,1-77:96-20-10,1-108:52-20-10,1-128:50-1-1,1-208:45-1-1,1-500:250-1-1,1-500:50-8-2,1-204:160-3-1,1-158:204-20-5,1-225:225-10-1,1-800:60-3-1,1-130:450-4-2,1-317:282-4-1,1-290:33-1-1,1-290:102-1-1,1-800:480-2-1,1-450:50-12-1,1-450:300-4-1,3-512:512-9-1,3-450:45-6-1,3-450:300-2-2,3-74:245-2-2,3-60:60-7-7,3-100:40-1-1");
        }
        return System.getProperty("binSizes", "1-600:2-4-2,1-600:17-4-2,1-600:18-4-2,1-600:49-4-2,1-90:120-32-2,1-33:33-60-15,1-64:64-25-5,1-77:96-20-10,1-108:52-20-10,1-128:50-1-1,1-208:45-1-1,1-500:250-1-1,1-500:50-8-2,1-204:160-3-1,1-158:204-20-5,1-225:225-10-1,1-800:60-3-1,1-130:450-4-2,1-317:282-4-1,1-290:33-1-1,1-290:102-1-1,1-800:480-2-1,1-450:50-12-1,1-450:300-4-1,3-512:512-9-1,3-450:45-6-1,3-450:300-2-2,3-74:245-2-2,3-60:60-7-7,3-100:40-1-1");
    }
}

