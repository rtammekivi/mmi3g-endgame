/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.redengineering.app;

import de.audi.atip.base.Framework;
import de.audi.atip.base.StartupManager;

public class Utilities {
    private static final int[] ADDR_TRAIN_VERSION = new int[]{3, 0, 0, 0, 0, 0, 18, 4};
    private static final int[] ADDR_HU_VERSION = new int[]{1, 0, 0, 0, 0, 0, 0, 4109};
    private static final int[] ADDR_FOT_TEMP = new int[]{3, 0, 0, 0, 0, 0, 0, 4};
    private static String fullReleaseText = null;
    private static String fullMuSwVersionText = null;
    private static String fotTemp = null;

    public static String getHUSwVersion() {
        Framework.getLogChannel("App.Swdl.Main").log(100000, 0x110004);
        String string = null;
        if (Framework.isWindows()) {
            return "WinHU";
        }
        if (StartupManager.getInstance().isDownloadActive()) {
            return "Download";
        }
        if (fullMuSwVersionText == null) {
            try {
                Framework.getLogChannel("App.Swdl.Main").log(100000, 0x110005);
                string = Framework.getStorageManager().getString(ADDR_HU_VERSION);
            }
            catch (Exception exception) {
                Framework.getLogChannel("App.Swdl.Main").log(100000, 0x110006, (Throwable)exception);
                try {
                    string = new String(Framework.getStorageManager().getByteArray(ADDR_HU_VERSION));
                }
                catch (Exception exception2) {
                    Framework.getLogChannel("App.Swdl.Main").log(100000, 0x110007, (Throwable)exception2);
                    string = "?";
                }
            }
            if (string == null) {
                string = "??";
            }
            fullMuSwVersionText = string;
        }
        return fullMuSwVersionText;
    }

    public static String getFOTTemp() {
        Framework.getLogChannel("App.Swdl.Main").log(100000, 0x110008);
        int n = -1;
        if (Framework.isWindows()) {
            return "10";
        }
        if (StartupManager.getInstance().isDownloadActive()) {
            return "Download";
        }
        if (fotTemp == null) {
            try {
                n = Framework.getStorageManager().getInt(ADDR_FOT_TEMP, 1);
            }
            catch (Exception exception) {
                exception.printStackTrace();
            }
        }
        fotTemp = new Integer(n).toString();
        return fotTemp;
    }

    public static String getMostTrainVerion(boolean bl) {
        Framework.getLogChannel("App.Swdl.Main").log(100000, 0x110009);
        if (Framework.isWindows()) {
            return "WinTV";
        }
        if (StartupManager.getInstance().isDownloadActive()) {
            return "Download";
        }
        if (fullReleaseText == null) {
            String string = null;
            try {
                Framework.getLogChannel("App.Swdl.Main").log(100000, 0x110005);
                string = Framework.getStorageManager().getString(ADDR_TRAIN_VERSION);
            }
            catch (Exception exception) {
                Framework.getLogChannel("App.Swdl.Main").log(100000, 0x110006, (Throwable)exception);
                try {
                    string = new String(Framework.getStorageManager().getByteArray(ADDR_HU_VERSION));
                }
                catch (Exception exception2) {
                    Framework.getLogChannel("App.Swdl.Main").log(100000, 0x110007, (Throwable)exception2);
                    string = "?";
                }
            }
            if (string == null) {
                string = "??";
            }
            fullReleaseText = string;
        }
        if (!bl) {
            try {
                int n = fullReleaseText.indexOf(95);
                if (n == -1) {
                    return fullReleaseText;
                }
                int n2 = fullReleaseText.indexOf(95, n + 1);
                n = fullReleaseText.indexOf(95, n2 + 1);
                return fullReleaseText.substring(n2 + 1, n);
            }
            catch (Exception exception) {
                Framework.getLogChannel("App.Swdl.Main").log(10000000, 0x11000A);
            }
        }
        return fullReleaseText;
    }

    public static String getTextToolVersion() {
        String string = "";
        Object object;
        if ((object = System.getProperty("TextToolVerion")) != null) {
            string = (String)object;
        }
        return string;
    }
}

