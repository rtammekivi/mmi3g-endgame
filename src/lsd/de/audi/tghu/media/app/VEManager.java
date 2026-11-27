// 
// Decompiled by Procyon v0.6.0
// 

package de.audi.tghu.media.app;

import java.io.Serializable;
import de.audi.atip.hmi.model.IntegerListCell;
import de.audi.atip.hmi.model.TextListCell;
import de.audi.atip.hmi.model.ListCell;
import de.audi.atip.hmi.model.ButtonListener;
import de.audi.atip.hmi.model.ListListener;
import java.util.ArrayList;
import de.audi.tghu.media.app.Logger;
import de.audi.tghu.media.app.MediaPlayer;
import de.audi.tghu.media.app.MediaType;

public class VEManager
{
    public static final int MAX_VES = 30;
    public static final int VE_ID_UNDEFINED = -2;
    public static final int VE_ID_ALL = -1;
    private static final int NT_LIST_COLUMNS = 4;
    private static final int NT_LIST_COL_REC_SET = 2;
    private static final int NT_LIST_COL_NAME = 0;
    private static final int NT_LIST_COL_TYPE = 1;
    private static final int NT_LIST_COL_VE_ID = 3;
    private static final int NT_LIST_REC_SET_NAME = 0;
    private static final int NT_LIST_REC_SET_TYPE = 1;
    private MediaPlayer media;
    private Logger logger;
    private ModelListener modelListener;
    private VELoader veLoader;
    private VESaver veSaver;
    private ArrayList veList;
    private int mediaType;
    private String mediaID;
    private String mediaName;
    private boolean ntDeleteEnabled;
    
    public VEManager(final MediaPlayer media) {
        this.modelListener = new ModelListener();
        this.veLoader = new VELoader();
        this.veSaver = new VESaver();
        this.veList = new ArrayList(30);
        this.mediaType = 0;
        this.mediaID = null;
        this.mediaName = null;
        this.ntDeleteEnabled = false;
        this.media = media;
        this.logger = media.logger;
        this.initModels();
    }
    
    private void initModels() {
        this.media.modelBank.sdsNameTagList.setMaxRows(30);
        this.media.modelBank.sdsNameTagList.setMaxColumns(4);
        this.media.modelBank.sdsNameTagList.setListListener(this.modelListener);
        this.media.modelBank.sdsNameTagPlayButton.setButtonListener(this.modelListener);
        this.media.modelBank.sdsNameTagDeleteButton.setButtonListener(this.modelListener);
        this.media.modelBank.sdsNameTagDeleteAllButton.setButtonListener(this.modelListener);
    }
    
    public boolean hasMemory() {
        return this.veList.size() < 30;
    }
    
    public void prepareVE() {
        this.mediaType = this.media.sourceCtrl.mediaCtrl.getMediaType();
        if (this.mediaType != 0) {
            this.mediaID = this.media.sourceCtrl.mediaCtrl.getMediaID();
            this.mediaName = this.media.sourceCtrl.mediaCtrl.getMediaName();
        }
    }
    
    public boolean isMediumIDAvailable() {
        return this.mediaID != null && this.mediaID.length() > 0;
    }
    
    public int getVEID() {
        if (this.mediaType == 0) {
            return -1;
        }
        for (int size = this.veList.size(), i = 0; i < size; ++i) {
            final VoiceEnrolement voiceEnrolement = (VoiceEnrolement)this.veList.get(i);
            if (voiceEnrolement.mediumType == this.mediaType && this.mediaID.equals(voiceEnrolement.mediumID)) {
                return voiceEnrolement.veID;
            }
        }
        return -2;
    }
    
    public void createVE(final int n) {
        this.logger.main.log(1000000, 131245, this.mediaName, this.mediaID, n);
        this.removeVE(n);
        final VoiceEnrolement voiceEnrolement = new VoiceEnrolement(n, this.mediaType, this.mediaID, this.mediaName);
        this.veList.add(voiceEnrolement);
        this.storeVEList();
        final ListCell[] row = new ListCell[4];
        row[2] = new IntegerListCell((this.mediaName.length() > 0) ? 0 : 1);
        row[1] = new IntegerListCell(this.mediaType);
        row[0] = new TextListCell(this.mediaName);
        row[3] = new IntegerListCell(n);
        this.media.modelBank.sdsNameTagList.addRow(row);
        this.mediaType = 0;
        this.mediaID = null;
        this.mediaName = null;
    }
    
    public boolean isMediumAvailable(final int n) {
        final VoiceEnrolement ve = this.getVE(n);
        if (ve == null) {
            this.logger.sds.log(10000, 131246, n);
            return false;
        }
        this.logger.sds.log(10000, 131247, MediaType.TEXT[ve.mediumType], ve.mediumID);
        switch (ve.mediumType) {
            case 1:
            case 2:
            case 3:
            case 4:
            case 5:
            case 6:
            case 7:
            case 9:
            case 10:
            case 12:
            case 13: {
                return this.media.sourceCtrl.mediaCtrl.isLoaded(ve.mediumID);
            }
            case 8: {
                return false;
            }
            default: {
                return false;
            }
        }
    }
    
    public boolean selectMedium(int n) {
        VoiceEnrolement voiceEnrolement = this.getVE(n);
        if (voiceEnrolement != null) {
            return this.media.sourceCtrl.mediaCtrl.setMediaByID(voiceEnrolement.mediumType, voiceEnrolement.mediumID);
        }
        return false;
    }
    
    public void deleteVE(int n) {
        if (n > -1) {
            this.logger.main.log(1000000, 131248, (long)n);
            this.removeVE(n);
        } else if (n == -1) {
            this.logger.main.log(1000000, 131249);
            this.veList.clear();
            this.media.modelBank.sdsNameTagList.clear();
        } else {
            this.logger.main.log(1000, 131250, (long)n);
            return;
        }
        this.storeVEList();
    }
    
    private void removeVE(int n) {
        if (n > -1) {
            int n3 = this.veList.size();
            int n2;
            for (n2 = 0; n2 < n3; ++n2) {
                VoiceEnrolement voiceEnrolement = (VoiceEnrolement)this.veList.get(n2);
                if (voiceEnrolement.veID == n) {
                    this.veList.remove(n2);
                    break;
                }
            }
            n2 = this.media.modelBank.sdsNameTagList.getLength();
            for (int i = 0; i < n2; ++i) {
                IntegerListCell integerListCell = (IntegerListCell)this.media.modelBank.sdsNameTagList.getCell(i, 3);
                if (integerListCell.getValue() == n) {
                    this.media.modelBank.sdsNameTagList.removeRow(i);
                    break;
                }
            }
        }
    }
    
    public int[] getVEIDList() {
        this.loadVEList();
        int[] nArray = new int[this.veList.size()];
        for (int i = 0; i < nArray.length; ++i) {
            VoiceEnrolement voiceEnrolement = (VoiceEnrolement)this.veList.get(i);
            nArray[i] = voiceEnrolement.veID;
        }
        return nArray;
    }
    
    private VoiceEnrolement getVE(final int n) {
        for (int size = this.veList.size(), i = 0; i < size; ++i) {
            final VoiceEnrolement voiceEnrolement = (VoiceEnrolement)this.veList.get(i);
            if (voiceEnrolement.veID == n) {
                return voiceEnrolement;
            }
        }
        return null;
    }
    
    private void storeVEList() {
    }
    
    public void loadVEList() {
    }
    
    private class ModelListener implements ListListener, ButtonListener
    {
        public void keyPressed(final int n) {
        }
        
        public void keyTyped(final int n) {
            VEManager.this.logger.hmi.log(10000000, 131251, n);
            switch (n) {
                case 20163: {
                    VEManager.this.ntDeleteEnabled = false;
                    VEManager.this.logger.sm.log(1000000, 131252);
                    VEManager.this.media.modelBank.sdsNameTagPlayButton.fireEvent(0);
                    break;
                }
                case 20161: {
                    VEManager.this.ntDeleteEnabled = true;
                    VEManager.this.logger.sm.log(1000000, 131253);
                    VEManager.this.media.modelBank.sdsNameTagDeleteButton.fireEvent(0);
                    break;
                }
                case 20162: {
                    VEManager.this.logger.sm.log(1000000, 131254);
                    VEManager.this.media.modelBank.sdsNameTagDeleteAllButton.fireEvent(0);
                    break;
                }
                default: {
                    VEManager.this.logger.hmi.log(100000, 131255, n);
                    break;
                }
            }
        }
        
        public void keyReleased(final int n) {
        }
        
        public void itemFocused(final int n, final int n2, final int n3) {
        }
        
        public void itemSelected(final int n, final int n2, final int n3) {
            VEManager.this.logger.hmi.log(10000000, 131256, n);
            switch (n) {
                case 20160: {
                    final int value = ((IntegerListCell)VEManager.this.media.modelBank.sdsNameTagList.getCell(n2, 3)).getValue();
                    if (VEManager.this.ntDeleteEnabled) {
                        VEManager.this.media.getSDSHandler().sendVEDeleteEvent(value);
                        break;
                    }
                    VEManager.this.media.getSDSHandler().sendVEPlayEvent(value);
                    break;
                }
                default: {
                    VEManager.this.logger.hmi.log(100000, 131255, n);
                    break;
                }
            }
        }
        
        public void itemReleased(final int n, final int n2, final int n3) {
        }
    }
    
    private static class VoiceEnrolement implements Serializable
    {
        static final long serialVersionUID = 1L;
        private final int veID;
        private final int mediumType;
        private final String mediumID;
        private final String mediumName;
        
        public VoiceEnrolement(final int veID, final int mediumType, final String mediumID, final String mediumName) {
            this.veID = veID;
            this.mediumType = mediumType;
            this.mediumID = mediumID;
            this.mediumName = mediumName;
        }
    }
    
    private class VELoader implements Runnable
    {
        private boolean loadingFinished;
        private boolean loading;
        
        private VELoader() {
            this.loadingFinished = false;
            this.loading = false;
        }
        
        public boolean isLoading() {
            return false;
        }
        
        public boolean isLoadingFinished() {
            return true;
        }
        
        public void startLoading() {
        }
        
        public void run() {
            VEManager.this.logger.main.log(1000000, 131257);
            final Object loadContainerSetting = VEManager.this.media.storage.loadContainerSetting(1);
            if (loadContainerSetting != null) {
                try {
                    VEManager.this.veList = (ArrayList)loadContainerSetting;
                }
                catch (final ClassCastException ex) {
                    VEManager.this.logger.main.log(10000, 131258, ex);
                    VEManager.this.veList.clear();
                }
            }
            else {
                VEManager.this.veList.clear();
                VEManager.this.storeVEList();
            }
            synchronized (this) {
                this.loadingFinished = true;
                this.loading = false;
                this.notifyAll();
            }
        }
    }
    
    private class VESaver implements Runnable
    {
        private boolean storing;
        private int pendingStoreRequests;
        
        private VESaver() {
            this.storing = false;
            this.pendingStoreRequests = 0;
        }
        
        public void startStoring() {
        }
        
        public void run() {
            do {
                VEManager.this.logger.main.log(1000000, 131259);
                final Object clone;
                synchronized (this) {
                    clone = VEManager.this.veList.clone();
                    this.pendingStoreRequests = 0;
                }
                VEManager.this.media.storage.storeContainerSetting(1, clone);
                synchronized (this) {
                    if (this.pendingStoreRequests == 0) {
                        this.storing = false;
                    }
                }
            } while (this.storing);
        }
    }
}
