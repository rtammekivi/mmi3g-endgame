/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.media.app.transfer;

import de.audi.tghu.media.app.VMOptions;
import de.audi.tghu.media.app.data.I18NEntryTypeMap;
import de.audi.tghu.media.app.source.HDDSource;
import de.audi.tghu.media.app.transfer.TransferController;
import de.audi.tghu.media.app.transfer.TransferList;
import java.io.PrintStream;
import org.dsi.ifc.base.DSIFatalException;
import org.dsi.ifc.base.DSIListener;
import org.dsi.ifc.base.DSINonFatalException;
import org.dsi.ifc.mediarecorder.DSIMediaRecorder;
import org.dsi.ifc.mediarecorder.DSIMediaRecorderListener;
import org.dsi.ifc.mediarecorder.DatabaseSpace;
import org.dsi.ifc.mediarecorder.DeletionStatus;
import org.dsi.ifc.mediarecorder.DeviceInfo;
import org.dsi.ifc.mediarecorder.FormatStatus;
import org.dsi.ifc.mediarecorder.ImportStatus;
import org.dsi.ifc.mediarecorder.ListEntry;
import org.dsi.ifc.mediarecorder.MediaInfo;
import org.dsi.ifc.mediarecorder.RecordingLength;

class DSIHandler {
    static final int DEVICE_ID_UNDEFINED = -1;
    static final int MEDIA_ID_UNDEFINED = -1;
    public static final long LS_SIZE_MASK = 0xFFFFFFFL;
    public static final long LS_FLAG_MASK = -268435456L;
    public static final long LS_FLAG_FIRSTPASS_UPDATE = Integer.MIN_VALUE;
    public static final long LS_FLAG_METADATA_UPDATE = 0x40000000L;
    public static final long LS_FLAG_ENTRY_ID_ANCHORS_UNSUPPORTED = 0x20000000L;
    private final TransferController transCtrl;
    private DSIMediaRecorder dsi;
    final MediaRecorderDSIListener dsiListener = new MediaRecorderDSIListener();
    private long activeDeviceID = -1L;
    private long activeMediaID = -1L;
    private long targetDeviceID = -1L;
    private long targetMediaID = -1L;
    private boolean hddScanPassAllCompleted = false;
    private ListEntry[] activeFolderStack = new ListEntry[0];
    private boolean importAborted = false;
    private boolean deletionAborted = false;
    private boolean mediaChanging = false;
    private boolean folderChanging = false;
    private boolean folderChanged = false;
    private boolean listEntryIDAnchorsSupported = true;

    public DSIHandler(TransferController transferController) {
        this.transCtrl = transferController;
    }

    public boolean registerDSI(DSIMediaRecorder dSIMediaRecorder) {
        this.dsi = dSIMediaRecorder;
        this.transCtrl.logger.dsi.log(10000000, 131942);
        try {
            this.dsi.setNotification(new short[]{6, 7, 5, 12, 10, 17, 3, 11, 18, 13, 14, 9, 16, 8, 4, 15}, (DSIListener)this.dsiListener);
        }
        catch (DSINonFatalException dSINonFatalException) {
            this.transCtrl.logger.dsi.log(10000, 131943, (Throwable)dSINonFatalException);
        }
        catch (DSIFatalException dSIFatalException) {
            this.transCtrl.logger.dsi.log(10000, 131944, (Throwable)dSIFatalException);
        }
        return true;
    }

    public void unregisterDSI(DSIMediaRecorder dSIMediaRecorder) {
        if (this.dsi != dSIMediaRecorder) {
            return;
        }
        this.dsi = null;
        this.transCtrl.logger.dsi.log(10000000, 131945);
    }

    public void setHDD(long l, long l2, boolean bl) {
        this.hddScanPassAllCompleted = bl;
        if (l != this.targetDeviceID || l2 != this.targetMediaID) {
            try {
                this.transCtrl.logger.dsi.log(10000000, 131946, l, l2);
                this.dsi.setTargetMedia(l, l2);
                this.targetDeviceID = l;
                this.targetMediaID = l2;
            }
            catch (DSINonFatalException dSINonFatalException) {
                this.transCtrl.logger.dsi.log(10000, 131947, (Throwable)dSINonFatalException);
            }
            catch (DSIFatalException dSIFatalException) {
                this.transCtrl.logger.dsi.log(10000, 131948, (Throwable)dSIFatalException);
            }
        }
    }

    public boolean isHDDScanPassAllCompleted() {
        this.transCtrl.logger.dsi.log(1000000, "[TransCtrl] HDD scan passAll completed: %1", this.hddScanPassAllCompleted);
        return this.hddScanPassAllCompleted;
    }

    public boolean setSource(long l, long l2) {
        this.transCtrl.logger.main.log(1000000, 131949);
        if (l != this.activeDeviceID || l2 != this.activeMediaID) {
            try {
                this.transCtrl.logger.dsi.log(10000000, 131950, l, l2);
                this.mediaChanging = true;
                this.dsi.setActiveMedia(l, l2);
                this.folderChanging = false;
                this.folderChanged = false;
                this.transCtrl.transList.setListRequested(false);
                return true;
            }
            catch (DSINonFatalException dSINonFatalException) {
                this.transCtrl.logger.dsi.log(10000, 131951, (Throwable)dSINonFatalException);
                this.mediaChanging = false;
            }
            catch (DSIFatalException dSIFatalException) {
                this.transCtrl.logger.dsi.log(10000, 131952, (Throwable)dSIFatalException);
                this.mediaChanging = false;
            }
        }
        return false;
    }

    public void setEntryListFilters(int n, int n2) {
        boolean bl = false;
        boolean bl2 = true;
        if (n2 == 1) {
            if (n == 6) {
                bl2 = false;
                bl = false;
            } else if (n == 9) {
                bl2 = true;
                bl = false;
            } else {
                bl2 = true;
                bl = VMOptions.isTransferContentFilterOn();
            }
        }
        this.enableContentFilter(bl);
        this.enableBrowseMode(bl2);
    }

    private void enableBrowseMode(boolean bl) {
        this.transCtrl.logger.dsi.log(10000, 131953);
    }

    private void enableContentFilter(boolean bl) {
        try {
            this.transCtrl.logger.dsi.log(10000000, 131954, (Object)(bl ? "enable" : "disable"));
            this.dsi.enableContentFilter(bl);
        }
        catch (DSINonFatalException dSINonFatalException) {
            this.transCtrl.logger.dsi.log(10000, 131955, (Object)(bl ? "enable" : "disable"));
        }
        catch (DSIFatalException dSIFatalException) {
            this.transCtrl.logger.dsi.log(10000, 131956, (Object)(bl ? "enable" : "disable"));
        }
    }

    public void activeSourceRemoved() {
        this.activeDeviceID = 0L;
        this.activeMediaID = 0L;
    }

    public boolean isSourceActive(long l, long l2) {
        return l == this.activeDeviceID && l2 == this.activeMediaID;
    }

    public long getActiveDeviceID() {
        return this.activeDeviceID;
    }

    public long getActiveMediaID() {
        return this.activeMediaID;
    }

    public boolean changeToSubFolder(long l, int n, String string, String string2, int n2, boolean bl) {
        this.transCtrl.logger.main.log(1000000, 131957);
        int n3 = DSIHandler.getDSEntryType(n);
        ListEntry[] listEntryArray = new ListEntry[this.activeFolderStack.length + 1];
        for (int i = 0; i < this.activeFolderStack.length; ++i) {
            listEntryArray[i] = this.activeFolderStack[i];
        }
        if (bl) {
            string = I18NEntryTypeMap.getI18NKey(n);
        }
        listEntryArray[listEntryArray.length - 1] = new ListEntry(l, string, string2, n3, 0, n2);
        return this.changeFolder(listEntryArray);
    }

    public boolean changeToRootFolder() {
        if (this.activeFolderStack.length > 0) {
            this.transCtrl.logger.main.log(1000000, 131958);
            ListEntry[] listEntryArray = new ListEntry[1];
            listEntryArray[0] = this.activeFolderStack[0];
            return this.changeFolder(listEntryArray);
        }
        return false;
    }

    public boolean isRootFolderActive() {
        return this.activeFolderStack.length == 1;
    }

    public boolean changeToParentFolder() {
        if (this.activeFolderStack.length > 1) {
            this.transCtrl.logger.main.log(1000000, 131959);
            ListEntry[] listEntryArray = new ListEntry[this.activeFolderStack.length - 1];
            for (int i = 0; i < this.activeFolderStack.length - 1; ++i) {
                listEntryArray[i] = this.activeFolderStack[i];
            }
            return this.changeFolder(listEntryArray);
        }
        return false;
    }

    private boolean changeFolder(ListEntry[] listEntryArray) {
        if (this.folderChanging || this.folderChanged) {
            this.transCtrl.logger.dsi.log(10000000, "[TransCtrl] call change folder (e%2 '%1') not possible as another folder change is stil in progress", (Object)listEntryArray[listEntryArray.length - 1].getFilename(), listEntryArray[listEntryArray.length - 1].getEntryID());
            return false;
        }
        this.transCtrl.logger.dsi.log(10000000, 131960, (Object)listEntryArray[listEntryArray.length - 1].getFilename(), listEntryArray[listEntryArray.length - 1].getEntryID());
        try {
            if (VMOptions.isTransferDebugOutputEnabled()) {
                System.out.println("send folder stack d" + listEntryArray.length + ":");
                for (int i = 0; i < listEntryArray.length; ++i) {
                    System.out.println("e" + listEntryArray[i].getEntryID() + " '" + listEntryArray[i].getFilename() + "'");
                }
            }
            this.folderChanging = true;
            this.dsi.changeFolder(listEntryArray);
        }
        catch (DSINonFatalException dSINonFatalException) {
            this.transCtrl.logger.dsi.log(10000, 131961, (Throwable)dSINonFatalException);
            this.folderChanging = false;
            return false;
        }
        catch (DSIFatalException dSIFatalException) {
            this.transCtrl.logger.dsi.log(10000, 131962, (Throwable)dSIFatalException);
            this.folderChanging = false;
            return false;
        }
        this.transCtrl.modelBank.transferDynamicList.setStatus(0);
        this.transCtrl.logger.sm.log(1000000, "[transCtrl] trigger event of transfer list");
        this.transCtrl.modelBank.transferDynamicList.fireEvent(0);
        return true;
    }

    public boolean requestTransferList(long l, int n, int n2, long l2) {
        if (this.transCtrl.transList.getListLength() == -1L) {
            this.transCtrl.logger.main.log(1000000, 131963);
            return true;
        }
        try {
            if (this.listEntryIDAnchorsSupported || l == 0L) {
                this.transCtrl.logger.dsi.log(10000000, 131964, l, (long)n2);
                this.dsi.requestList(l, DSIHandler.getDSEntryType(n), n2, l2);
            } else {
                long l3 = this.transCtrl.transList.getListLength();
                this.transCtrl.logger.dsi.log(10000000, "[TransCtrl] request complete track list (i0 l%1) as anchor entry IDs are not supported", l3);
                this.dsi.requestList(0L, 0, 0, l3);
            }
            this.transCtrl.transList.setListRequested(true);
        }
        catch (DSINonFatalException dSINonFatalException) {
            this.transCtrl.logger.dsi.log(10000, 131965, (Throwable)dSINonFatalException);
            return false;
        }
        catch (DSIFatalException dSIFatalException) {
            this.transCtrl.logger.dsi.log(10000, 131966, (Throwable)dSIFatalException);
            return false;
        }
        return true;
    }

    public boolean selectAll() {
        try {
            long l = this.activeFolderStack[this.activeFolderStack.length - 1].getEntryID();
            int n = this.activeFolderStack[this.activeFolderStack.length - 1].getContentType();
            int n2 = this.transCtrl.getTransferMode() == 2 ? 1 : 0;
            this.transCtrl.logger.dsi.log(10000000, 131967, (Object)(n2 == 0 ? "import" : "delete"), l, (long)n);
            this.dsi.addSelection(true, 1, n2, l, n);
        }
        catch (DSINonFatalException dSINonFatalException) {
            this.transCtrl.logger.dsi.log(10000, 131968, (Throwable)dSINonFatalException);
            return false;
        }
        catch (DSIFatalException dSIFatalException) {
            this.transCtrl.logger.dsi.log(10000, 131969, (Throwable)dSIFatalException);
            return false;
        }
        return true;
    }

    public boolean deselectAll() {
        try {
            long l = this.activeFolderStack[this.activeFolderStack.length - 1].getEntryID();
            int n = this.activeFolderStack[this.activeFolderStack.length - 1].getContentType();
            int n2 = this.transCtrl.getTransferMode() == 2 ? 1 : 0;
            this.transCtrl.logger.dsi.log(10000000, 131970, (Object)(n2 == 0 ? "import" : "delete"), l, (long)n);
            this.dsi.addSelection(false, 1, n2, l, n);
        }
        catch (DSINonFatalException dSINonFatalException) {
            this.transCtrl.logger.dsi.log(10000, 131968, (Throwable)dSINonFatalException);
            return false;
        }
        catch (DSIFatalException dSIFatalException) {
            this.transCtrl.logger.dsi.log(10000, 131969, (Throwable)dSIFatalException);
            return false;
        }
        return true;
    }

    public boolean select(long l, int n) {
        try {
            int n2 = DSIHandler.getDSEntryType(n);
            int n3 = this.transCtrl.getTransferMode() == 2 ? 1 : 0;
            this.transCtrl.logger.dsi.log(10000000, 131971, (Object)(n3 == 0 ? "import" : "delete"), l, (long)n2);
            this.dsi.addSelection(true, 0, n3, l, n2);
        }
        catch (DSINonFatalException dSINonFatalException) {
            this.transCtrl.logger.dsi.log(10000, 131968, (Throwable)dSINonFatalException);
            return false;
        }
        catch (DSIFatalException dSIFatalException) {
            this.transCtrl.logger.dsi.log(10000, 131969, (Throwable)dSIFatalException);
            return false;
        }
        return true;
    }

    public boolean deselect(long l, int n) {
        try {
            int n2 = DSIHandler.getDSEntryType(n);
            int n3 = this.transCtrl.getTransferMode() == 2 ? 1 : 0;
            this.transCtrl.logger.dsi.log(10000000, 131972, l, (long)n2);
            this.dsi.addSelection(false, 0, n3, l, n2);
        }
        catch (DSINonFatalException dSINonFatalException) {
            this.transCtrl.logger.dsi.log(10000, 131968, (Throwable)dSINonFatalException);
            return false;
        }
        catch (DSIFatalException dSIFatalException) {
            this.transCtrl.logger.dsi.log(10000, 131969, (Throwable)dSIFatalException);
            return false;
        }
        return true;
    }

    public void resetSelection() {
        try {
            this.transCtrl.logger.dsi.log(10000000, 131973);
            this.dsi.resetSelection();
        }
        catch (DSINonFatalException dSINonFatalException) {
            this.transCtrl.logger.dsi.log(10000, 131974, (Throwable)dSINonFatalException);
        }
        catch (DSIFatalException dSIFatalException) {
            this.transCtrl.logger.dsi.log(10000, 131975, (Throwable)dSIFatalException);
        }
    }

    public boolean startTransfer() {
        int n = this.transCtrl.getTransferMode();
        switch (n) {
            case 1: {
                try {
                    this.transCtrl.logger.dsi.log(10000000, 131976);
                    this.dsi.startImport();
                    this.transCtrl.setImportStatus(1, "", "", -1);
                    break;
                }
                catch (DSINonFatalException dSINonFatalException) {
                    this.transCtrl.logger.dsi.log(10000, 131977, (Throwable)dSINonFatalException);
                    return false;
                }
                catch (DSIFatalException dSIFatalException) {
                    this.transCtrl.logger.dsi.log(10000, 131978, (Throwable)dSIFatalException);
                    return false;
                }
            }
            case 2: {
                HDDSource hDDSource = (HDDSource)this.transCtrl.mediaPlayer.sourceCtrl.getSource(6);
                if (VMOptions.isDeletionDisclaimerEnabled()) {
                    hDDSource.deletionStarted();
                }
                try {
                    this.transCtrl.logger.dsi.log(10000000, 131979);
                    this.dsi.startDelete();
                    this.transCtrl.setDeletionStatus(1, "", "", -1);
                    break;
                }
                catch (DSINonFatalException dSINonFatalException) {
                    this.transCtrl.logger.dsi.log(10000, 131980, (Throwable)dSINonFatalException);
                    hDDSource.deletionFinished();
                    return false;
                }
                catch (DSIFatalException dSIFatalException) {
                    this.transCtrl.logger.dsi.log(10000, 131981, (Throwable)dSIFatalException);
                    hDDSource.deletionFinished();
                    return false;
                }
            }
            default: {
                this.transCtrl.logger.main.log(1000, "[TransCtrl] unexpected transfer mode m%1", (long)n);
                return false;
            }
        }
        return true;
    }

    public boolean abortImport() {
        try {
            this.transCtrl.logger.dsi.log(10000000, 131982);
            this.dsi.abortImport();
            this.importAborted = true;
            return true;
        }
        catch (DSINonFatalException dSINonFatalException) {
            this.transCtrl.logger.dsi.log(10000, 131983, (Throwable)dSINonFatalException);
        }
        catch (DSIFatalException dSIFatalException) {
            this.transCtrl.logger.dsi.log(10000, 131984, (Throwable)dSIFatalException);
        }
        return false;
    }

    public boolean abortDeletion() {
        try {
            this.transCtrl.logger.dsi.log(10000000, 131985);
            this.dsi.abortDelete();
            this.deletionAborted = true;
            return true;
        }
        catch (DSINonFatalException dSINonFatalException) {
            this.transCtrl.logger.dsi.log(10000, 131986, (Throwable)dSINonFatalException);
        }
        catch (DSIFatalException dSIFatalException) {
            this.transCtrl.logger.dsi.log(10000, 131987, (Throwable)dSIFatalException);
        }
        return false;
    }

    static int getDSEntryType(int n) {
        switch (n) {
            case 0: {
                return 6;
            }
            case 17: {
                return 11;
            }
            case 1: 
            case 2: 
            case 3: 
            case 4: 
            case 5: 
            case 6: 
            case 7: 
            case 8: 
            case 9: 
            case 10: 
            case 11: 
            case 12: 
            case 13: 
            case 18: 
            case 19: 
            case 20: {
                return 4;
            }
            case 21: {
                return 5;
            }
            case 22: {
                return 4;
            }
            case 14: {
                return 7;
            }
            case 15: {
                return 8;
            }
            case 16: {
                return 9;
            }
            case 24: {
                return 1;
            }
            case 25: {
                return 2;
            }
            case 26: {
                return 3;
            }
            case 27: {
                return 10;
            }
        }
        return 0;
    }

    static int getAppEntryType(int n) {
        switch (n) {
            case 6: {
                return 0;
            }
            case 5: {
                return 21;
            }
            case 4: {
                return 22;
            }
            case 7: {
                return 14;
            }
            case 8: {
                return 15;
            }
            case 9: {
                return 16;
            }
            case 1: {
                return 24;
            }
            case 2: {
                return 25;
            }
            case 3: {
                return 26;
            }
        }
        return -1;
    }

    private void logDSIEvent(String string) {
        this.transCtrl.logger.dsi.log(10000000, 131988, (Object)string);
    }

    protected boolean isUpdateValid(int n, int n2) {
        switch (n2) {
            case 1: {
                return true;
            }
            case 2: {
                this.transCtrl.logger.dsi.log(10000000, 131989, (long)n);
                return false;
            }
        }
        this.transCtrl.logger.dsi.log(10000, 131990, (long)n, (long)n2);
        this.transCtrl.logger.dsi.log(10000000, 131989, (long)n);
        return false;
    }


    protected class MediaRecorderDSIListener
    implements DSIMediaRecorderListener {
        protected MediaRecorderDSIListener() {
        }

        /*
         * WARNING - Removed try catching itself - possible behaviour change.
         */
        public void updateDeviceList(DeviceInfo[] deviceInfoArray, int n) {
            DSIHandler.this.logDSIEvent("device list update");
            if (DSIHandler.this.isUpdateValid(3, n)) {
                ((DSIHandler)DSIHandler.this).transCtrl.logger.dsi.log(100000000, 131991, (long)deviceInfoArray.length);
                if (VMOptions.isTransferDebugOutputEnabled()) {
                    synchronized (System.err) {
                        System.err.println();
                        System.err.println("transfer device list (l" + deviceInfoArray.length + "):");
                        for (int i = 0; i < deviceInfoArray.length; ++i) {
                            System.err.println("d" + deviceInfoArray[i].getDeviceID() + " t" + deviceInfoArray[i].getDeviceType() + " s" + deviceInfoArray[i].getNumSlots() + " f" + deviceInfoArray[i].getFlags());
                        }
                        System.err.println();
                    }
                }
                ((DSIHandler)DSIHandler.this).transCtrl.srcList.updateDevices(deviceInfoArray);
            }
        }

        /*
         * WARNING - Removed try catching itself - possible behaviour change.
         */
        public void updateMediaList(MediaInfo[] mediaInfoArray, int n) {
            DSIHandler.this.logDSIEvent("media list update");
            if (DSIHandler.this.isUpdateValid(4, n)) {
                ((DSIHandler)DSIHandler.this).transCtrl.logger.dsi.log(100000000, 131992, (long)mediaInfoArray.length);
                if (VMOptions.isTransferDebugOutputEnabled()) {
                    synchronized (System.err) {
                        System.err.println();
                        System.err.println("transfer media list (l" + mediaInfoArray.length + "):");
                        for (int i = 0; i < mediaInfoArray.length; ++i) {
                            System.err.println("d" + mediaInfoArray[i].getDeviceID() + " m" + mediaInfoArray[i].getMediaID() + " t" + mediaInfoArray[i].getMediaType() + " f" + mediaInfoArray[i].getFlags());
                        }
                        System.err.println();
                    }
                }
                ((DSIHandler)DSIHandler.this).transCtrl.srcList.updateMedias(mediaInfoArray);
            }
        }

        public void updateActiveMedia(long l, long l2, int n) {
            DSIHandler.this.logDSIEvent("active media update");
            if (DSIHandler.this.isUpdateValid(6, n)) {
                ((DSIHandler)DSIHandler.this).transCtrl.logger.dsi.log(100000000, 131993, l, l2);
                DSIHandler.this.activeDeviceID = l;
                DSIHandler.this.activeMediaID = l2;
                ((DSIHandler)DSIHandler.this).transCtrl.srcList.setActiveSource(DSIHandler.this.activeDeviceID, DSIHandler.this.activeMediaID);
                ((DSIHandler)DSIHandler.this).transCtrl.transList.reset();
                DSIHandler.this.mediaChanging = false;
            }
        }

        public void updateBrowseFolder(ListEntry[] listEntryArray, int n) {
            DSIHandler.this.logDSIEvent("active folder update");
            if (DSIHandler.this.isUpdateValid(7, n)) {
                int n2;
                if (listEntryArray == null || listEntryArray.length < 1) {
                    ((DSIHandler)DSIHandler.this).transCtrl.logger.dsi.log(10000, 131994);
                    return;
                }
                if (VMOptions.isTransferDebugOutputEnabled()) {
                    System.out.println("received folder stack d" + listEntryArray.length + ":");
                    for (n2 = 0; n2 < listEntryArray.length; ++n2) {
                        System.out.println("e" + listEntryArray[n2].getEntryID() + " '" + listEntryArray[n2].getFilename() + "'");
                    }
                }
                DSIHandler.this.activeFolderStack = listEntryArray;
                n2 = listEntryArray.length - 1;
                long l = listEntryArray[n2].getEntryID();
                int n3 = DSIHandler.getAppEntryType(listEntryArray[n2].getContentType());
                String string;
                int n4 = 0;
                if (DSIHandler.this.isRootFolderActive()) {
                    string = ((DSIHandler)DSIHandler.this).transCtrl.modelBank.transferMediaTitleLabel.getText();
                } else {
                    string = listEntryArray[listEntryArray.length - 1].getFilename();
                    boolean bl = (listEntryArray[listEntryArray.length - 1].getFlags() & 0x10) == 16;
                    n3 = DSIHandler.getAppEntryType(listEntryArray[listEntryArray.length - 1].getContentType());
                    n4 = n3 + 1;
                    if (bl) {
                        int n5 = I18NEntryTypeMap.getEntryType(string);
                        if (n5 != -1) {
                            n3 = n5;
                            n4 = n5 + 1;
                            string = I18NEntryTypeMap.getEntryString(n5);
                        }
                    } else if (n3 == 0) {
                        string = I18NEntryTypeMap.getEntryString(n3);
                    } else if (TransferList.isSpecialFolder(n3) && (string == null || string.length() == 0)) {
                        string = I18NEntryTypeMap.getEntryString(n3);
                    }
                }
                ((DSIHandler)DSIHandler.this).transCtrl.transList.setActiveFolder(l, n3, string, n2);
                ((DSIHandler)DSIHandler.this).transCtrl.logger.dsi.log(100000000, 131995, (Object)string, l, (long)(listEntryArray.length - 1));
                DSIHandler.this.folderChanged = true;
                DSIHandler.this.folderChanging = false;
            }
        }

        public void updateListSize(long l, int n) {
            long l2 = l & 0xFFFFFFFL;
            long l3 = l & 0xFFFFFFFFF0000000L;
            this.updateListSize(l2, (int)l3, n);
        }

        public void updateListSize(long l, int n, int n2) {
            long l2 = l;
            ((DSIHandler)DSIHandler.this).transCtrl.logger.dsi.log(10000000, 131999, l2);
            if (DSIHandler.this.isUpdateValid(8, n2)) {
                DSIHandler.this.listEntryIDAnchorsSupported = ((long)n & 0x20000000L) == 0L;
                if (DSIHandler.this.mediaChanging) {
                    ((DSIHandler)DSIHandler.this).transCtrl.logger.dsi.log(10000000, 131996, l2);
                } else if (DSIHandler.this.folderChanging) {
                    ((DSIHandler)DSIHandler.this).transCtrl.logger.dsi.log(10000000, 131997, l2);
                } else if (DSIHandler.this.transCtrl.isTransferRunning()) {
                    ((DSIHandler)DSIHandler.this).transCtrl.logger.dsi.log(10000000, 131998, l2);
                    ((DSIHandler)DSIHandler.this).transCtrl.transList.setListLength(l2);
                } else {
                    ((DSIHandler)DSIHandler.this).transCtrl.transList.setListLength(l2);
                    if (!((DSIHandler)DSIHandler.this).transCtrl.srcList.isActiveSrcScanCompleted() || !((DSIHandler)DSIHandler.this).transCtrl.dsiHandler.isHDDScanPassAllCompleted() || DSIHandler.this.transCtrl.getTransferMode() == 2 && !((DSIHandler)DSIHandler.this).transCtrl.srcList.isActiveSrcScanAllCompleted()) {
                        return;
                    }
                    if (l2 > 0L) {
                        if (l2 > 100L) {
                            if (((DSIHandler)DSIHandler.this).transCtrl.transList.getPreviousSubfolderID() != 0L) {
                                DSIHandler.this.requestTransferList(((DSIHandler)DSIHandler.this).transCtrl.transList.getPreviousSubfolderID(), ((DSIHandler)DSIHandler.this).transCtrl.transList.getPreviousSubfolderType(), 0, 50L);
                            } else {
                                DSIHandler.this.requestTransferList(0L, -1, 0, 50L);
                            }
                        } else {
                            DSIHandler.this.requestTransferList(0L, -1, 0, l2);
                        }
                    } else {
                        ((DSIHandler)DSIHandler.this).transCtrl.transList.clear();
                        DSIHandler.this.folderChanged = false;
                    }
                }
            }
        }

        /*
         * WARNING - Removed try catching itself - possible behaviour change.
         */
        public void responseList(final ListEntry[] array, int n) {
            DSIHandler.this.logDSIEvent("list update");
            if (DSIHandler.this.mediaChanging) {
                DSIHandler.this.transCtrl.logger.dsi.log(10000000, 131996);
            }
            else if (DSIHandler.this.folderChanging) {
                DSIHandler.this.transCtrl.logger.dsi.log(10000000, 131997);
            }
            else {
                if (VMOptions.isTransferDebugOutputEnabled()) {
                    synchronized (System.err) {
                        System.err.println();
                        System.err.println("track list (l" + array.length + "):");
                        for (int i = 0; i < array.length; ++i) {
                            System.err.println("e" + array[i].getEntryID() + " t" + array[i].getContentType() + " f" + array[i].getFlags() + " '" + array[i].getFilename() + "' '" + array[i].getTitle() + "'");
                        }
                        System.err.println();
                    }
                }
                final long listLength = DSIHandler.this.transCtrl.transList.getListLength();
                if (n + array.length > listLength) {
                    int n2 = (int)listLength - array.length;
                    if (n2 < 0) {
                        n2 = 0;
                    }
                    DSIHandler.this.transCtrl.logger.dsi.log(10000, "[TransCtrl] received corrupt list index i%1, index corrected to %2", n, n2);
                    n = n2;
                }
                DSIHandler.this.transCtrl.transList.updateTransferList(array, n);
                DSIHandler.this.folderChanged = false;
            }
        }

        public void updateImportStatus(ImportStatus importStatus, int n) {
            DSIHandler.this.logDSIEvent("import status update");
            if (DSIHandler.this.isUpdateValid(16, n)) {
                if (((DSIHandler)DSIHandler.this).transCtrl.logger.dsi.getCurrentLogThreshold() == 100000000) {
                    ((DSIHandler)DSIHandler.this).transCtrl.logger.dsi.log(100000000, 132000, (Object)importStatus);
                }
                if (importStatus != null) {
                    int n2;
                    ((DSIHandler)DSIHandler.this).transCtrl.logger.dsi.log(100000000, 132001, (long)importStatus.getStatus());
                    int n3 = -1;
                    switch (importStatus.getStatus()) {
                        case 0: {
                            n2 = 0;
                            break;
                        }
                        case 1: {
                            n2 = 1;
                            break;
                        }
                        case 2: {
                            n2 = 2;
                            break;
                        }
                        case 6: {
                            if (DSIHandler.this.importAborted) {
                                n2 = 3;
                                DSIHandler.this.importAborted = false;
                                break;
                            }
                            n2 = 4;
                            break;
                        }
                        case 7: {
                            n3 = 1;
                            n2 = 5;
                            break;
                        }
                        case 5: {
                            n3 = 2;
                            n2 = 5;
                            break;
                        }
                        case 4: {
                            n3 = 3;
                            n2 = 5;
                            break;
                        }
                        default: {
                            n3 = 0;
                            n2 = 5;
                        }
                    }
                    String string = null;
                    String string2 = null;
                    if (n2 == 0) {
                        string = "---";
                        string2 = "---";
                    } else {
                        ListEntry listEntry = importStatus.getEntry();
                        if (listEntry != null) {
                            string = listEntry.getFilename();
                            if (string != null && string.length() == 0) {
                                string = null;
                            }
                            if ((string2 = listEntry.getTitle()) != null && string2.length() == 0) {
                                string2 = string;
                            }
                        }
                    }
                    DSIHandler.this.transCtrl.setImportStatus(n2, string, string2, n3);
                }
            }
        }

        public void updateImportProgress(long l, int n) {
            DSIHandler.this.logDSIEvent("import progress update");
            if (DSIHandler.this.isUpdateValid(9, n)) {
                ((DSIHandler)DSIHandler.this).transCtrl.logger.dsi.log(100000000, 132002, l);
                DSIHandler.this.transCtrl.setImportProgress((int)l);
            }
        }

        public void updateDeletionStatus(DeletionStatus deletionStatus, int n) {
            DSIHandler.this.logDSIEvent("deletion status update");
            if (DSIHandler.this.isUpdateValid(17, n)) {
                if (((DSIHandler)DSIHandler.this).transCtrl.logger.dsi.getCurrentLogThreshold() == 100000000) {
                    ((DSIHandler)DSIHandler.this).transCtrl.logger.dsi.log(100000000, 132003, (Object)deletionStatus);
                }
                if (deletionStatus != null) {
                    int n2;
                    ((DSIHandler)DSIHandler.this).transCtrl.logger.dsi.log(100000000, 132004, (long)deletionStatus.getStatus());
                    int n3 = -1;
                    switch (deletionStatus.getStatus()) {
                        case 0: {
                            n2 = 0;
                            break;
                        }
                        case 1: {
                            n2 = 1;
                            break;
                        }
                        case 2: {
                            n2 = 2;
                            break;
                        }
                        case 6: {
                            if (DSIHandler.this.deletionAborted) {
                                n2 = 3;
                                DSIHandler.this.deletionAborted = false;
                                break;
                            }
                            n2 = 4;
                            break;
                        }
                        case 7: {
                            n3 = 1;
                            n2 = 5;
                            break;
                        }
                        case 3: {
                            n3 = 5;
                            n2 = 5;
                            break;
                        }
                        case 5: {
                            n3 = 2;
                            n2 = 5;
                            break;
                        }
                        default: {
                            n2 = 5;
                        }
                    }
                    String string = null;
                    String string2 = null;
                    if (n2 == 0) {
                        string = "---";
                        string2 = "---";
                    } else {
                        string = null;
                        string2 = null;
                        ListEntry listEntry = deletionStatus.getEntry();
                        if (listEntry != null) {
                            string = listEntry.getFilename();
                            if (string != null && string.length() == 0) {
                                string = null;
                            }
                            if ((string2 = listEntry.getTitle()) != null && string2.length() == 0) {
                                string2 = string;
                            }
                        }
                    }
                    DSIHandler.this.transCtrl.setDeletionStatus(n2, string, string2, n3);
                }
            }
        }

        public void updateDeletionProgress(long l, int n) {
            DSIHandler.this.logDSIEvent("deletion progress update");
            if (DSIHandler.this.isUpdateValid(10, n)) {
                ((DSIHandler)DSIHandler.this).transCtrl.logger.dsi.log(100000000, 132005, l);
                DSIHandler.this.transCtrl.setDeletionProgress((int)l);
            }
        }

        public void updateContentFilter(boolean bl, int n) {
            DSIHandler.this.logDSIEvent("content filter update");
        }

        public void updateBrowseMode(int n, int n2) {
            DSIHandler.this.logDSIEvent("browse mode update");
        }

        public void updateFormatProgress(long l, int n) {
            DSIHandler.this.logDSIEvent("format progress update");
        }

        public void updateDatabaseSpace(DatabaseSpace databaseSpace, int n) {
            DSIHandler.this.logDSIEvent("database space update");
        }

        public void updateImplicitCallName(String string, int n) {
            DSIHandler.this.logDSIEvent("ImplicitCallName update");
        }

        public void updateImplicitVMName(String string, int n) {
            DSIHandler.this.logDSIEvent("ImplicitVMName update");
        }

        public void updateRecordingLength(RecordingLength recordingLength, int n) {
            DSIHandler.this.logDSIEvent("recording length update");
        }

        public void updateFormatStatus(FormatStatus formatStatus, int n) {
            DSIHandler.this.logDSIEvent("format status update");
        }

        public void selectionResult(int n, long l, boolean bl) {
            ((DSIHandler)DSIHandler.this).transCtrl.logger.dsi.log(10000000, 132006, (Object)(bl ? " all" : ""), (long)n, l);
            int n2 = -1;
            switch (n) {
                case 0: {
                    n2 = -1;
                    break;
                }
                case 1: {
                    n2 = 1;
                    break;
                }
                case 2: {
                    n2 = 2;
                    break;
                }
                default: {
                    n2 = 0;
                }
            }
            if (n != 0) {
                try {
                    ((DSIHandler)DSIHandler.this).transCtrl.logger.dsi.log(10000000, 132007);
                    DSIHandler.this.dsi.undoLastSelection();
                }
                catch (DSINonFatalException dSINonFatalException) {
                    ((DSIHandler)DSIHandler.this).transCtrl.logger.dsi.log(10000, 132008, (Throwable)dSINonFatalException);
                }
                catch (DSIFatalException dSIFatalException) {
                    ((DSIHandler)DSIHandler.this).transCtrl.logger.dsi.log(10000, 132009, (Throwable)dSIFatalException);
                }
            }
            DSIHandler.this.transCtrl.updateFreeMemory(l);
            ((DSIHandler)DSIHandler.this).transCtrl.transList.selectionSuccessful(n == 0, bl, n2);
        }

        public void updateSyncedFilesSinceActivation(long l, int n) {
            DSIHandler.this.logDSIEvent("synced-files-since-activation update");
        }

        public void asyncException(int n, String string, int n2) {
            ((DSIHandler)DSIHandler.this).transCtrl.logger.dsi.log(10000, 132010, (Object)string, (long)n, (long)n2);
            if (n2 == 1006 || n2 == 2001) {
                ((DSIHandler)DSIHandler.this).transCtrl.transList.selectionSuccessful(false, false, 3);
            }
            if (n2 == 1004) {
                DSIHandler.this.folderChanging = false;
            }
        }

        public void updateImportSummary(long l, long l2, long l3, long l4, int n) {
        }
    }
}

