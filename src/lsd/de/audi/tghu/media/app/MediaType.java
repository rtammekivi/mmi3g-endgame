/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.media.app;

public interface MediaType {
    public static final int MT_UNDEFINED = 0;
    public static final int MT_CDDA = 1;
    public static final int MT_CD_ROM = 2;
    public static final int MT_VCD = 3;
    public static final int MT_SVCD = 4;
    public static final int MT_DVDA = 5;
    public static final int MT_DVDV = 6;
    public static final int MT_DVD_ROM = 7;
    public static final int MT_MINI_DISC = 8;
    public static final int MT_SD_CARD = 9;
    public static final int MT_USB = 10;
    public static final int MT_HDD = 11;
    public static final int MT_FILESYSTEM = 12;
    public static final int MT_RCP = 13;
    public static final int MT_AUX_RAW = 14;
    public static final int MT_AV_RAW = 15;
    public static final String[] TEXT = new String[]{"???", "Audio CD", "CD-ROM", "Video-CD", "Super Video-CD", "DVD-Audio", "DVD-Video", "DVD-ROM", "mini-disc", "SD-card", "USB", "HDD", "file media", "remote player", "Audio stream", "AV stream"};
}

