/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.sdsmanager.app;

import de.audi.atip.log.LogChannel;
import de.audi.atip.sds.GCFConst;
import de.audi.atip.sds.GCFContainer;
import de.audi.atip.sds.SDSApplication;
import de.audi.atip.sds.SDSCall;
import de.audi.atip.sds.SDSCallContainer;
import de.audi.atip.statemachine.ap.SDSManagerActionProxy;
import de.audi.tghu.sdsmanager.app.AppSDSManager;
import de.audi.tghu.sdsmanager.app.SDSAdapter;
import de.audi.tghu.sdsmanager.app.SDSVCHelper;
import java.util.ArrayList;
import java.util.Collection;
import java.util.HashMap;
import java.util.Iterator;
import java.util.List;
import java.util.Map;
import java.util.Set;

final class SDSDispatcher {
    private static SDSDispatcher instance = null;
    private static final int INIT_BUCKETS = 80;
    private LogChannel lc;
    private Map idMap = new HashMap();
    private Map commandMap = new HashMap((int)80);
    private SDSManagerActionProxy vcHandler;

    static SDSDispatcher getInstance(SDSManagerActionProxy sDSManagerActionProxy, LogChannel logChannel) {
        if (instance == null) {
            instance = new SDSDispatcher((SDSManagerActionProxy)sDSManagerActionProxy, (LogChannel)logChannel);
        }
        return instance;
    }

    static SDSDispatcher getInstance() {
        return instance;
    }

    private SDSDispatcher(SDSManagerActionProxy sDSManagerActionProxy, LogChannel logChannel) {
        this.vcHandler = sDSManagerActionProxy;
        this.lc = logChannel;
    }

    void stop() {
        instance = null;
        this.lc = null;
        this.idMap = null;
        this.commandMap = null;
    }

    synchronized void registerApplication(SDSApplication sDSApplication, int n) {
        this.lc.log((int)10000000, (int)1311021, (Object)sDSApplication.getClass().getName(), (long)((long)n));
        Integer n2 = new Integer((int)n);
        if (this.idMap.containsKey((Object)n2)) {
            this.lc.log((int)10000, (int)1311022, (long)((long)n));
            return;
        }
        if (this.idMap.containsValue((Object)sDSApplication)) {
            this.lc.log((int)10000, (int)1311023, (Object)sDSApplication);
            return;
        }
        this.idMap.put((Object)n2, (Object)sDSApplication);
        int[] nArray = sDSApplication.getCommands();
        if (nArray == null || nArray.length == 0) {
            this.lc.log((int)100000, (int)1311024);
            return;
        }
        int n3 = nArray.length;
        for (int i = 0; i < n3; ++i) {
            int n4 = nArray[i];
            Integer n5 = new Integer((int)n4);
            List list = (List)this.commandMap.get((Object)n5);
            this.lc.log((int)10000000, (int)1311025, (Object)n5, (Object)SDSCall.getName((int)n4));
            if (list == null) {
                list = new ArrayList();
                this.commandMap.put((Object)n5, (Object)list);
            }
            list.add((Object)sDSApplication);
        }
    }

    synchronized void unregisterApplication(SDSApplication sDSApplication, int n) {
        this.lc.log((int)1000000, (int)1311026, (Object)sDSApplication.getClass().getName(), (long)((long)n));
        SDSApplication sDSApplication2 = (SDSApplication)this.idMap.remove((Object)new Integer((int)n));
        if (sDSApplication2 != sDSApplication) {
            this.lc.log((int)100000, (int)1311027);
        }
        Iterator iterator = this.commandMap.keySet().iterator();
        while (iterator.hasNext()) {
            Integer n2 = (Integer)iterator.next();
            List list = (List)this.commandMap.get((Object)n2);
            if (list != null) {
                this.lc.log((int)10000000, (int)1311028, (long)((long)n), (long)((long)n2.intValue()));
                list.remove((Object)sDSApplication);
            }
        }
    }

    synchronized boolean dispatchSDSCommand(int n, String string, String string2, int n2) {
        SDSCall sDSCall;
        List list;
        SDSApplication sDSApplication;
        this.lc.log((int)10000000, (int)1311029, (Object)string2, (long)((long)n), (long)((long)n2));
        sDSCall = SDSCall.getCall((int)n);
        list = (List)this.commandMap.get((Object)new Integer((int)n));
        if (list == null || list.isEmpty()) {
            this.lc.log((int)10000, (int)1311030, (Object)sDSCall);
            return false;
        }
        if (list.size() == 1) {
            this.lc.log((int)10000000, (int)1311031, (Object)sDSCall);
            sDSApplication = (SDSApplication)list.get((int)0);
        } else {
            sDSApplication = this.getTargetApplication((int)n, (String)string2, (int)n2);
            if (sDSApplication == null || !list.contains((Object)sDSApplication)) {
                this.lc.log((int)100000, (int)1311032, (Object)sDSCall);
                return false;
            }
        }
        this.lc.log((int)10000000, (int)1311033, (Object)sDSApplication.getClass().getName());
        sDSApplication.processCommand((int)n, (String)string, (String)string2);
        this.lc.log((int)10000000, (int)1311034);
        return true;
    }

    private SDSApplication getTargetApplication(int n, String string, int n2) {
        AppSDSManager appSDSManager = AppSDSManager.getInstance();
        if (n == SDSCallContainer.SYSTEM_APPSET.id) {
            appSDSManager.removeADBPopups();
            return this.getTargetAppSet((String)string);
        }
        if (n == SDSCallContainer.SYSTEM_VIDEOSET.id) {
            appSDSManager.removeADBPopups();
            return this.getTargetVideoSet((String)string);
        }
        if (n == SDSCallContainer.SYSTEM_LISTHIDE.id) {
            return this.getTargetListHide();
        }
        if (n == SDSCallContainer.SYSTEM_LISTSHOW.id) {
            return this.getTargetListShow((String)string);
        }
        if (n == SDSCallContainer.SYSTEM_TEXTHIGHLIGHT.id) {
            return this.getTargetTextHighlight();
        }
        if (n == SDSCallContainer.SYSTEM_TEFILERELEASE.id || n == SDSCallContainer.SYSTEM_TEFILEREQUEST.id) {
            return this.getTargetTEFile((String)string);
        }
        if (n == SDSCallContainer.SYSTEM_VEDATAGET.id) {
            return this.getTargetVE((int)n2);
        }
        if (n == SDSCallContainer.SYSTEM_VEDELETE.id || n == SDSCallContainer.SYSTEM_VELISTGET.id) {
            return this.getTargetVE((int)GCFContainer.VE_CATEGORY.getValue((String)string).id);
        }
        return this.getActiveApplication();
    }

    private SDSApplication getTargetAppSet(String string) {
        GCFConst gCFConst = GCFContainer.SYSTEM_APPLICATION_SET.getValue((String)string);
        this.lc.log((int)10000000, (int)1311035, (Object)gCFConst.name);
        int n = 14;
        int n2 = SDSVCHelper.getAPVideoContext((int)gCFConst.id);
        if (this.vcHandler.isMapContext((int)n2)) {
            this.lc.log((int)10000000, (int)1311036);
            n = this.getNavModuleID();
        } else if (this.vcHandler.isTVContext((int)n2)) {
            this.lc.log((int)10000000, (int)1311037);
            n = 2;
        } else {
            this.lc.log((int)10000000, (int)1311038, (long)((long)n2));
        }
        return (SDSApplication)this.idMap.get((Object)new Integer((int)n));
    }

    private SDSApplication getTargetListShow(String string) {
        int n = GCFContainer.LIST_MODE.getValue((String)string).id;
        int n2 = 14;
        if (n == GCFContainer.SYSTEM_LIST_MODE_NAVI.id || n == GCFContainer.SYSTEM_LIST_MODE_POI.id) {
            n2 = this.getNavModuleID();
        } else {
            this.lc.log((int)100000, (int)1311039, (Object)string);
        }
        return (SDSApplication)this.idMap.get((Object)new Integer((int)n2));
    }

    private SDSApplication getTargetListHide() {
        int n = this.retrieveVideoContextID();
        this.lc.log((int)10000000, (int)0x140140, (long)((long)n));
        int n2 = 14;
        if (this.vcHandler.isNaviContext((int)n)) {
            n2 = this.getNavModuleID();
        } else if (this.vcHandler.isADBContext((int)n)) {
            n2 = 7;
        } else {
            this.lc.log((int)10000000, (int)0x140141, (long)((long)n));
        }
        return (SDSApplication)this.idMap.get((Object)new Integer((int)n2));
    }

    private SDSApplication getTargetTextHighlight() {
        int n = this.retrieveVideoContextID();
        this.lc.log((int)10000000, (int)1311042, (long)((long)n));
        int n2 = 14;
        if (this.vcHandler.isTunerContext((int)n) && !SDSAdapter.getInstance().isSDSHelpActive()) {
            this.lc.log((int)10000000, (int)1311043);
            n2 = 1;
        } else {
            this.lc.log((int)10000000, (int)0x140144, (long)((long)n));
        }
        return (SDSApplication)this.idMap.get((Object)new Integer((int)n2));
    }

    private SDSApplication getTargetTEFile(String string) {
        int n = GCFContainer.TE_CATEGORY.getValue((String)string).id;
        int n2 = 14;
        if (n == GCFContainer.TE_CATEGORY_ADDRESS.id) {
            this.lc.log((int)10000000, (int)1311045);
            n2 = 7;
        } else if (n == GCFContainer.TE_CATEGORY_TUNER_FM.id) {
            this.lc.log((int)10000000, (int)1311046);
            n2 = 1;
        } else if (n == GCFContainer.TE_CATEGORY_TUNER_ENSEMBLE.id) {
            this.lc.log((int)10000000, (int)1311047);
            n2 = 1;
        } else {
            this.lc.log((int)100000, (int)1311048, (Object)string);
        }
        return (SDSApplication)this.idMap.get((Object)new Integer((int)n2));
    }

    private SDSApplication getTargetVE(int n) {
        int n2 = 14;
        if (n == GCFContainer.VE_CATEGORY_ADDRESS.id) {
            this.lc.log((int)10000000, (int)1311049);
            n2 = 7;
        } else if (n == GCFContainer.VE_CATEGORY_MEDIA.id || n == GCFContainer.VE_CATEGORY_MEDIA_CURRENT.id) {
            this.lc.log((int)10000000, (int)1311050);
            n2 = 2;
        } else if (n == GCFContainer.VE_CATEGORY_TUNER.id) {
            this.lc.log((int)10000000, (int)1311051);
            n2 = 1;
        } else {
            this.lc.log((int)100000, (int)1311052, (long)((long)n));
        }
        return (SDSApplication)this.idMap.get((Object)new Integer((int)n2));
    }

    private SDSApplication getTargetVideoSet(String string) {
        GCFConst gCFConst = GCFContainer.SYSTEM_VIDEO_APPLICATION.getValue((String)string);
        this.lc.log((int)10000000, (int)1311053, (Object)gCFConst.name);
        return this.getApplication((int)SDSVCHelper.getAPVideoContext((int)gCFConst.id));
    }

    private SDSApplication getActiveApplication() {
        int n = this.retrieveVideoContextID();
        this.lc.log((int)10000000, (int)1311054, (long)((long)n));
        return this.getApplication((int)n);
    }

    SDSApplication getApplication(int n) {
        int n2 = 14;
        if (this.vcHandler.isADBContext((int)n)) {
            this.lc.log((int)10000000, (int)1311055);
            n2 = 7;
        } else if (this.vcHandler.isMapContext((int)n)) {
            this.lc.log((int)10000000, (int)1311056);
            n2 = this.getNavModuleID();
        } else if (this.vcHandler.isMediaContext((int)n)) {
            this.lc.log((int)10000000, (int)1311057);
            n2 = 2;
        } else if (this.vcHandler.isNaviContext((int)n)) {
            this.lc.log((int)10000000, (int)1311058);
            n2 = this.getNavModuleID();
        } else if (this.vcHandler.isPhoneContext((int)n)) {
            this.lc.log((int)10000000, (int)1311059);
            n2 = 3;
        } else if (this.vcHandler.isTMCContext((int)n)) {
            this.lc.log((int)10000000, (int)1311060);
            n2 = 5;
        } else if (this.vcHandler.isTunerContext((int)n)) {
            this.lc.log((int)10000000, (int)1311061);
            n2 = 1;
        } else if (this.vcHandler.isTVContext((int)n)) {
            this.lc.log((int)10000000, (int)1311062);
            n2 = 2;
        } else {
            this.lc.log((int)100000, (int)1311063, (long)((long)n));
        }
        return (SDSApplication)this.idMap.get((Object)new Integer((int)n2));
    }

    private int getNavModuleID() {
        if (AppSDSManager.isAsiaVariant()) {
            this.lc.log((int)10000000, (int)1311064);
            return 8;
        }
        this.lc.log((int)10000000, (int)1311065);
        return 4;
    }

    synchronized int[] getApplicationIDs() {
        Set set = this.idMap.keySet();
        int n = set.size();
        int[] nArray = new int[n];
        int n2 = 0;
        Iterator iterator = set.iterator();
        boolean bl = iterator.hasNext();
        while (bl) {
            nArray[n2++] = ((Integer)iterator.next()).intValue();
            bl = iterator.hasNext();
        }
        return nArray;
    }

    synchronized int[] getSDSCallIDs() {
        Set set = this.commandMap.keySet();
        int n = set.size();
        int[] nArray = new int[n];
        int n2 = 0;
        Iterator iterator = set.iterator();
        boolean bl = iterator.hasNext();
        while (bl) {
            nArray[n2++] = ((Integer)iterator.next()).intValue();
            bl = iterator.hasNext();
        }
        return nArray;
    }

    SDSApplication[] getRegisteredApplications() {
        final Collection values = this.idMap.values();
        return (SDSApplication[])(Object)values.toArray(new SDSApplication[values.size()]);
    }

    GCFConst retrieveVideoContext() {
        return GCFConst.getGCFConst((int)SDSVCHelper.getGCFVideoContext((int)this.vcHandler.retrieveVideoContext()));
    }

    int retrieveVideoContextID() {
        int n = this.vcHandler.retrieveVideoContext();
        this.lc.log((int)10000000, (int)1311066, (Object)GCFConst.getGCFConst((int)SDSVCHelper.getGCFVideoContext((int)n)), (long)((long)n));
        return n;
    }
}

