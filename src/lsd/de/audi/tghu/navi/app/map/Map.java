// 
// Decompiled by Procyon v0.6.0
// 

package de.audi.tghu.navi.app.map;

import org.dsi.ifc.mapviewer.PoiTypeVisibility;
import de.audi.atip.storage.StorageManager;
import de.audi.atip.interapp.maptmc.MapService;
import org.dsi.ifc.mapviewer.DSIMapViewer;
import de.audi.atip.base.Framework;
import de.audi.atip.log.LogChannel;

class Map implements MapConsts
{
    private static Map sInstance;
    private LogChannel mLogChannel;
    private Context[] mContext;
    private int mActiveContext;
    private int mOldActiveContext;
    private int mForcedContext;
    
    public static synchronized Map GetInstance() {
        if (Map.sInstance == null) {
            Map.sInstance = new Map();
        }
        return Map.sInstance;
    }
    
    private Map() {
        this.mActiveContext = 0;
        this.mOldActiveContext = 0;
        this.mForcedContext = -1;
        this.mLogChannel = Framework.getLogChannel("App.Map.Main");
        this.mContext = new Context[23];
        this.mContext[0] = new Context();
        this.mContext[1] = new CtxInit();
        this.mContext[2] = new CtxLoadState();
        this.mContext[3] = new CtxHidden();
        this.mContext[4] = new CtxSetup();
        this.mContext[5] = new CtxRouteCalculating();
        this.mContext[6] = new CtxAltRoutesSelection();
        this.mContext[7] = new CtxPositionMap();
        this.mContext[8] = new CtxDetailMap();
        this.mContext[9] = new CtxAutozoomPositionMap();
        this.mContext[10] = new CtxManoeuvrezoomPositionMap();
        this.mContext[11] = new CtxOverviewMap();
        this.mContext[12] = new CtxDestinationMap();
        this.mContext[13] = new CtxCrosshairMap();
        this.mContext[14] = new CtxCrosshairEnterInMap();
        this.mContext[15] = new CtxCrosshairSetupMap();
        this.mContext[16] = new CtxPOIMap();
        this.mContext[17] = new CtxPOIContainerMap();
        this.mContext[18] = new CtxScrollOnRoute();
        this.mContext[19] = new CtxTMCMap();
        this.mContext[20] = new CtxSpeedAndFlowMap();
        this.mContext[21] = new CtxRCCIMap();
        this.mContext[22] = new CtxBlockInRoute();
    }
    
    public void setDSIMapViewer(final DSIMapViewer dsiMapViewer) {
        MVRequest.GetInstance().setDSIMapViewer(dsiMapViewer);
        this.init();
    }
    
    private void init() {
        this.switchToContext(1);
    }
    
    private void forceSwitchToContext(int mActiveContext) {
        synchronized (this) {
            final Context context = this.mContext[this.mActiveContext];
            if (!context.getManoeuvreZoomDisabledWithReturn() && context.getZoomEngineState() == 3 && (context.getSetupAutoZoom() == 0 || context.getSetupAutoZoom() == -1)) {
                switch (mActiveContext) {
                    case 12: {
                        context.setSwitchbackToDestinationMap(true);
                        context.setSwitchbackToOverviewMap(false);
                        context.setSwitchbackToDetailMap(false);
                        mActiveContext = 10;
                        break;
                    }
                    case 11: {
                        context.setSwitchbackToDestinationMap(false);
                        context.setSwitchbackToOverviewMap(true);
                        context.setSwitchbackToDetailMap(false);
                        mActiveContext = 10;
                        break;
                    }
                    case 8: {
                        context.setSwitchbackToDestinationMap(false);
                        context.setSwitchbackToOverviewMap(false);
                        context.setSwitchbackToDetailMap(true);
                        mActiveContext = 10;
                        break;
                    }
                    case 10: {
                        context.setSwitchbackToDestinationMap(false);
                        context.setSwitchbackToOverviewMap(false);
                        context.setSwitchbackToDetailMap(false);
                        break;
                    }
                }
            }
            else {
                context.setSwitchbackToDestinationMap(false);
                context.setSwitchbackToOverviewMap(false);
                context.setSwitchbackToDetailMap(false);
            }
            this.mOldActiveContext = this.mActiveContext;
            this.mActiveContext = mActiveContext;
            this.mContext[this.mOldActiveContext].exit();
            this.mLogChannel.log(1000000, 263152);
            this.mLogChannel.log(1000000, 263153, this.getActiveContext().getClass().getName());
            this.mLogChannel.log(1000000, 263152);
            this.mContext[this.mActiveContext].enter();
        }
    }
    
    void switchToContext(final int n) {
        if (this.mActiveContext == n) {
            this.mLogChannel.log(1000000, 263154, n);
            return;
        }
        this.forceSwitchToContext(n);
    }
    
    private int determineShownContext() {
        int mForcedContext = 7;
        switch (this.getActiveContext().getSetupMapType()) {
            case 0: {
                mForcedContext = 12;
                break;
            }
            case 1:
            case 2: {
                mForcedContext = 7;
                switch (this.getActiveContext().getSetupAutoZoom()) {
                    case -1: {
                        mForcedContext = 9;
                        break;
                    }
                    case 0: {
                        mForcedContext = 10;
                        break;
                    }
                }
                break;
            }
            case 3: {
                mForcedContext = 11;
                if (!this.getActiveContext().getRGActive()) {
                    mForcedContext = 7;
                    break;
                }
                break;
            }
            default:
        }
        if (this.mForcedContext != -1) {
            mForcedContext = this.mForcedContext;
            this.mForcedContext = -1;
        }
        return mForcedContext;
    }
    
    void forceSwitchToAShownContext() {
        this.forceSwitchToContext(this.determineShownContext());
    }
    
    void switchToAShownContext() {
        this.switchToContext(this.determineShownContext());
    }
    
    void forceContext(final int mForcedContext) {
        this.mLogChannel.log(1000000, "Map#forceContext(%1)", mForcedContext);
        this.mForcedContext = mForcedContext;
    }
    
    Context getActiveContext() {
        return this.mContext[this.mActiveContext];
    }
    
    int getActiveContextIndex() {
        return this.mActiveContext;
    }
    
    int getOldActiveContextIndex() {
        return this.mOldActiveContext;
    }
    
    MapService getTMCMap() {
        return (MapService)this.mContext[19];
    }
    
    void saveInt(final int n, final int[] array) {
        final StorageManager storageManager = Framework.getStorageManager();
        if (storageManager != null) {
            storageManager.setInt(array, n);
        }
        else {
            this.mLogChannel.log(10000, 263155);
        }
    }
    
    void saveBoolean(final boolean b, final int[] array) {
        final StorageManager storageManager = Framework.getStorageManager();
        if (storageManager != null) {
            storageManager.setBoolean(array, b);
        }
        else {
            this.mLogChannel.log(10000, 263155);
        }
    }
    
    void savePoiTypeVisibilityArray(final PoiTypeVisibility[] array, final int[] array2, final int[] array3) {
        final StorageManager storageManager = Framework.getStorageManager();
        final long[] array4 = new long[array.length];
        final boolean[] array5 = new boolean[array.length];
        for (int i = 0; i < array.length; ++i) {
            array4[i] = (int)array[i].getPoiType();
            array5[i] = array[i].isVisible();
            this.mLogChannel.log(1000000, 263156, i, array4[i], array5[i] ? 1 : 0);
        }
        if (storageManager != null) {
            storageManager.setLongArray(array2, array4);
            storageManager.setBooleanArray(array3, array5);
        }
        else {
            this.mLogChannel.log(10000, 263155);
        }
    }
    
    void restartOverviewMapTimer() {
        ((CtxOverviewMap)this.mContext[11]).restartTimer();
    }
    
    void cancelOverviewMapTimer() {
        ((CtxOverviewMap)this.mContext[11]).cancelTimer();
    }
    
    CtxAltRoutesSelection getAltRoutesSelection() {
        return (CtxAltRoutesSelection)this.mContext[6];
    }
    
    CtxDestinationMap getDestinationMap() {
        return (CtxDestinationMap)this.mContext[12];
    }
    
    CtxOverviewMap getOverviewMap() {
        return (CtxOverviewMap)this.mContext[11];
    }
    
    CtxPositionMap getPositionMap() {
        return (CtxPositionMap)this.mContext[7];
    }
    
    static {
        Map.sInstance = null;
    }
}
