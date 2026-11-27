/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.redengineering.app.ie;

import de.audi.tghu.redengineering.app.ie.tasks.IETask;
import java.io.File;
import org.dsi.ifc.global.DSIGlobal;

public interface IEClient {
    public static final int DEFAULT_USER = 0;
    public static final int IE_CLIENT_ADDRESSBOOK = 0;
    public static final int IE_CLIENT_SOUND = 1;
    public static final int IE_CLIENT_NAVI_HB = 2;
    public static final int IE_CLIENT_NAVI_HMI = 3;
    public static final int IE_CLIENT_NAVI_ASIA = 4;
    public static final File EXCHANGE_DIR = new File("/mnt/persistence");
    public static final int EXCHANGE_DIR_LENGTH = EXCHANGE_DIR.getAbsolutePath().length() + 1;
    public static final File IE_FILE_ADDRESSBOOK = new File(EXCHANGE_DIR, "addressbook");
    public static final File IE_FILE_NAVI_HB = new File(EXCHANGE_DIR, "navigation_hb");
    public static final File IE_FILE_NAVI_ASIA = new File(EXCHANGE_DIR, "navigation_asia");
    public static final File IE_FILE_NAVI_HMI = new File(EXCHANGE_DIR, "navigation_hmi");
    public static final File IE_FILE_AUDIO = new File(EXCHANGE_DIR, "audio");
    public static final String IE_ZIPNAME = "ie.zip";
    public static final File IE_ZIPFILE = new File(EXCHANGE_DIR, "ie.zip");
    public static final String IE_ZIPNAME_AES = "ie.zip.aes";
    public static final File IE_ZIPFILE_AES = new File(EXCHANGE_DIR, "ie.zip.aes");

    public int getID();

    public void registerDSI(DSIGlobal var1);

    public void unregisterDSI();

    public void startImport(IETask var1);

    public void startExport(IETask var1);
}

