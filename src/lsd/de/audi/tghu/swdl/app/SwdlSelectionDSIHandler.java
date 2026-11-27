// 
// Decompiled by Procyon v0.6.0
// 

package de.audi.tghu.swdl.app;

import org.dsi.ifc.swdlselection.ConfigInfo;
import de.audi.atip.thread.ATIPThreadPool;
import org.dsi.ifc.base.DSIFatalException;
import org.dsi.ifc.base.DSINonFatalException;
import org.dsi.ifc.swdlselection.LameClient;
import org.dsi.ifc.base.DSIBase;
import de.audi.atip.base.Framework;
import de.audi.atip.log.LogChannel;
import org.dsi.ifc.swdlselection.DSISwdlSelection;
import org.dsi.ifc.swdlselection.DSISwdlSelectionListener;

public class SwdlSelectionDSIHandler extends SwdlBaseDSIHandler implements DSISwdlSelectionListener
{
    private static final int[] NOMEDIA;
    private static final String[] EMPTY_LIST_STRING;
    static final boolean SIMULATE;
    private static final int[] META_RESULT_ARGS;
    private static final int[] RELEASE_RESULT_ARGS;
    private static final int RELEASE_NOT_INITIALIZED = -1;
    private SwdlApp swdlApp;
    protected SelectionManager selectionManager;
    protected DSISwdlSelection dsi;
    private boolean lameClientNotification;
    private String lameClientList;
    private int pendingMedium;
    private int pendingRelease;
    private int pendingDestinationMedium;
    private boolean asyncExOcurred;
    private boolean userDefinedMode;
    private LogChannel logBench;
    private static int[] destMedia;
    private static String defIpAddress;
    
    SwdlSelectionDSIHandler(final SwdlApp swdlApp) {
        super("SelectionDSIHandler");
        this.swdlApp = null;
        this.selectionManager = null;
        this.dsi = null;
        this.lameClientNotification = false;
        this.lameClientList = null;
        this.pendingMedium = 0;
        this.pendingRelease = -1;
        this.pendingDestinationMedium = 0;
        this.asyncExOcurred = false;
        this.userDefinedMode = false;
        this.logBench = null;
        this.swdlApp = swdlApp;
        this.logBench = Framework.getLogChannel("Ext.Benchmark");
    }
    
    DSIBase getDSI() {
        return this.dsi;
    }
    
    void deinit() {
        this.dsi = null;
    }
    
    void init(final SelectionManager selectionManager) {
        this.selectionManager = selectionManager;
        this.doStoreNfsIpAddress("");
    }
    
    void reinit(final DSISwdlSelection dsi, final SelectionManager selectionManager) {
        this.init(selectionManager);
        this.dsi = dsi;
        this.setNotification(new short[] { 8, 7 });
        this.waitForLameClients();
    }
    
    void waitForLameClients() {
        if (!this.lameClientNotification) {
            this.setLameClientList(null);
            this.setNotification(new short[] { 1 });
            this.lameClientNotification = true;
        }
    }
    
    void cancelWaitForLameClients() {
        this.clearNotification(new short[] { 1 });
        this.lameClientNotification = false;
    }
    
    public void updateLameClients(final LameClient[] array, final int n) {
        if (this.lameClientNotification && n == 1) {
            try {
                if (null == array || 0 == array.length) {
                    SwdlApp.logDSI.log(1000000, 1114310);
                    this.setLameClientList(null);
                }
                else {
                    SwdlApp.logDSI.log(1000000, 1114311, array.length);
                    final StringBuffer sb = new StringBuffer();
                    for (int i = 0; i < array.length; ++i) {
                        if (i > 0) {
                            sb.append("\n");
                        }
                        sb.append(array[i].deviceId);
                        sb.append("(");
                        sb.append(Integer.toHexString(array[i].mostId));
                        sb.append(")");
                    }
                    this.setLameClientList(sb.toString());
                }
            }
            catch (final Exception ex) {
                this.dsiCallbackError("updateLameClients", ex);
            }
        }
    }
    
    private void setLameClientList(final String lameClientList) {
        this.lameClientList = lameClientList;
        if (lameClientList == null) {
            this.swdlApp.updateLameClients(false, SwdlBaseDSIHandler.getI18nText(177154));
        }
        else {
            this.swdlApp.updateLameClients(true, this.lameClientList);
        }
    }
    
    String getLameClientList() {
        return this.lameClientList;
    }
    
    void requestFocus() {
        if (this.checkDSI("requestFocus")) {
            try {
                this.dsi.setGotFocus(true);
                this.logBench.log(100000, 1114312);
            }
            catch (final DSINonFatalException ex) {
                this.dsiNonFatalError("requestFocus", ex);
            }
            catch (final DSIFatalException ex2) {
                this.dsiFatalError("requestFocus", ex2);
            }
        }
    }
    
    void releaseFocus() {
        if (this.checkDSI("releaseFocus")) {
            try {
                if (this.getPendingReleaseIndex() >= 0) {
                    this.abortSetRelease();
                }
                if (this.getPendingMedium() != 0) {
                    this.abortSetMedium();
                }
                this.dsi.setGotFocus(false);
                this.logBench.log(100000, 1114313);
            }
            catch (final DSINonFatalException ex) {
                this.dsiNonFatalError("releaseFocus", ex);
            }
            catch (final DSIFatalException ex2) {
                this.dsiFatalError("releaseFocus", ex2);
            }
        }
    }
    
    private int getPendingMedium() {
        return this.pendingMedium;
    }
    
    private void setPendingMedium(final int pendingMedium) {
        this.pendingMedium = pendingMedium;
        this.setAsyncExOcurred(false);
    }
    
    private int getPendingDestinationMedium() {
        return this.pendingDestinationMedium;
    }
    
    private void setPendingDestinationMedium(final int pendingDestinationMedium) {
        this.pendingDestinationMedium = pendingDestinationMedium;
        this.setAsyncExOcurred(false);
    }
    
    void doGetSourceMedia() {
        if (this.checkDSI("doGetSourceMedia")) {
            try {
                SwdlApp.logDSI.log(1000000, 1114314);
                this.dsi.getMedia();
            }
            catch (final DSINonFatalException ex) {
                this.dsiNonFatalError("getMedia", ex);
                this.selectionManager.updateSourceMediaList(SwdlSelectionDSIHandler.NOMEDIA);
            }
            catch (final DSIFatalException ex2) {
                this.dsiFatalError("getMedia", ex2);
                this.selectionManager.updateSourceMediaList(SwdlSelectionDSIHandler.NOMEDIA);
            }
        }
    }
    
    public void getMedia(final int[] array) {
        try {
            SwdlApp.logDSI.log(1000000, 1114315, array);
            this.selectionManager.updateSourceMediaList(array);
        }
        catch (final Exception ex) {
            this.dsiCallbackError("getMedia", ex);
        }
    }
    
    void doSetSourceMedium(final int n) {
        if (this.checkDSI("doSetMedium")) {
            try {
                SwdlApp.logDSI.log(1000000, 1114316, n);
                this.setPendingMedium(n);
                this.dsi.setMedium(n);
            }
            catch (final DSINonFatalException ex) {
                this.setPendingMedium(0);
                this.dsiNonFatalError("setMedium", ex);
            }
            catch (final DSIFatalException ex2) {
                this.setPendingMedium(0);
                this.dsiFatalError("setMedium", ex2);
            }
        }
    }
    
    void doGetDestinationMedia() {
        this.selectionManager.updateDestinationMediaList(SwdlSelectionDSIHandler.destMedia);
    }
    
    void doSetDestinationMedium(final int n) {
        if (this.checkDSI("doSetDestinationMedium")) {
            try {
                SwdlApp.logDSI.log(1000000, "SwdlSelection.setFinalizeTarget( %1 )", n);
                this.setPendingDestinationMedium(n);
                this.dsi.setFinalizeTarget(n);
            }
            catch (final DSINonFatalException ex) {
                this.setPendingDestinationMedium(0);
                this.dsiNonFatalError("setFinalizeTarget", ex);
            }
            catch (final DSIFatalException ex2) {
                this.setPendingDestinationMedium(0);
                this.dsiFatalError("setFinalizeTarget", ex2);
            }
        }
    }
    
    private String getReleaseErrorTemplate(final int n) {
        switch (n) {
            case 0: {
                return SwdlBaseDSIHandler.getI18nText(177101);
            }
            case 1: {
                return SwdlBaseDSIHandler.getI18nText(177102);
            }
            case 2: {
                return SwdlBaseDSIHandler.getI18nText(177248);
            }
            case 3: {
                return SwdlBaseDSIHandler.getI18nText(177249);
            }
            case 4: {
                return SwdlBaseDSIHandler.getI18nText(177250);
            }
            case 5: {
                return SwdlBaseDSIHandler.getI18nText(177251);
            }
            case 6: {
                return SwdlBaseDSIHandler.getI18nText(177252);
            }
            case 7: {
                return SwdlBaseDSIHandler.getI18nText(177253);
            }
            case 8: {
                return SwdlBaseDSIHandler.getI18nText(177254);
            }
            case 9: {
                return SwdlBaseDSIHandler.getI18nText(177246);
            }
            case 10: {
                return SwdlBaseDSIHandler.getI18nText(177247);
            }
            default: {
                return null;
            }
        }
    }
    
    private String formatReleaseInfo(final int n, final String s) {
        final String releaseErrorTemplate = this.getReleaseErrorTemplate(n);
        if (releaseErrorTemplate != null) {
            return Utilities.formatMessage(releaseErrorTemplate, Utilities.splitString(s, ' ', SwdlSelectionDSIHandler.RELEASE_RESULT_ARGS[n]));
        }
        return SwdlBaseDSIHandler.getI18nText(177263) + n + "\n" + s;
    }
    
    String getConsistencyMessage(final int n) {
        switch (n) {
            case 0: {
                return SwdlBaseDSIHandler.getI18nText(177101);
            }
            case 1: {
                return SwdlBaseDSIHandler.getI18nText(177102);
            }
            case 2: {
                return SwdlBaseDSIHandler.getI18nText(177105);
            }
            case 3: {
                return SwdlBaseDSIHandler.getI18nText(177103);
            }
            case 4: {
                return SwdlBaseDSIHandler.getI18nText(177104);
            }
            case 5: {
                return SwdlBaseDSIHandler.getI18nText(177106);
            }
            case 6: {
                return SwdlBaseDSIHandler.getI18nText(177107);
            }
            default: {
                return null;
            }
        }
    }
    
    public void setMedium(final int n, final String s, final String[] array) {
        try {
            SwdlApp.logDSI.log(1000000, 1114317, s, n);
            if (this.isAsyncExOcurred()) {
                SwdlApp.logDSI.log(1000000, 1114318);
                this.doSetSourceMedium(this.getPendingMedium());
                return;
            }
            if (this.getPendingMedium() == 0 && !SwdlSelectionDSIHandler.SIMULATE) {
                return;
            }
            this.setPendingMedium(0);
            if (1 == n) {
                for (int i = 0; i < array.length; ++i) {
                    SwdlApp.logDSI.log(10000000, 1114319, array[i]);
                }
                this.selectionManager.updateReleaseList(array, null, 1);
            }
            else {
                this.selectionManager.updateReleaseList(SwdlSelectionDSIHandler.EMPTY_LIST_STRING, this.formatReleaseInfo(n, s), -1);
            }
        }
        catch (final Exception ex) {
            this.dsiCallbackError("setMedium", ex);
        }
    }
    
    public void setFinalizeTarget(final int n, final long n2, final long n3, final long n4) {
        try {
            SwdlApp.logDSI.log(1000000, "<- SwdlSelection.setFinalizeTarget( result: %1 )", n);
            SwdlApp.logDSI.log(1000000, "<- SwdlSelection.setFinalizeTarget ====> freeSize: %1 neededSize: %2 mediumSize: %3 )", n2, n3, n4);
            if (this.isAsyncExOcurred()) {
                SwdlApp.logDSI.log(1000000, "<- SwdlSelection.setFinalizeTarget(): AsyncException encountered! Ignore this response and retry setMedium!");
                this.doSetDestinationMedium(this.getPendingDestinationMedium());
                return;
            }
            this.setPendingDestinationMedium(0);
            this.selectionManager.updateDestinationMedium(n, n2, n3, n4);
        }
        catch (final Exception ex) {
            this.dsiCallbackError("setFinalizeTarget", ex);
        }
    }
    
    void doAbortSetMedium() {
        if (this.checkDSI("abortSetMedium")) {
            try {
                if (this.getPendingMedium() != 0) {
                    this.dsi.abortSetMedium();
                }
            }
            catch (final DSINonFatalException ex) {
                this.dsiNonFatalError("abortSetMedium", ex);
            }
            catch (final DSIFatalException ex2) {
                this.dsiFatalError("abortSetMedium", ex2);
            }
        }
    }
    
    public void abortSetMedium() {
        try {
            SwdlApp.logDSI.log(1000000, 1114320);
            this.setPendingMedium(0);
        }
        catch (final Exception ex) {
            this.dsiCallbackError("setMedium", ex);
        }
    }
    
    private int getPendingReleaseIndex() {
        return this.pendingRelease;
    }
    
    private void setPendingReleaseIndex(final int pendingRelease) {
        this.pendingRelease = pendingRelease;
        this.setAsyncExOcurred(false);
    }
    
    void doSetRelease(final int pendingReleaseIndex) {
        if (this.checkDSI("doSetRelease")) {
            SwdlApp.logDSI.log(1000000, 1114321, pendingReleaseIndex);
            if (pendingReleaseIndex < 0) {
                SwdlApp.logDSI.log(10000, 1114322);
                return;
            }
            try {
                this.setPendingReleaseIndex(pendingReleaseIndex);
                this.dsi.setRelease(pendingReleaseIndex);
            }
            catch (final DSINonFatalException ex) {
                this.dsiNonFatalError("setRelease", ex);
            }
            catch (final DSIFatalException ex2) {
                this.dsiFatalError("setRelease", ex2);
            }
        }
    }
    
    private String getMetainfoErrorTemplate(final int n) {
        switch (n) {
            case 0: {
                return SwdlBaseDSIHandler.getI18nText(177183);
            }
            case 1: {
                return SwdlBaseDSIHandler.getI18nText(177102);
            }
            case 2: {
                return SwdlBaseDSIHandler.getI18nText(177186);
            }
            case 3: {
                return SwdlBaseDSIHandler.getI18nText(177187);
            }
            case 4: {
                return SwdlBaseDSIHandler.getI18nText(177188);
            }
            case 5: {
                return SwdlBaseDSIHandler.getI18nText(177189);
            }
            case 6: {
                return SwdlBaseDSIHandler.getI18nText(177190);
            }
            case 7: {
                return SwdlBaseDSIHandler.getI18nText(177191);
            }
            case 8: {
                return SwdlBaseDSIHandler.getI18nText(177192);
            }
            case 9: {
                return SwdlBaseDSIHandler.getI18nText(177184);
            }
            case 10: {
                return SwdlBaseDSIHandler.getI18nText(177185);
            }
            default: {
                return null;
            }
        }
    }
    
    private String formatMetainfoInfo(final int n, final String s) {
        final String metainfoErrorTemplate = this.getMetainfoErrorTemplate(n);
        if (metainfoErrorTemplate != null) {
            return Utilities.formatMessage(metainfoErrorTemplate, Utilities.splitString(s, ' ', SwdlSelectionDSIHandler.META_RESULT_ARGS[n]));
        }
        return SwdlBaseDSIHandler.getI18nText(177263) + n + "\n" + s;
    }
    
    public void setRelease(final int n, final String s) {
        try {
            SwdlApp.logDSI.log(1000000, 1114323, s, n);
            if (this.isAsyncExOcurred()) {
                SwdlApp.logDSI.log(1000000, 1114324);
                this.doSetRelease(this.getPendingReleaseIndex());
                return;
            }
            if (this.getPendingReleaseIndex() == -1 && !SwdlSelectionDSIHandler.SIMULATE) {
                return;
            }
            this.setPendingReleaseIndex(-1);
            if (1 == n) {
                this.selectionManager.updateReleaseResult(s, 1);
            }
            else {
                this.selectionManager.updateReleaseResult(this.formatMetainfoInfo(n, s), -1);
            }
        }
        catch (final Exception ex) {
            this.dsiCallbackError("setRelease", ex);
        }
    }
    
    void doAbortSetRelease() {
        if (this.checkDSI("daAbortSetRelease")) {
            try {
                if (this.getPendingReleaseIndex() != -1) {
                    this.dsi.abortSetRelease();
                }
            }
            catch (final DSINonFatalException ex) {
                this.dsiNonFatalError("abortSetRelease", ex);
            }
            catch (final DSIFatalException ex2) {
                this.dsiFatalError("abortSetRelease", ex2);
            }
        }
    }
    
    public void abortSetRelease() {
        try {
            SwdlApp.logDSI.log(1000000, 1114325);
            this.setPendingReleaseIndex(-1);
        }
        catch (final Exception ex) {
            this.dsiCallbackError("abortSetRelease", ex);
        }
    }
    
    void doGetUserDefindeAllowed() {
        if (this.checkDSI("doGetUserDefindeAllowed")) {
            try {
                this.dsi.getUserDefinedAllowed();
            }
            catch (final DSINonFatalException ex) {
                this.dsiNonFatalError("getUserDefinedAllowed", ex);
            }
            catch (final DSIFatalException ex2) {
                this.dsiFatalError("getUserDefinedAllowed", ex2);
            }
        }
    }
    
    public void getUserDefinedAllowed(final boolean b) {
        try {
            SwdlApp.logDSI.log(10000000, 1114326, b);
            this.selectionManager.updateUserDefinedAllowed(b);
        }
        catch (final Exception ex) {
            this.dsiCallbackError("updateUserDefinedAllowed", ex);
        }
    }
    
    void doSetInstallationType(final boolean installationType) {
        this.userDefinedMode = !installationType;
        if (this.checkDSI("doSetIntallationType")) {
            try {
                this.dsi.setInstallationType(installationType);
            }
            catch (final DSINonFatalException ex) {
                this.dsiNonFatalError("doSetInstallationType", installationType ? "true" : "false", ex);
            }
            catch (final DSIFatalException ex2) {
                this.dsiFatalError("doSetInstallationType", installationType ? "true" : "false", ex2);
            }
        }
    }
    
    public boolean isUserDefinedAllowed() {
        return this.userDefinedMode;
    }
    
    void doSetTargetLanguage(final short targetLanguage) {
        if (this.checkDSI("doSetTargetLanguage")) {
            try {
                this.dsi.setTargetLanguage(targetLanguage);
            }
            catch (final DSINonFatalException ex) {
                this.dsiNonFatalError("doSetTargetLanguage", targetLanguage, ex);
            }
            catch (final DSIFatalException ex2) {
                this.dsiFatalError("doSetTargetLanguage", targetLanguage, ex2);
            }
        }
    }
    
    public void setTargetLanguage(final short n) {
        try {
            SwdlApp.logDSI.log(10000000, 1114327, n);
            this.selectionManager.updateSelectedLanguage(n);
        }
        catch (final Exception ex) {
            this.dsiCallbackError("setTargetLanguage", ex);
        }
    }
    
    void doGetIncompatibleDevices() {
        if (this.checkDSI("doGetIncompatibleDevices")) {
            try {
                this.dsi.getIncompatibleDevices();
            }
            catch (final DSINonFatalException ex) {
                this.dsiNonFatalError("getIncompatibleDevices", ex);
            }
            catch (final DSIFatalException ex2) {
                this.dsiFatalError("getIncompatibleDevices", ex2);
            }
        }
    }
    
    public void getIncompatibleDevices(final String[] array, final String[] array2) {
        try {
            SwdlApp.logDSI.log(10000000, 1114328);
            for (int i = 0; i < array.length; ++i) {
                SwdlApp.logDSI.log(10000000, 1114329, array[i], array2[i]);
            }
            this.selectionManager.updateIncompatibleDevices(array, array2);
        }
        catch (final Exception ex) {
            this.dsiCallbackError("getIncompatibleDevices", ex);
        }
    }
    
    void doCheckConsistency() {
        if (this.checkDSI("doCheckConsistency")) {
            try {
                this.dsi.checkConsistency();
            }
            catch (final DSINonFatalException ex) {
                this.dsiNonFatalError("checkConsistency", ex);
            }
            catch (final DSIFatalException ex2) {
                this.dsiFatalError("checkConsistency", ex2);
            }
        }
    }
    
    public void checkConsistency(final int n) {
        try {
            SwdlApp.logDSI.log(10000000, 1114330, n);
            this.selectionManager.updateConsistency(n);
        }
        catch (final Exception ex) {
            this.dsiCallbackError("checkConsistency", ex);
        }
    }
    
    public void checkConsistencyEx(final int n, final boolean b, final String s, final int n2) {
        try {
            SwdlApp.logDSI.log(10000000, 1114331, Integer.toString(n), "" + b, s);
            this.selectionManager.updateConsistency(n, b, s, n2);
        }
        catch (final Exception ex) {
            this.dsiCallbackError("checkConsistencyEx", ex);
        }
    }
    
    public void doStartVersionUpload() {
        this.checkDSI("doStartVersionUpload");
    }
    
    public void startVersionUpload(final boolean b) {
        try {
            SwdlApp.logDSI.log(10000000, 1114332, b);
            this.selectionManager.versionUploadDone(b);
        }
        catch (final Exception ex) {
            this.dsiCallbackError("startVersionUpload", ex);
        }
    }
    
    public void abortVersionUpload() {
        if (this.checkDSI("abortVersionUpload")) {
            try {
                this.dsi.abortVersionUpload();
                this.logBench.log(100000, 1114333);
            }
            catch (final DSINonFatalException ex) {
                this.dsiNonFatalError("abortVersionUpload", ex);
            }
            catch (final DSIFatalException ex2) {
                this.dsiFatalError("abortVersionUpload", ex2);
            }
        }
    }
    
    public void endVersionUpload() {
        if (this.checkDSI("endVersionUpload")) {
            try {
                this.dsi.endVersionUpload();
                this.logBench.log(100000, 1114334);
            }
            catch (final DSINonFatalException ex) {
                this.dsiNonFatalError("endVersionUpload", ex);
            }
            catch (final DSIFatalException ex2) {
                this.dsiFatalError("endVersionUpload", ex2);
            }
        }
    }
    
    void startDownload() {
        if (this.checkDSI("startDownload")) {
            try {
                this.dsi.startDownload();
                this.logBench.log(100000, 1114335);
            }
            catch (final DSINonFatalException ex) {
                this.dsiNonFatalError("startDownload", ex);
            }
            catch (final DSIFatalException ex2) {
                this.dsiFatalError("startDownload", ex2);
            }
        }
    }
    
    void doStoreNfsIpAddress(final String defIpAddress) {
        if (this.checkDSI("doStoreNfsIpAddress")) {
            try {
                this.dsi.storeNfsIpAddress(defIpAddress);
            }
            catch (final DSINonFatalException ex) {
                this.dsiNonFatalError("doStoreNfsIpAddress", defIpAddress, ex);
            }
            catch (final DSIFatalException ex2) {
                this.dsiFatalError("doStoreNfsIpAddress", defIpAddress, ex2);
            }
        }
        if (SwdlSelectionDSIHandler.SIMULATE) {
            if (defIpAddress.length() > 0) {
                SwdlSelectionDSIHandler.defIpAddress = defIpAddress;
            }
            ATIPThreadPool.getDefault().execute(new Runnable() {
                public void run() {
                    Utilities.sleep(500L);
                    SwdlSelectionDSIHandler.this.storeNfsIpAddress(SwdlSelectionDSIHandler.defIpAddress);
                }
            });
        }
    }
    
    public void storeNfsIpAddress(final String s) {
        try {
            SwdlApp.logDSI.log(10000000, 1114336, s);
            this.selectionManager.updateNfsIpAddress(s);
        }
        catch (final Exception ex) {
            this.dsiCallbackError("storeNfsIpAddress", ex);
        }
    }
    
    void setAsyncExOcurred(final boolean asyncExOcurred) {
        this.asyncExOcurred = asyncExOcurred;
    }
    
    boolean isAsyncExOcurred() {
        return this.asyncExOcurred;
    }
    
    public void asyncException(final int n, final String s, final int n2) {
        switch (n2) {
            case 1005: {
                if (this.getPendingMedium() != 0) {
                    this.setAsyncExOcurred(true);
                    SwdlApp.logDSI.log(100000, 1114337, s, n, n2);
                    return;
                }
                break;
            }
            case 1006: {
                if (this.getPendingReleaseIndex() >= 0) {
                    this.setAsyncExOcurred(true);
                    SwdlApp.logDSI.log(100000, 1114338, s, n, n2);
                    return;
                }
                break;
            }
        }
        super.asyncException(n, s, n2);
    }
    
    public void doSetUserSwdl(final boolean userSwdl) {
        if (this.checkDSI("doSetUserSwdl")) {
            try {
                this.dsi.setUserSwdl(userSwdl);
            }
            catch (final DSINonFatalException ex) {
                this.dsiNonFatalError("setUserSwdl", "" + userSwdl, ex);
            }
            catch (final DSIFatalException ex2) {
                this.dsiFatalError("setUserSwdl", "" + userSwdl, ex2);
            }
        }
    }
    
    public void updateUserSwdl(final boolean b, final int n) {
    }
    
    public void updateSoftwareEnabling(final int[] array, final int n) {
    }
    
    public void encryptFile(final String s, final int n) {
    }
    
    public void updateIllegalFSCs(final int[] array, final int n) {
    }
    
    public void updateLimitedLifetime(final boolean b, final int n) {
    }
    
    public void updateEngineering(final boolean b, final int n) {
    }
    
    public void checkSignature(final boolean b, final String s) {
    }
    
    public void getPublicKey(final short[] array, final boolean b) {
    }
    
    public void updateAreFSCsSigned(final boolean b, final int n) {
    }
    
    public void updateRingNotOK(final boolean b, final int n) {
        if (n == 1) {
            try {
                SwdlApp.logDSI.log(1000000, 1114339, b);
                if (b) {
                    this.selectionManager.updateRingNotOk(b);
                }
            }
            catch (final Exception ex) {
                this.dsiCallbackError("updateRingNotOK", ex);
            }
        }
        else {
            SwdlApp.logDSI.log(1000000, 1114340, b);
        }
    }
    
    public void checkSingleFsc(final int n, final int n2) {
    }
    
    public void decryptFile(final String s, final int n) {
    }
    
    public void updateEndDownload(final boolean b, final int n) {
    }
    
    public void updateConfigCheck(final ConfigInfo configInfo, final int n) {
    }
    
    public void updateConfigFinalize(final ConfigInfo configInfo, final int n) {
    }
    
    public void updateConfigPrepare(final String s, final int n) {
    }
    
    public void getFinalizeTargets(final int[] array) {
    }
    
    public void updateInsertedSDCards(final byte b, final int n) {
    }
    
    public void updateUnitType(final int n, final int n2) {
    }
    
    static {
        NOMEDIA = new int[0];
        EMPTY_LIST_STRING = new String[0];
        SIMULATE = "true".equals(System.getProperty("SimulateSWDL"));
        META_RESULT_ARGS = new int[] { 0, 0, 1, 1, 2, 1, 1, 2, 1, 2, 2 };
        RELEASE_RESULT_ARGS = new int[] { 0, 0, 1, 1, 2, 1, 1, 1, 1, 2, 2, 0 };
        SwdlSelectionDSIHandler.destMedia = new int[] { 4, 5 };
        SwdlSelectionDSIHandler.defIpAddress = "10.1.180.27";
    }
}
