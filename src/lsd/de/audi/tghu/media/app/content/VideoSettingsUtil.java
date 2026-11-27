/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.media.app.content;

import de.audi.atip.hmi.model.IntegerListCell;
import de.audi.atip.hmi.model.ListCell;
import de.audi.atip.hmi.model.ListListener;
import de.audi.atip.hmi.modelaccess.ListModelApp;
import de.audi.tghu.media.app.content.ISO639LanguageMapping;
import org.dsi.ifc.media.AudioStream;

public class VideoSettingsUtil {
    private static final ListCell CELL_SELECTION_DESELECTED = new IntegerListCell(0);
    private static final ListCell CELL_SELECTION_SELECTED = new IntegerListCell(1);
    public static final int AUDIO_STREAM_COLUMNS = 4;
    public static final int AUDIO_STREAM_COL_LANGUAGE_ID = 0;
    public static final int AUDIO_STREAM_COL_SELECTION = 1;
    public static final int AUDIO_STREAM_COL_CODING = 2;
    public static final int AUDIO_STREAM_COL_LANG_EXTENSION = 3;
    public static final int AUDIO_STREAM_CODING_UNKNOWN = 0;
    public static final int AUDIO_STREAM_CODING_AC3 = 1;
    public static final int AUDIO_STREAM_CODING_MPEG = 2;
    public static final int AUDIO_STREAM_CODING_MPEGEXT = 3;
    public static final int AUDIO_STREAM_CODING_PCM = 4;
    public static final int AUDIO_STREAM_CODING_DTS = 5;
    public static final int AUDIO_STREAM_CODING_SDDS = 6;
    public static final int AUDIO_STREAM_CODING_MLP = 7;
    public static final int AUDIO_STREAM_LANG_EXT_ID_UNSPECIFIED = 0;
    public static final int AUDIO_STREAM_LANG_EXT_ID_NORMAL = 1;
    public static final int AUDIO_STREAM_LANG_EXT_ID_VISUALLY_IMPAIRED = 2;
    public static final int AUDIO_STREAM_LANG_EXT_ID_DIRECTORS_COMMENT1 = 3;
    public static final int AUDIO_STREAM_LANG_EXT_ID_DIRECTORS_COMMENT2 = 4;
    private static final int PIC_FORMAT_COLUMNS = 2;
    private static final int PIC_FORMAT_COL_ID = 0;
    private static final int PIC_FORMAT_COL_SELECTION = 1;
    public static final int PIC_FORMAT_ID_UNDEFINED = -1;
    public static final int PIC_FORMAT_ID_AUTOMATIC = 0;
    public static final int PIC_FORMAT_ID_DEFAULT = 1;
    public static final int PIC_FORMAT_ID_WIDESCREEN = 2;
    public static final int PIC_FORMAT_ID_ZOOM = 3;
    public static final int PIC_FORMAT_ID_CINEMASCOPE = 4;

    public static void initAudioStreamListModel(ListModelApp listModelApp, ListListener listListener) {
        listModelApp.setListListener(listListener);
        listModelApp.setMaxColumns(2);
        listModelApp.clear();
    }

    public static void updateAudioStreamListModel(ListModelApp listModelApp, AudioStream[] audioStreamArray) {
        for (int i = 0; i < audioStreamArray.length; ++i) {
            AudioStream audioStream = audioStreamArray[i];
            String string = ISO639LanguageMapping.getText(audioStream.getLanguageCode());
            if (string == null) {
                StringBuffer stringBuffer = new StringBuffer(ISO639LanguageMapping.languageCodeToString(audioStream.getLanguageCode()));
                stringBuffer.append("???");
                string = stringBuffer.toString();
            }
            int n = VideoSettingsUtil.getAudioCodingID(audioStream.getAudioCoding());
            int n2 = VideoSettingsUtil.getAudioLangExtensionID(audioStream.getAudioLanguageExtension());
        }
    }

    public static void initPictureFormatListModel(ListModelApp listModelApp, ListListener listListener) {
        listModelApp.setListListener(listListener);
        listModelApp.setMaxColumns(2);
        listModelApp.clear();
        ListCell[] listCellArray = new ListCell[2];
        listCellArray[0] = new IntegerListCell(0);
        listCellArray[1] = CELL_SELECTION_DESELECTED;
        listModelApp.addRow(listCellArray);
        listCellArray[0] = new IntegerListCell(1);
        listCellArray[1] = CELL_SELECTION_DESELECTED;
        listModelApp.addRow(listCellArray);
        listCellArray[0] = new IntegerListCell(2);
        listCellArray[1] = CELL_SELECTION_DESELECTED;
        listModelApp.addRow(listCellArray);
        listCellArray[0] = new IntegerListCell(3);
        listCellArray[1] = CELL_SELECTION_DESELECTED;
        listModelApp.addRow(listCellArray);
        listCellArray[0] = new IntegerListCell(4);
        listCellArray[1] = CELL_SELECTION_DESELECTED;
        listModelApp.addRow(listCellArray);
    }

    public static boolean setPictureFormatSelection(ListModelApp listModelApp, int n) {
        int n2 = listModelApp.getLength();
        boolean bl = false;
        for (int i = 0; i < n2; ++i) {
            ListCell listCell = CELL_SELECTION_DESELECTED;
            if (VideoSettingsUtil.getPictureFormatID(listModelApp, i) == n) {
                listCell = CELL_SELECTION_SELECTED;
                bl = true;
            }
            listModelApp.setCell(i, 1, listCell);
        }
        return bl;
    }

    public static int getPictureFormatID(ListModelApp listModelApp, int n) {
        try {
            return ((IntegerListCell)listModelApp.getCell(n, 0)).getValue();
        }
        catch (IndexOutOfBoundsException indexOutOfBoundsException) {
            return -1;
        }
    }

    private static final int getAudioCodingID(int n) {
        switch (n) {
            case 0: {
                return 1;
            }
            case 6: {
                return 5;
            }
            case 4: {
                return 4;
            }
            case 8: {
                return 7;
            }
            case 2: {
                return 2;
            }
            case 3: {
                return 3;
            }
            case 7: {
                return 6;
            }
        }
        return 0;
    }

    private static final int getAudioLangExtensionID(int n) {
        switch (n) {
            case 1: {
                return 1;
            }
            case 2: {
                return 2;
            }
            case 3: {
                return 3;
            }
            case 4: {
                return 4;
            }
        }
        return 0;
    }
}

