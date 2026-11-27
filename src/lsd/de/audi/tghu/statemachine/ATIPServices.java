/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.statemachine;

import de.audi.atip.base.Framework;
import de.audi.atip.error.DumpInfoProvider;
import de.audi.atip.error.ErrorManager;
import de.audi.atip.hmi.HMIService;
import de.audi.atip.hmi.KbdService;
import de.audi.atip.log.LogChannelFactory;
import de.audi.atip.sysapp.SpeedThresholdListener;
import de.audi.atip.sysapp.SysApp;
import de.audi.atip.sysapp.SysConst;

public final class ATIPServices {
    private static boolean initialised = false;
    private static LogChannelFactory logChFactory;
    private static HMIService hmiSvc;
    private static ErrorManager errorMgr;
    private static SysApp systemApp;
    private static KbdService keyboardSvc;

    public static void init(LogChannelFactory logChannelFactory, HMIService hMIService, ErrorManager errorManager, SysApp sysApp) {
        logChFactory = logChannelFactory;
        hmiSvc = hMIService;
        errorMgr = errorManager;
        systemApp = sysApp;
        initialised = true;
    }

    public static void init() {
        if (initialised) {
            return;
        }
        logChFactory = Framework.getLogChannelFactory();
        hmiSvc = Framework.getHMIService();
        keyboardSvc = Framework.getKeyboardService();
        errorMgr = Framework.getErrorManager();
        systemApp = SysApp.getInstance();
        initialised = true;
    }

    public static void deinit() {
        logChFactory = null;
        hmiSvc = null;
        errorMgr = null;
        systemApp = null;
        initialised = false;
    }

    public static LogChannelFactory getLogChannelFactory() {
        return logChFactory;
    }

    public static HMIService getHMIService() {
        return hmiSvc;
    }

    public static KbdService getKeyboardService() {
        return keyboardSvc;
    }

    public static ErrorManager getErrorManager() {
        return errorMgr;
    }

    public static int getSysConst(int n) {
        return SysConst.getSysConst(n);
    }

    public static void registerSpeedListener(SpeedThresholdListener speedThresholdListener, int n) {
        systemApp.registerCallback(speedThresholdListener, n);
    }

    public static void deregisterSpeedListener(SpeedThresholdListener speedThresholdListener) {
        systemApp.unregisterCallback(speedThresholdListener);
    }

    public static void registerDumpInfoProvider(DumpInfoProvider dumpInfoProvider) {
        if (errorMgr != null) {
            errorMgr.registerDumpInfoProvider(dumpInfoProvider);
        }
    }

    public static void unregisterDumpInfoProvider(DumpInfoProvider dumpInfoProvider) {
        if (errorMgr != null) {
            errorMgr.unregisterDumpInfoProvider(dumpInfoProvider);
        }
    }

    public static void createErrorLog(String string) {
        ATIPServices.createErrorLog(string, null);
    }

    public static void createErrorLog(String string, Exception exception) {
        if (errorMgr != null) {
            errorMgr.handleError(exception, string, 0, 0, 0);
        }
    }
}

