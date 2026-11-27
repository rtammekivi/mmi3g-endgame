/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.media.app.video.setup;

import de.audi.atip.hmi.model.ChoiceListener;
import de.audi.atip.hmi.model.IntegerListCell;
import de.audi.atip.hmi.model.ListCell;
import de.audi.atip.hmi.model.ListListener;
import de.audi.atip.hmi.model.LongListCell;
import de.audi.atip.hmi.model.TextListCell;
import de.audi.atip.hmi.modelaccess.ListModelApp;
import de.audi.tghu.media.app.ATIPServices;
import de.audi.tghu.media.app.MediaModelBank;
import de.audi.tghu.media.app.video.VideoContent;
import de.audi.tghu.media.app.video.setup.Childlock;
import de.audi.tghu.media.app.video.setup.DVDStorage;
import de.audi.tghu.media.app.video.setup.LanguageMapping;
import org.dsi.ifc.media.AudioStream;

public class VideoSettings
implements ListListener,
ChoiceListener {
    private static final String LABEL = "[MC Video] VideoSettings";
    static final ListCell CELL_CHECKBOX_DISABLED = new IntegerListCell(0);
    static final ListCell CELL_CHECKBOX_ENABLED = new IntegerListCell(1);
    private static final int LANGUAGE_COL_COUNT = 4;
    private static final int LANGUAGE_COL_TEXT = 0;
    private static final int LANGUAGE_COL_CHECKBOX = 1;
    private static final int LANGUAGE_COL_EXT = 2;
    private static final int LANGUAGE_COL_CODE = 3;
    private static final int SUBTITLE_COL_COUNT = 3;
    private static final int SUBTITLE_COL_TEXT = 0;
    private static final int SUBTITLE_COL_CHECKBOX = 1;
    private static final int SUBTITLE_COL_CODE = 2;
    private static final int PICTURE_COL_COUNT = 2;
    private static final int PICTURE_COL_ID = 0;
    private static final int PICTURE_COL_CHECKBOX = 1;
    private static final int PICTURE_INDEX_AUTOMATIC = 0;
    private static final int PICTURE_INDEX_DEFAULT = 1;
    private static final int PICTURE_INDEX_WIDESCREEN = 2;
    private static final int PICTURE_INDEX_ZOOM = 3;
    private static final int PICTURE_INDEX_CINEMASCOPE = 4;
    private static final int HMI_VIDEO_NORM_AUTO = 0;
    private static final int HMI_VIDEO_NORM_PAL = 1;
    private static final int HMI_VIDEO_NORM_NTSC = 2;
    private static final int HMI_AUDIO_CODING_UNKNOWN = 0;
    private static final int HMI_AUDIO_CODING_DOLBYAC3 = 1;
    private static final int HMI_AUDIO_CODING_MPEG = 2;
    private static final int HMI_AUDIO_CODING_MPEGEXT = 3;
    private static final int HMI_AUDIO_CODING_LPCM = 4;
    private static final int HMI_AUDIO_CODING_DTS = 5;
    private static final int HMI_AUDIO_CODING_SDDS = 6;
    private static final int HMI_AUDIO_CODING_MLP = 7;
    private final VideoContent vc;
    private final MediaModelBank mmb;
    private final DVDStorage storage;
    public final Childlock childlock;
    private final LanguageMapping languageMapping;

    public VideoSettings(VideoContent videoContent) {
        this.vc = videoContent;
        this.mmb = videoContent.getModelBank();
        this.storage = new DVDStorage(videoContent.getStorage().getStorageManager(), videoContent.logger);
        this.childlock = new Childlock(videoContent, this.storage);
        this.languageMapping = new LanguageMapping(this.vc.logger);
        this.mmb.videoSetupTVNormChoice.setChoiceListener(this);
        this.mmb.videoSetupAudioList.setListListener(this);
        this.mmb.videoSetupAudioList.setMaxColumns(4);
        this.mmb.videoSetupSubtitleList.setListListener(this);
        this.mmb.videoSetupSubtitleList.setMaxColumns(4);
        this.initVideoFormatList();
    }

    public void reset() {
        this.mmb.videoSetupAudioList.clear();
        this.mmb.videoSetupSubtitleList.clear();
    }

    public void restoreVideoFormat() {
        this.vc.dsi.setVideoFormat(this.storage.loadVideoFormat());
    }

    public void updateVideoNorm(int n) {
        switch (n) {
            case 3: {
                this.vc.logger.dsi.log(10000000, 132390);
                this.mmb.videoSetupTVNormChoice.setValue(0);
                break;
            }
            case 2: {
                this.vc.logger.dsi.log(10000000, 132391);
                this.mmb.videoSetupTVNormChoice.setValue(2);
                break;
            }
            case 1: {
                this.vc.logger.dsi.log(10000000, 132392);
                this.mmb.videoSetupTVNormChoice.setValue(1);
                break;
            }
            case 0: {
                this.vc.logger.dsi.log(10000, 132393);
                break;
            }
            default: {
                this.vc.logger.dsi.log(10000, 132394, (long)n);
            }
        }
    }

    public void updateVideoFormat(int n) {
        try {
            int n2;
            this.mmb.videoSetupPictureFormatList.beginTransaction();
            n2 = 0;
            int n3 = this.mmb.videoSetupPictureFormatList.getLength();
            for (; n2 < n3; ++n2) {
                this.mmb.videoSetupPictureFormatList.setCell(n2, 1, CELL_CHECKBOX_DISABLED);
            }
            switch (n) {
                case 5: {
                    this.vc.logger.dsi.log(10000000, 132395);
                    n2 = 0;
                    break;
                }
                case 3: {
                    this.vc.logger.dsi.log(10000000, 132396);
                    n2 = 3;
                    break;
                }
                case 2: {
                    this.vc.logger.dsi.log(10000000, 132397);
                    n2 = 2;
                    break;
                }
                case 4: {
                    this.vc.logger.dsi.log(10000000, 132398);
                    n2 = 4;
                    break;
                }
                case 1: {
                    this.vc.logger.dsi.log(10000000, 132399);
                    n2 = 1;
                    break;
                }
                default: {
                    n2 = -1;
                    this.vc.logger.dsi.log(10000, 132400, (long)n);
                }
            }
            this.mmb.videoSetupPictureFormatList.setSelected(n2);
            if (n2 >= 0) {
                this.mmb.videoSetupPictureFormatList.setCell(n2, 1, CELL_CHECKBOX_ENABLED);
            }
            this.mmb.videoSetupPictureFormatList.endTransaction();
            this.storage.saveVideoFormat(n);
        }
        catch (Exception exception) {
            this.vc.logger.main.log(10000, 132401, (Object)LABEL, (Throwable)exception);
            this.mmb.videoSetupPictureFormatList.abortTransaction();
        }
    }

    public void updateActiveAudioStream(int n) {
        int n2 = this.mmb.videoSetupAudioList.getLength();
        if (n >= 0 && n < n2) {
            this.updateActiveEntry(this.mmb.videoSetupAudioList, n, 1);
        } else {
            this.vc.logger.dsi.log(10000, 132402, (Object)LABEL, (long)n, (long)n2);
        }
    }

    public void updateAudioStreamList(AudioStream[] audioStreamArray) {
        int n2 = 0;
        for (int n = 0; n < audioStreamArray.length; ++n) {
            AudioStream audioStream = audioStreamArray[n];
            if (!(audioStream != null && audioStream.languageCode != 0)) {
                ++n2;
            }
        }
        if (n2 == audioStreamArray.length) {
            this.vc.logger.dsi.log(10000, 132403, (Object)LABEL);
            return;
        }
        try {
            this.mmb.videoSetupAudioList.beginTransaction();
            this.mmb.videoSetupAudioList.clear();
            this.mmb.videoSetupAudioList.setMaxRows(audioStreamArray.length);
            for (int n = 0; n < audioStreamArray.length; ++n) {
                try {
                    AudioStream audioStream = audioStreamArray[n];
                    long l = audioStream.languageCode;
                    if (l != 0L) {
                        ListCell[] listCellArray = new ListCell[4];
                        listCellArray[0] = new TextListCell(this.languageMapping.translate(l));
                        listCellArray[1] = CELL_CHECKBOX_DISABLED;
                        listCellArray[2] = this.getLanguageExtension(audioStream.audioCoding);
                        listCellArray[3] = new LongListCell(l);
                        this.mmb.videoSetupAudioList.addRow(listCellArray);
                    } else {
                        this.vc.logger.dsi.log(10000, 132404, (Object)LABEL, (long)n);
                    }
                }
                catch (NullPointerException nullPointerException) {
                    this.vc.logger.dsi.log(10000, 132405, (Object)LABEL, (long)n);
                }
            }
            this.mmb.videoSetupAudioList.endTransaction();
        }
        catch (Exception exception) {
            this.vc.logger.main.log(10000, 132406, (Object)LABEL, (Throwable)exception);
            this.mmb.videoSetupAudioList.abortTransaction();
        }
    }

    public void updateActiveSubtitle(int n) {
        int n2 = this.mmb.videoSetupSubtitleList.getLength();
        if (n >= 0 && n < n2) {
            this.updateActiveEntry(this.mmb.videoSetupSubtitleList, n, 1);
        } else {
            this.vc.logger.dsi.log(10000, 132407, (Object)LABEL, (long)n, (long)n2);
        }
    }

    public void updateSubtitleList(long[] lArray) {
        int n2 = 0;
        for (int n = 0; n < lArray.length; ++n) {
            if (lArray[n] == 0L) {
                ++n2;
            }
        }
        if (n2 == lArray.length) {
            this.vc.logger.dsi.log(10000, 132408, (Object)LABEL);
            return;
        }
        try {
            this.mmb.videoSetupSubtitleList.beginTransaction();
            this.mmb.videoSetupSubtitleList.clear();
            this.mmb.videoSetupSubtitleList.setMaxRows(lArray.length);
            for (int n = 0; n < lArray.length; ++n) {
                long l = lArray[n] & 0xFFFFL;
                if (l == 0L) {
                    this.vc.logger.dsi.log(10000, 132409, (Object)LABEL, l);
                } else if (l == 65535L) {
                    ListCell[] listCellArray = new ListCell[3];
                    listCellArray[0] = new TextListCell(ATIPServices.getHMIService().getText(27000));
                    listCellArray[1] = CELL_CHECKBOX_DISABLED;
                    listCellArray[2] = new LongListCell(l);
                    this.mmb.videoSetupSubtitleList.addRow(listCellArray);
                } else {
                    ListCell[] listCellArray = new ListCell[3];
                    listCellArray[0] = new TextListCell(this.languageMapping.translate(l));
                    listCellArray[1] = CELL_CHECKBOX_DISABLED;
                    listCellArray[2] = new LongListCell(l);
                    this.mmb.videoSetupSubtitleList.addRow(listCellArray);
                }
            }
            this.mmb.videoSetupSubtitleList.endTransaction();
        }
        catch (Exception exception) {
            this.vc.logger.main.log(10000, 132410, (Object)LABEL, (Throwable)exception);
            this.mmb.videoSetupSubtitleList.abortTransaction();
        }
    }

    public void itemSelected(int n, int n2, int n3) {
        this.vc.logger.hmi.log(10000000, 132411, (Object)LABEL, (long)n, (long)n2);
        switch (n) {
            case 20245: {
                this.videoNormSelected(n2);
                break;
            }
            case 20243: {
                this.videoFormatSelected(n2);
                break;
            }
            case 20244: {
                this.vc.dsi.setSubtitle(n2);
                break;
            }
            case 20239: {
                this.vc.dsi.setAudioStream(n2);
                break;
            }
            default: {
                this.vc.logger.hmi.log(10000, 132412, (Object)LABEL, (long)n, (long)n2);
            }
        }
    }

    public void keyTyped(int n) {
    }

    public void keyPressed(int n) {
    }

    public void keyReleased(int n) {
    }

    public void itemFocused(int n, int n2, int n3) {
    }

    public void itemReleased(int n, int n2, int n3) {
    }

    private void initVideoFormatList() {
        this.mmb.videoSetupPictureFormatList.setListListener(this);
        this.mmb.videoSetupPictureFormatList.setMaxColumns(2);
        this.mmb.videoSetupPictureFormatList.setMaxRows(5);
        ListCell[] listCellArray = new ListCell[2];
        listCellArray[0] = new IntegerListCell(0);
        listCellArray[1] = CELL_CHECKBOX_DISABLED;
        this.mmb.videoSetupPictureFormatList.addRow(listCellArray);
        listCellArray = new ListCell[2];
        listCellArray[0] = new IntegerListCell(1);
        listCellArray[1] = CELL_CHECKBOX_DISABLED;
        this.mmb.videoSetupPictureFormatList.addRow(listCellArray);
        listCellArray = new ListCell[2];
        listCellArray[0] = new IntegerListCell(2);
        listCellArray[1] = CELL_CHECKBOX_DISABLED;
        this.mmb.videoSetupPictureFormatList.addRow(listCellArray);
        listCellArray = new ListCell[2];
        listCellArray[0] = new IntegerListCell(3);
        listCellArray[1] = CELL_CHECKBOX_DISABLED;
        this.mmb.videoSetupPictureFormatList.addRow(listCellArray);
        listCellArray = new ListCell[2];
        listCellArray[0] = new IntegerListCell(4);
        listCellArray[1] = CELL_CHECKBOX_DISABLED;
        this.mmb.videoSetupPictureFormatList.addRow(listCellArray);
    }

    private void videoFormatSelected(int n) {
        switch (n) {
            case 0: {
                this.vc.logger.hmi.log(10000000, 132413);
                this.vc.dsi.setVideoFormat(5);
                break;
            }
            case 1: {
                this.vc.logger.hmi.log(10000000, 132414);
                this.vc.dsi.setVideoFormat(1);
                break;
            }
            case 2: {
                this.vc.logger.hmi.log(10000000, 132415);
                this.vc.dsi.setVideoFormat(2);
                break;
            }
            case 3: {
                this.vc.logger.hmi.log(10000000, 132416);
                this.vc.dsi.setVideoFormat(3);
                break;
            }
            case 4: {
                this.vc.logger.hmi.log(10000000, 132417);
                this.vc.dsi.setVideoFormat(4);
                break;
            }
            default: {
                this.vc.logger.hmi.log(10000, 132418, (long)n);
            }
        }
    }

    private void videoNormSelected(int n) {
        switch (n) {
            case 0: {
                this.vc.logger.dsi.log(10000000, 132419);
                this.vc.dsi.setVideoNorm(3);
                break;
            }
            case 2: {
                this.vc.logger.dsi.log(10000000, 132420);
                this.vc.dsi.setVideoNorm(2);
                break;
            }
            case 1: {
                this.vc.logger.dsi.log(10000000, 132421);
                this.vc.dsi.setVideoNorm(1);
                break;
            }
            default: {
                this.vc.logger.dsi.log(10000, 132422, (long)n);
            }
        }
    }

    private void updateActiveEntry(ListModelApp listModelApp, int n, int n2) {
        try {
            listModelApp.beginTransaction();
            for (int i = 0, n3 = listModelApp.getLength(); i < n3; ++i) {
                listModelApp.setCell(i, n2, CELL_CHECKBOX_DISABLED);
            }
            listModelApp.setSelected(-1);
            listModelApp.setSelected(n);
            listModelApp.setCell(n, n2, CELL_CHECKBOX_ENABLED);
            listModelApp.endTransaction();
        }
        catch (Exception exception) {
            this.vc.logger.main.log(10000, 132423, (Object)LABEL, (long)listModelApp.getID(), (Throwable)exception);
            listModelApp.abortTransaction();
        }
    }

    private IntegerListCell getLanguageExtension(int n) {
        int n2;
        switch (n) {
            case 0: {
                n2 = 1;
                break;
            }
            case 6: {
                n2 = 5;
                break;
            }
            case 4: {
                n2 = 4;
                break;
            }
            case 8: {
                n2 = 7;
                break;
            }
            case 2: {
                n2 = 2;
                break;
            }
            case 3: {
                n2 = 3;
                break;
            }
            case 7: {
                n2 = 6;
                break;
            }
            default: {
                n2 = 0;
            }
        }
        return new IntegerListCell(n2);
    }
}

