/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.fwhmi;

import de.audi.atip.base.Framework;
import de.audi.atip.hmi.HMITerminal;
import de.audi.atip.hmi.view.IGUIManager;
import de.audi.atip.log.LogChannel;
import de.audi.tghu.fwhmi.FwHMI;
import java.util.HashMap;

public class HMITerminalRegistry {
    private static final HashMap allTerminals = new HashMap();
    private static String currentSkin;
    private static HMITerminal[] currentTerminals;
    private static LogChannel log;
    private static boolean unsupported;

    private static LogChannel getLog() {
        if (log == null) {
            log = Framework.getLogChannel("Fw.HMIService.HMI");
        }
        return log;
    }

    public static void registerTerminal(int n, String string, HMITerminal hMITerminal) {
        HMITerminalRegistry.getLog().log(1000000, 2032440, (Object)string, (long)n);
        HMITerminal[] hMITerminalArray = (HMITerminal[])(Object)allTerminals.get(string);
        if (hMITerminalArray == null) {
            hMITerminalArray = new HMITerminal[4];
            allTerminals.put(string, hMITerminalArray);
        }
        hMITerminalArray[n] = hMITerminal;
    }

    public static HMITerminal getTerminal(int n) {
        if (currentTerminals == null) {
            HMITerminalRegistry.getLog().log(10000, 2032441, (Object)currentSkin);
            Framework.getErrorManager().handleError(null, "HMITerminalRegistry#getTermihnal no terminals set", 0, 0, 0);
            return null;
        }
        if (currentTerminals[n] != null) {
            if (!currentTerminals[n].isStarted()) {
                currentTerminals[n].start();
            }
        } else {
            FwHMI.logHMIServiceHMI.log(10000, 2032442, (long)n);
            Framework.getErrorManager().handleError(null, "HMITerminalRegistry#getTermihnal no terminals set for terminal", 0, 0, 0);
        }
        return currentTerminals[n];
    }

    public static void setSkin(final String currentSkin) {
        if (!currentSkin.equalsIgnoreCase(HMITerminalRegistry.currentSkin)) {
            stopOldTerminals();
        }
        HMITerminalRegistry.currentSkin = currentSkin;
        HMITerminalRegistry.currentTerminals = (HMITerminal[])(Object)HMITerminalRegistry.allTerminals.get(HMITerminalRegistry.currentSkin);
        if (HMITerminalRegistry.currentTerminals == null) {
            getLog().log(10000, 2032443, currentSkin);
            Framework.getErrorManager().handleError(null, "HMITerminalRegistry#setSkin no terminals set", 0, 0, 0);
        }
        else if (HMITerminalRegistry.unsupported) {
            setUnsupportedDevelopmentBuild(true);
        }
    }

    private static void stopOldTerminals() {
        currentTerminals = (HMITerminal[])(Object)allTerminals.get(currentSkin);
        if (currentTerminals != null) {
            for (int i = 0; i < currentTerminals.length; ++i) {
                if (!(currentTerminals[i] == null || !currentTerminals[i].isStarted())) {
                    currentTerminals[i].stop();
                }
            }
        }
    }

    public static void setUnsupportedDevelopmentBuild(boolean bl) {
        HMITerminalRegistry.getLog().log(1000000, 2032444, bl);
        unsupported = bl;
        if (currentTerminals != null) {
            for (int i = 0; i < currentTerminals.length; ++i) {
                IGUIManager iGUIManager;
                if (!(currentTerminals[i] == null || (iGUIManager = currentTerminals[i].getGUIManager()) == null)) {
                    iGUIManager.setUnsupportedDevelopmentBuild(bl);
                }
            }
        }
    }

    static {
        unsupported = false;
    }
}

