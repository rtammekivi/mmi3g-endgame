/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.media.app;

import de.audi.atip.hmi.model.IntegerListCell;
import de.audi.atip.hmi.model.ListCell;
import de.audi.atip.hmi.model.ListListener;
import de.audi.atip.hmi.model.TextListCell;
import de.audi.atip.hmi.modelaccess.ListModelApp;
import de.audi.tghu.fwhmi.PhoneLink;
import de.audi.tghu.media.app.Logger;
import de.audi.tghu.media.app.MediaChanger;
import de.audi.tghu.media.app.MediaChangerListener;
import de.audi.tghu.media.app.MediaPlayer;
import de.audi.tghu.media.app.MediaSlot;
import de.audi.tghu.media.app.MediaSource;
import de.audi.tghu.media.app.SourceController;
import java.util.List;
import de.audi.atip.hmi.modelaccess.HMIModelApp;

class MediaController
implements MediaChangerListener {
    private static final int REC_SET_SLOT_STATUS = 0;
    private static final int REC_SET_MEDIA_TYPE = 1;
    private static final int REC_SET_MEDIA_NAME = 2;
    static final int MEDIA_LIST_COLUMNS = 8;
    static final int COL_MEDIA_TYPE = 0;
    static final int COL_MEDIA_NAME = 1;
    static final int COL_CONTENT_TYPE = 2;
    static final int COL_SLOT_STATE = 3;
    static final int COL_RECORD_SET = 4;
    static final int COL_ENABLED = 5;
    static final int COL_MEDIA_NO = 6;
    static final int COL_IMPORTABLE = 7;
    private MediaPlayer mediaPlayer;
    private Logger logger;
    private SourceController sourceCtrl;
    private MediaChanger[] changerList = new MediaChanger[10];
    private ListModelApp[] changerMediaList = new ListModelApp[10];
    private ModelListener modelListener = new ModelListener();

    public MediaController(MediaPlayer mediaPlayer, SourceController sourceController) {
        this.mediaPlayer = mediaPlayer;
        this.logger = mediaPlayer.logger;
        this.sourceCtrl = sourceController;
        this.initModels();
        this.changerMediaList[3] = this.mediaPlayer.modelBank.cdDriveDiscList;
        this.changerMediaList[1] = this.mediaPlayer.modelBank.cdChangerDiscList;
        this.changerMediaList[2] = this.mediaPlayer.modelBank.dvdDriveDiscList;
        this.changerMediaList[0] = this.mediaPlayer.modelBank.dvdChangerDiscList;
        this.changerMediaList[5] = this.mediaPlayer.modelBank.sdCardList;
        this.changerMediaList[6] = this.mediaPlayer.modelBank.usbDeviceList;
        this.changerMediaList[7] = this.mediaPlayer.modelBank.auxDevicesList;
        this.changerMediaList[8] = this.mediaPlayer.modelBank.btDevicesList;
        this.changerMediaList[9] = this.mediaPlayer.modelBank.aaDevicesList;
    }

    private void initModels() {
        this.mediaPlayer.modelBank.dvdChangerDiscList.setMaxColumns(8);
        this.mediaPlayer.modelBank.dvdChangerDiscList.setMaxRows(6);
        this.mediaPlayer.modelBank.dvdChangerDiscList.setListListener(this.modelListener);
        this.mediaPlayer.modelBank.cdChangerDiscList.setMaxColumns(8);
        this.mediaPlayer.modelBank.cdChangerDiscList.setMaxRows(6);
        this.mediaPlayer.modelBank.cdChangerDiscList.setListListener(this.modelListener);
        this.mediaPlayer.modelBank.dvdDriveDiscList.setMaxColumns(8);
        this.mediaPlayer.modelBank.dvdDriveDiscList.setMaxRows(1);
        this.mediaPlayer.modelBank.dvdDriveDiscList.setListListener(this.modelListener);
        this.mediaPlayer.modelBank.cdDriveDiscList.setMaxColumns(8);
        this.mediaPlayer.modelBank.cdDriveDiscList.setMaxRows(1);
        this.mediaPlayer.modelBank.cdDriveDiscList.setListListener(this.modelListener);
        this.mediaPlayer.modelBank.sdCardList.setMaxColumns(8);
        this.mediaPlayer.modelBank.sdCardList.setMaxRows(2);
        this.mediaPlayer.modelBank.sdCardList.setListListener(this.modelListener);
        this.mediaPlayer.modelBank.usbDeviceList.setMaxColumns(8);
        this.mediaPlayer.modelBank.usbDeviceList.setMaxRows(2);
        this.mediaPlayer.modelBank.usbDeviceList.setListListener(this.modelListener);
        this.mediaPlayer.modelBank.auxDevicesList.setMaxColumns(8);
        this.mediaPlayer.modelBank.auxDevicesList.setMaxRows(3);
        this.mediaPlayer.modelBank.auxDevicesList.setListListener(this.modelListener);
        this.mediaPlayer.modelBank.btDevicesList.setMaxColumns(8);
        this.mediaPlayer.modelBank.btDevicesList.setMaxRows(3);
        this.mediaPlayer.modelBank.btDevicesList.setListListener(this.modelListener);
        this.mediaPlayer.modelBank.aaDevicesList.setMaxColumns(8);
        this.mediaPlayer.modelBank.aaDevicesList.setMaxRows(1);
        this.mediaPlayer.modelBank.aaDevicesList.setListListener(this.modelListener);
        this.mediaPlayer.modelBank.discNameLabel.setText("");
        this.mediaPlayer.modelBank.mediaNameLabel.setText("");
    }

    public void addChanger(MediaChanger mediaChanger) {
        int n = mediaChanger.getChangerID();
        this.changerList[n] = mediaChanger;
        mediaChanger.addListener(this);
    }

    public void removeChanger(MediaChanger mediaChanger) {
        int n = mediaChanger.getChangerID();
        this.changerList[n] = null;
        ListModelApp listModelApp = this.changerMediaList[n];
        listModelApp.clear();
    }

    public void updateActiveSlot(int n, int n2) {
        MediaChanger mediaChanger = this.changerList[n];
        if (mediaChanger != null && this.isActiveSource(mediaChanger)) {
            this.markActiveMedia(n, n2);
            this.sourceCtrl.sourceListGroup.flush();
        }
    }

    public synchronized void updateSlotInfo(int n, List list) {
        MediaChanger mediaChanger = this.changerList[n];
        ListModelApp listModelApp = this.changerMediaList[n];
        if (listModelApp == null) {
            return;
        }
        try {
            listModelApp.beginTransaction();
            int n3 = list.size();
            if (n3 > listModelApp.getMaxRows()) {
                listModelApp.setMaxRows(n3);
            }
            int n4 = 0;
            int n5 = 0;
            int n6 = 0;
            int n7 = listModelApp.getLength();
            ListCell[] listCellArray = new ListCell[listModelApp.getMaxColumns()];
            int n8 = 0;
            int n9 = mediaChanger.getActiveMedia();
            int n10 = -1;
            block14: for (int n2 = 0; n2 < n3; ++n2) {
                MediaSlot mediaSlot = (MediaSlot)list.get(n2);
                int n12 = mediaSlot.getState();
                int n13 = mediaSlot.getMediaType();
                int n14 = mediaSlot.getContentType();
                boolean aa = n == 9 && n12 <= 2;
                String string = aa ? (n12 == 2 ? PhoneLink.phone() : PhoneLink.NAME) : mediaSlot.getMediaName();
                boolean bl = false;
                if (n12 == 0) continue;
                int n15;
                if (n12 != 2 && !aa) {
                    n15 = 0;
                } else if (string == null || string.length() == 0) {
                    n15 = 1;
                } else {
                    n15 = 2;
                }
                if (n12 == 2) {
                    block1 : switch (n) {
                        case 2: 
                        case 3: 
                        case 5: 
                        case 6: {
                            switch (n13) {
                                case 2: 
                                case 7: 
                                case 9: 
                                case 10: 
                                case 12: {
                                    bl = this.mediaPlayer.config.isFileImportEnabled();
                                    break block1;
                                }
                                case 1: {
                                    bl = this.mediaPlayer.config.isRippingEnabled();
                                    break block1;
                                }
                            }
                            bl = false;
                            break;
                        }
                        default: {
                            bl = false;
                        }
                    }
                }
                bl = false;
                int n16 = n12 == 2 && !mediaSlot.isUnreadable() && mediaSlot.hasData() ? 1 : 0;
                int n11;
                n11 = bl ? 1 : 0;
                if (n8 < n7) {
                    listModelApp.getRow(n8, listCellArray);
                    ((IntegerListCell)listCellArray[4]).setValue(n15);
                    ((IntegerListCell)listCellArray[6]).setValue(n2 + 1);
                    ((IntegerListCell)listCellArray[0]).setValue(n13);
                    ((TextListCell)listCellArray[1]).setText(string);
                    ((IntegerListCell)listCellArray[2]).setValue(n14);
                    ((IntegerListCell)listCellArray[3]).setValue(n12);
                    ((IntegerListCell)listCellArray[5]).setValue(n16);
                    ((IntegerListCell)listCellArray[7]).setValue(n11);
                } else {
                    listCellArray[4] = new IntegerListCell(n15);
                    listCellArray[6] = new IntegerListCell(n2 + 1);
                    listCellArray[0] = new IntegerListCell(n13);
                    listCellArray[1] = new TextListCell(string);
                    listCellArray[2] = new IntegerListCell(n14);
                    listCellArray[3] = new IntegerListCell(n12);
                    listCellArray[5] = new IntegerListCell(n16);
                    listCellArray[7] = new IntegerListCell(n11);
                    listModelApp.addRow(listCellArray);
                }
                if (n2 == n9) {
                    n10 = n8;
                }
                ++n8;
                switch (n12) {
                    case 2: {
                        ++n4;
                        continue block14;
                    }
                    case 1: {
                        ++n5;
                        continue block14;
                    }
                    case 3: 
                    case 4: {
                        ++n6;
                        continue block14;
                    }
                }
            }
            if (n8 == 0 && n3 > 0) {
                if (n8 < n7) {
                    listModelApp.getRow(n8, listCellArray);
                    ((IntegerListCell)listCellArray[4]).setValue(n == 9 ? 2 : 0);
                    ((IntegerListCell)listCellArray[6]).setValue(0);
                    ((IntegerListCell)listCellArray[0]).setValue(0);
                    ((TextListCell)listCellArray[1]).setText(n == 9 ? PhoneLink.NAME : "");
                    ((IntegerListCell)listCellArray[2]).setValue(-1);
                    ((IntegerListCell)listCellArray[3]).setValue(0);
                    ((IntegerListCell)listCellArray[5]).setValue(0);
                    ((IntegerListCell)listCellArray[7]).setValue(0);
                } else {
                    listCellArray[4] = new IntegerListCell(n == 9 ? 2 : 0);
                    listCellArray[6] = new IntegerListCell(0);
                    listCellArray[0] = new IntegerListCell(0);
                    listCellArray[1] = new TextListCell(n == 9 ? PhoneLink.NAME : "");
                    listCellArray[2] = new IntegerListCell(-1);
                    listCellArray[3] = new IntegerListCell(0);
                    listCellArray[5] = new IntegerListCell(0);
                    listCellArray[7] = new IntegerListCell(0);
                    listModelApp.addRow(listCellArray);
                }
                n10 = n8;
                ++n8;
            }
            for (int i = n7 - 1; i >= n8; --i) {
                listModelApp.getRow(i, listCellArray);
                listModelApp.removeRow(i);
            }
            if (this.isActiveSource(mediaChanger)) {
                listModelApp.setSelected(n10);
            }
            listModelApp.endTransaction();
            if ((n == 7 || n == 6) && (this.mediaPlayer.config.isSourceInstalled(9) || this.mediaPlayer.config.isSourceInstalled(10))) {
                if (this.changerMediaList[7].getLength() == 0 && this.changerMediaList[6].getLength() == 0) {
                    ListCell[] listCellArray2 = new ListCell[8];
                    listCellArray2[4] = new IntegerListCell(0);
                    listCellArray2[6] = new IntegerListCell(0);
                    listCellArray2[0] = new IntegerListCell(0);
                    listCellArray2[1] = new TextListCell("");
                    listCellArray2[2] = new IntegerListCell(-1);
                    listCellArray2[3] = new IntegerListCell(0);
                    listCellArray2[5] = new IntegerListCell(0);
                    listCellArray2[7] = new IntegerListCell(0);
                    this.changerMediaList[7].addRow(listCellArray2);
                } else if (this.changerMediaList[7].getLength() > 0 && this.changerMediaList[6].getLength() > 0 && ((IntegerListCell)this.changerMediaList[7].getCell(0, 3)).getValue() == 0) {
                    this.changerMediaList[7].removeRow(0);
                }
            }
            if (n == 6) {
                if (this.sourceCtrl.getActiveSourceType() == 10 && list.isEmpty()) {
                    this.mediaPlayer.contentMgr.setMixState(false);
                    this.markActiveMedia(7, this.changerList[7].isEmpty() ? -1 : 0);
                    this.sourceCtrl.activateSource(9);
                }
                if (this.sourceCtrl.getActiveSourceType() == 9 && this.changerMediaList[7].getLength() == 0 && !list.isEmpty()) {
                    this.markActiveMedia(6, 0);
                    if (this.sourceCtrl.activateSource(10)) {
                        this.mediaPlayer.audioMgr.demute();
                    }
                }
            }
            if (n == 9 && mediaChanger.isEmpty()) {
                if (this.sourceCtrl.getActiveSourceType() == 12) {
                    this.mediaPlayer.contentMgr.setMixState(false);
                }
                this.sourceCtrl.sourceEmptied(12);
            }
            if (n == 9 && !mediaChanger.isEmpty()) {
                this.sourceCtrl.sourceFilled(12);
            }
            if (this.isActiveSource(mediaChanger)) {
                this.markActiveMedia(n, mediaChanger.isEmpty() ? -1 : mediaChanger.getActiveMedia());
            }
            this.logger.main.log(1000000, 131224, (long)n5, (long)n4, (long)n6);
        }
        catch (IllegalStateException illegalStateException) {
            this.mediaPlayer.handleFailedTransaction(listModelApp, illegalStateException);
        }
    }

    public String getMediaID() {
        MediaChanger mediaChanger;
        switch (this.sourceCtrl.getActiveSource().getSource()) {
            case 3: {
                mediaChanger = this.changerList[0];
                break;
            }
            case 1: {
                mediaChanger = this.changerList[1];
                break;
            }
            case 2: {
                mediaChanger = this.changerList[2];
                break;
            }
            case 0: {
                mediaChanger = this.changerList[3];
                break;
            }
            case 4: {
                mediaChanger = this.changerList[4];
                break;
            }
            case 5: {
                mediaChanger = this.changerList[5];
                break;
            }
            case 10: {
                mediaChanger = this.changerList[6];
                break;
            }
            case 9: {
                mediaChanger = this.changerList[7];
                break;
            }
            case 11: {
                mediaChanger = this.changerList[8];
                break;
            }
            case 12: {
                mediaChanger = this.changerList[9];
                break;
            }
            default: {
                return null;
            }
        }
        return mediaChanger.getMediaID(mediaChanger.getActiveMedia());
    }

    public int getMediaType() {
        MediaChanger mediaChanger;
        switch (this.sourceCtrl.getActiveSource().getSource()) {
            case 3: {
                mediaChanger = this.changerList[0];
                break;
            }
            case 1: {
                mediaChanger = this.changerList[1];
                break;
            }
            case 2: {
                mediaChanger = this.changerList[2];
                break;
            }
            case 0: {
                mediaChanger = this.changerList[3];
                break;
            }
            case 4: {
                mediaChanger = this.changerList[4];
                break;
            }
            case 5: {
                mediaChanger = this.changerList[5];
                break;
            }
            case 10: {
                mediaChanger = this.changerList[6];
                break;
            }
            case 9: {
                mediaChanger = this.changerList[7];
                break;
            }
            case 11: {
                mediaChanger = this.changerList[8];
                break;
            }
            case 12: {
                mediaChanger = this.changerList[9];
                break;
            }
            default: {
                return 0;
            }
        }
        return mediaChanger.getMediaType(mediaChanger.getActiveMedia());
    }

    public String getMediaName() {
        MediaChanger mediaChanger;
        switch (this.sourceCtrl.getActiveSource().getSource()) {
            case 3: {
                mediaChanger = this.changerList[0];
                break;
            }
            case 1: {
                mediaChanger = this.changerList[1];
                break;
            }
            case 2: {
                mediaChanger = this.changerList[2];
                break;
            }
            case 0: {
                mediaChanger = this.changerList[3];
                break;
            }
            case 4: {
                mediaChanger = this.changerList[4];
                break;
            }
            case 5: {
                mediaChanger = this.changerList[5];
                break;
            }
            case 10: {
                mediaChanger = this.changerList[6];
                break;
            }
            case 9: {
                mediaChanger = this.changerList[7];
                break;
            }
            case 11: {
                mediaChanger = this.changerList[8];
                break;
            }
            case 12: {
                mediaChanger = this.changerList[9];
                break;
            }
            default: {
                return null;
            }
        }
        return mediaChanger.getMediaName(mediaChanger.getActiveMedia());
    }

    public boolean isLoaded(int n, int n2) {
        MediaChanger mediaChanger = this.changerList[n];
        if (mediaChanger == null) {
            return false;
        }
        return mediaChanger.isLoaded(n2);
    }

    public boolean isLoaded(int n) {
        MediaChanger mediaChanger = this.changerList[n];
        if (mediaChanger == null) {
            return false;
        }
        return mediaChanger.isLoaded();
    }

    public boolean isLoaded(final String s) {
        if (s == null || s.length() == 0) {
            return false;
        }
        for (int i = 0; i < 10; ++i) {
            final MediaChanger mediaChanger = this.changerList[i];
            if (mediaChanger != null && mediaChanger.isInitialised()) {
                for (int slots = mediaChanger.slots(), j = 0; j < slots; ++j) {
                    if (s.equals(mediaChanger.getMediaID(j))) {
                        return true;
                    }
                }
            }
        }
        return false;
    }

    public boolean isReadable(int n, int n2) {
        return this.getSlotStatus(n, n2) == 2;
    }

    public boolean setMedia(int n, int n2) {
        MediaChanger mediaChanger = this.changerList[n];
        if (mediaChanger != null) {
            return this.setMedia(mediaChanger, n2);
        }
        return false;
    }

    public boolean setMediaByID(final int n, final String s) {
        for (int i = 0; i < 10; ++i) {
            final MediaChanger mediaChanger = this.changerList[i];
            if (mediaChanger != null && mediaChanger.isInitialised()) {
                for (int slots = mediaChanger.slots(), j = 0; j < slots; ++j) {
                    if (n == mediaChanger.getMediaType(j) && s.equals(mediaChanger.getMediaID(j))) {
                        return this.setMedia(mediaChanger, j);
                    }
                }
            }
        }
        return false;
    }

    private boolean setMedia(MediaChanger mediaChanger, int n) {
        this.logger.main.log(1000000, 131225, (Object)mediaChanger.getSourceName(), (long)n);
        if (this.isActiveSource(mediaChanger) && mediaChanger.isLoaded(n) && mediaChanger.getActiveMedia() == n) {
            this.logger.main.log(1000000, 131226, (Object)mediaChanger.getSourceName(), (long)n);
            return true;
        }
        if (mediaChanger.setMedia(n)) {
            this.sourceCtrl.activateSource(mediaChanger.getSource());
            this.sourceCtrl.flushActiveMediaGroup();
            this.mediaPlayer.contentMgr.setMixState(false);
            this.markActiveMedia(mediaChanger.getChangerID(), n);
            this.sourceCtrl.sourceListGroup.flush();
            return true;
        }
        return false;
    }

    public boolean nextMedia() {
        MediaChanger mediaChanger2;
        this.logger.main.log(1000000, 131227);
        mediaChanger2 = this.getActiveChanger();
        if (mediaChanger2 == null) {
            this.logger.main.log(1000000, 131228);
            return false;
        }
        int n2 = mediaChanger2.getActiveMedia();
        this.logger.main.log(1000000, 131229, (Object)mediaChanger2.getSourceName(), (long)(n2 + 1));
        int n3 = 0;
        int n;
        MediaChanger mediaChanger;
        for (n = 0; n < this.changerList.length; ++n) {
            mediaChanger = this.changerList[n];
            if (mediaChanger != null) {
                n3 += mediaChanger.slots();
            }
        }
        n = 0;
        do {
            if (n >= n3) {
                this.logger.main.log(1000000, 131230);
                return false;
            }
            if (++n2 >= mediaChanger2.slots()) {
                mediaChanger = this.getNextChanger(mediaChanger2);
                if (mediaChanger != null) {
                    mediaChanger2 = mediaChanger;
                }
                n2 = 0;
            }
            ++n;
        } while (!mediaChanger2.isLoaded(n2));
        return this.setMedia(mediaChanger2, n2);
    }

    public boolean prevMedia() {
        MediaChanger mediaChanger2;
        this.logger.main.log(1000000, 131231);
        mediaChanger2 = this.getActiveChanger();
        if (mediaChanger2 == null) {
            this.logger.main.log(1000000, 131228);
            return false;
        }
        int n2 = mediaChanger2.getActiveMedia();
        this.logger.main.log(1000000, 131229, (Object)mediaChanger2.getSourceName(), (long)(n2 + 1));
        int n3 = 0;
        int n;
        MediaChanger mediaChanger;
        for (n = 0; n < this.changerList.length; ++n) {
            mediaChanger = this.changerList[n];
            if (mediaChanger != null) {
                n3 += mediaChanger.slots();
            }
        }
        n = 0;
        do {
            if (n >= n3) {
                this.logger.main.log(1000000, 131230);
                return false;
            }
            if (--n2 < 0) {
                mediaChanger = this.getPrevChanger(mediaChanger2);
                if (mediaChanger != null) {
                    mediaChanger2 = mediaChanger;
                }
                n2 = mediaChanger.slots() - 1;
            }
            ++n;
        } while (!mediaChanger2.isLoaded(n2));
        return this.setMedia(mediaChanger2, n2);
    }

    public boolean nextMedia(int n) {
        this.logger.main.log(1000000, 131232, (long)n);
        MediaChanger mediaChanger = this.changerList[n];
        if (mediaChanger == null || !mediaChanger.isInitialised()) {
            this.logger.main.log(1000000, 131233, (long)n);
        }
        int n2 = mediaChanger.getActiveMedia();
        this.logger.main.log(1000000, 131234, (Object)mediaChanger.getSourceName(), (long)(n2 + 1));
        int n3 = 0;
        do {
            if (n3 >= mediaChanger.slots()) {
                this.logger.main.log(1000000, 131235, (Object)mediaChanger.getSourceName());
                return false;
            }
            if (++n2 >= mediaChanger.slots()) {
                n2 = 0;
            }
            ++n3;
        } while (!mediaChanger.isLoaded(n2));
        return this.setMedia(mediaChanger, n2);
    }

    public boolean prevMedia(int n) {
        this.logger.main.log(1000000, 131236, (long)n);
        MediaChanger mediaChanger = this.changerList[n];
        if (mediaChanger == null || !mediaChanger.isInitialised()) {
            this.logger.main.log(1000000, 131233, (long)n);
        }
        int n2 = mediaChanger.getActiveMedia();
        this.logger.main.log(1000000, 131234, (Object)mediaChanger.getSourceName(), (long)(n2 + 1));
        int n3 = 0;
        do {
            if (n3 >= mediaChanger.slots()) {
                this.logger.main.log(1000000, 131235, (Object)mediaChanger.getSourceName());
                return false;
            }
            if (--n2 < 0) {
                n2 = mediaChanger.slots() - 1;
            }
            ++n3;
        } while (!mediaChanger.isLoaded(n2));
        return this.setMedia(mediaChanger, n2);
    }

    private MediaChanger getActiveChanger() {
        final int source = this.sourceCtrl.getActiveSource().getSource();
        MediaChanger mediaChanger = null;
        switch (source) {
            case 3: {
                mediaChanger = this.changerList[0];
                break;
            }
            case 1: {
                mediaChanger = this.changerList[1];
                break;
            }
            case 2: {
                mediaChanger = this.changerList[2];
                break;
            }
            case 0: {
                mediaChanger = this.changerList[3];
                break;
            }
            case 5: {
                mediaChanger = this.changerList[5];
                break;
            }
            case 10: {
                mediaChanger = this.changerList[6];
                break;
            }
            case 4: {
                mediaChanger = this.changerList[4];
                break;
            }
            case 9: {
                mediaChanger = this.changerList[7];
                break;
            }
            case 11: {
                mediaChanger = this.changerList[8];
                break;
            }
            case 12: {
                mediaChanger = this.changerList[9];
                break;
            }
            default: {
                for (int i = 0; i < this.changerList.length; ++i) {
                    mediaChanger = this.changerList[i];
                    if (mediaChanger != null && mediaChanger.isInitialised()) {
                        break;
                    }
                    mediaChanger = null;
                }
                break;
            }
        }
        return mediaChanger;
    }

    private MediaChanger getNextChanger(MediaChanger mediaChanger) {
        int n = mediaChanger.getChangerID();
        MediaChanger mediaChanger2 = null;
        for (int i = 0; i < 10 && mediaChanger2 == null; ++i) {
            switch (n) {
                case 5: {
                    n = 2;
                    break;
                }
                case 2: {
                    n = 3;
                    break;
                }
                case 3: {
                    n = 0;
                    break;
                }
                case 0: {
                    n = 1;
                    break;
                }
                case 1: {
                    n = 4;
                    break;
                }
                case 4: {
                    n = 6;
                    break;
                }
                case 6: {
                    n = 7;
                    break;
                }
                case 7: {
                    n = 8;
                    break;
                }
                case 8: {
                    n = 9;
                    break;
                }
                case 9: {
                    n = 5;
                    break;
                }
                default: {
                    this.logger.main.log(1000, 131237);
                    return null;
                }
            }
            mediaChanger2 = this.changerList[n];
            if (!(mediaChanger2 == null || mediaChanger2.isInitialised())) {
                mediaChanger2 = null;
            }
        }
        return mediaChanger2;
    }

    private MediaChanger getPrevChanger(MediaChanger mediaChanger) {
        int n = mediaChanger.getChangerID();
        MediaChanger mediaChanger2 = null;
        for (int i = 0; i < 10 && mediaChanger2 == null; ++i) {
            switch (n) {
                case 7: {
                    n = 8;
                    break;
                }
                case 8: {
                    n = 6;
                    break;
                }
                case 6: {
                    n = 4;
                    break;
                }
                case 4: {
                    n = 1;
                    break;
                }
                case 1: {
                    n = 0;
                    break;
                }
                case 0: {
                    n = 3;
                    break;
                }
                case 3: {
                    n = 2;
                    break;
                }
                case 2: {
                    n = 5;
                    break;
                }
                case 5: {
                    n = 9;
                    break;
                }
                case 9: {
                    n = 7;
                    break;
                }
                default: {
                    this.logger.main.log(1000, 131238);
                    return null;
                }
            }
            mediaChanger2 = this.changerList[n];
            if (!(mediaChanger2 == null || mediaChanger2.isInitialised())) {
                mediaChanger2 = null;
            }
        }
        return mediaChanger2;
    }

    private void markActiveMedia(int n, int n2) {
        this.sourceCtrl.unmarkActiveSource();
        String string = null;
        boolean bl = true;
        int n3 = 0;
        ListModelApp listModelApp = this.changerMediaList[n];
        if (listModelApp != null) {
            int n4 = listModelApp.getLength();
            for (int i = 0; i < n4; ++i) {
                if (!(((IntegerListCell)listModelApp.getCell(i, 6)).getValue() - 1 != n2)) {
                    listModelApp.setSelected(i);
                    string = ((TextListCell)listModelApp.getCell(i, 1)).getText();
                    n3 = ((IntegerListCell)listModelApp.getCell(i, 0)).getValue();
                }
            }
        }
        if (string == null || string.length() == 0) {
            bl = false;
            string = MediaSlot.getMediaTypeName(n3);
        }
        this.mediaPlayer.modelBank.discNameLabel.setText(string);
        this.mediaPlayer.modelBank.mediaNameLabel.setText(string);
        this.mediaPlayer.modelBank.mediaNameAvailableChoice.setValue(bl ? 1 : 0);
    }

    public void updateActiveMediaInfo() {
        MediaSource mediaSource = this.sourceCtrl.getActiveSource();
        if (mediaSource instanceof MediaChanger) {
            MediaChanger mediaChanger = (MediaChanger)((Object)mediaSource);
            int n = mediaChanger.getChangerID();
            int n2 = mediaChanger.getActiveMedia();
            String string = null;
            boolean bl = true;
            int n3 = 0;
            ListModelApp listModelApp = this.changerMediaList[n];
            if (this.isLoaded(n, n2) && listModelApp != null) {
                int n4 = listModelApp.getLength();
                for (int i = 0; i < n4; ++i) {
                    if (!(((IntegerListCell)listModelApp.getCell(i, 6)).getValue() - 1 != n2)) {
                        string = ((TextListCell)listModelApp.getCell(i, 1)).getText();
                        n3 = ((IntegerListCell)listModelApp.getCell(i, 0)).getValue();
                    }
                }
            }
            if (string == null || string.length() == 0) {
                bl = false;
                string = MediaSlot.getMediaTypeName(n3);
            }
            this.mediaPlayer.modelBank.discNameLabel.setText(string);
            this.mediaPlayer.modelBank.mediaNameLabel.setText(string);
            this.mediaPlayer.modelBank.mediaNameAvailableChoice.setValue(bl ? 1 : 0);
        }
    }

    private int getSlotStatus(int n, int n2) {
        ListModelApp listModelApp = this.changerMediaList[n];
        int n3 = 0;
        int n4 = listModelApp.getLength();
        for (int i = 0; i < n4; ++i) {
            if (!(((IntegerListCell)listModelApp.getCell(i, 6)).getValue() - 1 != n2)) {
                n3 = ((IntegerListCell)listModelApp.getCell(i, 3)).getValue();
            }
        }
        return n3;
    }

    private boolean isActiveSource(MediaChanger mediaChanger) {
        MediaSource mediaSource = this.sourceCtrl.getActiveSource();
        return mediaSource != null && mediaSource.getSource() == mediaChanger.getSource();
    }

    private class ModelListener
    implements ListListener {
        private ModelListener() {
        }

        public void itemFocused(int n, int n2, int n3) {
        }

        /*
         * Enabled aggressive block sorting
         */
        public void itemSelected(int n, int n2, int n3) {
            MediaChanger mediaChanger;
            ((MediaController)MediaController.this).logger.hmi.log(10000000, 131239, (long)n, (long)n2);
            ((MediaController)MediaController.this).mediaPlayer.modelBank.activeMediaChangingChoice.setStatus(1);
            switch (n) {
                case 20066: {
                    mediaChanger = MediaController.this.changerList[0];
                    break;
                }
                case 20015: {
                    mediaChanger = MediaController.this.changerList[1];
                    break;
                }
                case 20073: {
                    mediaChanger = MediaController.this.changerList[2];
                    break;
                }
                case 20016: {
                    mediaChanger = MediaController.this.changerList[3];
                    break;
                }
                case 20159: {
                    mediaChanger = MediaController.this.changerList[5];
                    break;
                }
                case 20215: {
                    mediaChanger = MediaController.this.changerList[6];
                    break;
                }
                case 20006: {
                    mediaChanger = MediaController.this.changerList[7];
                    break;
                }
                case 20014: {
                    mediaChanger = MediaController.this.changerList[8];
                    break;
                }
                case 20362: {
                    mediaChanger = MediaController.this.changerList[9];
                    break;
                }
                default: {
                    ((MediaController)MediaController.this).logger.hmi.log(100000, 131240, (long)n);
                    return;
                }
            }
            int n4 = ((IntegerListCell)MediaController.this.changerMediaList[mediaChanger.getChangerID()].getCell(n2, 6)).getValue() - 1;
            if (n4 >= 0) {
                boolean bl = ((IntegerListCell)MediaController.this.changerMediaList[mediaChanger.getChangerID()].getCell(n2, 5)).getValue() == 1;
                if (bl) {
                    if (mediaChanger.isLoaded(n4)) {
                        if (MediaController.this.setMedia(mediaChanger, n4)) {
                            ((MediaController)MediaController.this).mediaPlayer.audioMgr.demute();
                            ((MediaController)MediaController.this).logger.sm.log(1000000, 131241, (long)n);
                            ((MediaController)MediaController.this).mediaPlayer.modelBank.getModel(n).fireEvent(0);
                        }
                    } else {
                        ((MediaController)MediaController.this).logger.main.log(1000000, 131242, (Object)mediaChanger.getSourceName(), (long)(n4 + 1));
                        return;
                    }
                } else {
                    ((MediaController)MediaController.this).logger.main.log(1000000, 131243, (Object)mediaChanger.getSourceName(), (long)(n4 + 1));
                    return;
                }
            } else {
                ((MediaController)MediaController.this).logger.main.log(1000000, 131244, (Object)mediaChanger.getSourceName(), (long)(n4 + 1));
                return;
            }
        }

        public void itemReleased(int n, int n2, int n3) {
        }
    }
}

