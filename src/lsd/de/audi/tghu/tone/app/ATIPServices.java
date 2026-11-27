/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.tone.app;

import de.audi.atip.base.Framework;
import de.audi.atip.hmi.HMIService;
import de.audi.atip.sysapp.SystemModelBank;

public final class ATIPServices {
    private static SystemModelBank systemModelBank;
    private static HMIService hmiService;

    public static final void init(SystemModelBank systemModelBank, HMIService hMIService) {
        ATIPServices.systemModelBank = systemModelBank;
        hmiService = hMIService;
    }

    public static final void init() {
        ATIPServices.init(Framework.getSysApp().getModelBank(), Framework.getHMIService());
    }

    public static final SystemModelBank getSystemModelBank() {
        return systemModelBank;
    }

    public static final HMIService getHMIService() {
        return hmiService;
    }
}

