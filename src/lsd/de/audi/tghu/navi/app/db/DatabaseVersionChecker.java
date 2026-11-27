/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app.db;

import de.audi.atip.log.LogChannel;
import de.audi.tghu.navi.app.Navigation;
import de.audi.tghu.navi.app.command.DSIResponseContainer;
import de.audi.tghu.navi.app.db.AudiUpdateFile;
import de.audi.tghu.navi.app.db.DatabaseUpdateManager;
import java.io.File;
import java.util.ArrayList;
import java.util.List;

public class DatabaseVersionChecker
implements Runnable {
    private static final String UPDATE_FILENAME = "AudiUpdate.txt";
    private LogChannel logChannel = Navigation.getLogChannel();

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public void run() {
        synchronized (this) {
            try {
                List list = this.checkMountPoints();
                DatabaseUpdateManager.getInstance().databaseUpdateAvailable(list);
            }
            catch (Exception exception) {
                this.logChannel.log(100000, "DatabaseVersionChecker#run() - failed with Exception", (Throwable)exception);
            }
        }
    }

    private List checkMountPoints() {
        List list = null;
        final String etcConfigBase = DSIResponseContainer.getInstance().getEtcConfigBase();
        final String[] navMedia = DSIResponseContainer.getInstance().getNavMedia();
        if (etcConfigBase != null) {
            if (navMedia != null && navMedia.length > 0) {
                final AudiUpdateFile audiUpdateFile = new AudiUpdateFile(getUpdatefilename(etcConfigBase), this.logChannel);
                String displayVersion = null;
                if (audiUpdateFile.isValid()) {
                    displayVersion = audiUpdateFile.getDisplayVersion();
                    this.logChannel.log(10000000, "DatabaseVersionChecker#checkMountPoints() - current NavDB '%1' on '%2'", displayVersion, etcConfigBase);
                }
                else {
                    this.logChannel.log(100000, "DatabaseVersionChecker#checkMountPoints() - currentNavDB seems to be ejected! No valid '%1' found for etcConfigBase: '%2'!", "AudiUpdate.txt", etcConfigBase);
                }
                list = new ArrayList();
                for (int i = 0; i < navMedia.length; ++i) {
                    if (!etcConfigBase.equals(navMedia[i])) {
                        final AudiUpdateFile audiUpdateFile2 = new AudiUpdateFile(getUpdatefilename(navMedia[i]), this.logChannel);
                        if (audiUpdateFile2.isValid()) {
                            if (displayVersion == null || !displayVersion.equals(audiUpdateFile2.getDisplayVersion())) {
                                this.logChannel.log(10000000, "DatabaseVersionChecker#checkMountPoints() - navMedia[%3]='%2' mount point accepted! Version: '%1'.", audiUpdateFile2.getDisplayVersion(), navMedia[i], i);
                                list.add(audiUpdateFile2);
                            }
                            else {
                                this.logChannel.log(10000000, "DatabaseVersionChecker#checkMountPoints() - navMedia[%3]='%2' mount point dismissed! Same version: '%1'.", audiUpdateFile2.getDisplayVersion(), navMedia[i], i);
                            }
                        }
                        else {
                            this.logChannel.log(100000, "DatabaseVersionChecker#checkMountPoints() - navMedia[%3]='%2' mount point dismissed! %1 not found.", "AudiUpdate.txt", navMedia[i], i);
                        }
                    }
                    else {
                        this.logChannel.log(10000000, "DatabaseVersionChecker#checkMountPoints() - navMedia[%2]='%1' mount point dismissed! Equal mount point.", navMedia[i], i);
                    }
                }
            }
            else {
                this.logChannel.log(10000000, "DatabaseVersionChecker#checkMountPoints() - navMedia is empty!");
            }
        }
        else {
            this.logChannel.log(10000000, "DatabaseVersionChecker#checkMountPoints() - invalid etcConfigBase: %1!", etcConfigBase);
        }
        return list;
    }

    private static String getUpdatefilename(String string) {
        String string2 = null;
        if (string != null) {
            StringBuffer stringBuffer = new StringBuffer();
            stringBuffer.append(string);
            if (!string.endsWith(File.separator)) {
                stringBuffer.append(File.separator);
            }
            stringBuffer.append(UPDATE_FILENAME);
            string2 = stringBuffer.toString();
        }
        return string2;
    }
}

