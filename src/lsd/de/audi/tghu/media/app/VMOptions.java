/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.media.app;

public class VMOptions {
    public static final String DEBUG_SOURCE = "media.debug.mmsource";
    public static final String DEBUG_CONTENT = "media.debug.mmcontent";
    public static final String DEBUG_TRANSFER = "media.debug.transfer";
    public static final String DEBUG_DATA_WINDOW_RADIUS = "media.debug.datacontent.windowradius";
    public static final String DEBUG_DATA_WINDOW_THRESHOLD = "media.debug.datacontent.windowthreshold";
    private static final String DEV_TRANS_CONTENT_FILTER = "media.dev.transferfilter";
    private static final String DEV_CONTENT_FILTER = "media.dev.mmfilter";
    private static final String DEV_CONTENT_FILTER_FOR_BASIC = "media.dev.mmfilter4basic";
    private static final String DVD_MEMU_WHILE_DRIVING_TIMEOUT = "dvd.menu.timeout";
    private static final String DEV_DELETION_DISCLAIMER = "media.dev.deletiondisclaimer";
    private static final String DEV_IMPORT_SCAN_SCREEN = "media.dev.importscanscreen";
    private static final boolean mmSourceDebug = System.getProperty((String)"media.debug.mmsource", (String)"false").equalsIgnoreCase((String)"true");
    private static final boolean mmContentDebug = System.getProperty((String)"media.debug.mmcontent", (String)"false").equalsIgnoreCase((String)"true");
    private static final boolean mmTransferDebug = System.getProperty((String)"media.debug.transfer", (String)"false").equalsIgnoreCase((String)"true");
    private static final boolean transferFilter = System.getProperty((String)"media.dev.transferfilter", (String)"on").equals((Object)"on");
    private static final boolean mmfilter = System.getProperty((String)"media.dev.mmfilter", (String)"on").equals((Object)"on");
    private static final boolean mmfilter4Basic = System.getProperty((String)"media.dev.mmfilter4basic", (String)"on").equals((Object)"on");
    public static final long dvdMenuTimeoutMillis = Long.getLong((String)"dvd.menu.timeout", (long)7000L).longValue();
    private static final boolean deletionDisclaimer = System.getProperty((String)"media.dev.deletiondisclaimer", (String)"on").equals((Object)"on");
    private static final boolean importScanScreen = System.getProperty((String)"media.dev.importscanscreen", (String)"on").equals((Object)"on");

    public static boolean isSourceDebugOutputEnabled() {
        return mmSourceDebug;
    }

    public static boolean isContentDebugOutputEnabled() {
        return mmContentDebug;
    }

    public static boolean isTransferDebugOutputEnabled() {
        return mmTransferDebug;
    }

    public static boolean isContentFilterOn() {
        return mmfilter;
    }

    public static boolean isTransferContentFilterOn() {
        return transferFilter;
    }

    public static boolean isContentFilter4BasicOn() {
        return mmfilter4Basic && VMOptions.isContentFilterOn();
    }

    public static boolean isDeletionDisclaimerEnabled() {
        return deletionDisclaimer;
    }

    public static boolean isImportScanScreenEnabled() {
        return importScanScreen;
    }
}

