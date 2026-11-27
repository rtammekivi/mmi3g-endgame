/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app.db;

import de.audi.atip.base.Framework;
import de.audi.atip.log.LogChannel;
import java.io.BufferedReader;
import java.io.FileInputStream;
import java.io.IOException;
import java.io.InputStreamReader;
import java.util.HashMap;
import java.util.Map;

public class AudiUpdateFile {
    private LogChannel logChannel;
    private String filename;
    private Map data;

    public AudiUpdateFile(String string, LogChannel logChannel) {
        this.logChannel = logChannel;
        this.filename = string;
        this.data = this.readAudiUpdate();
    }

    private Map readAudiUpdate() {
        this.logChannel.log(10000000, "AudiUpdateFile#readAudiUpdate( %1 )", (Object)this.filename);
        if (this.filename == null || this.filename.length() == 0) {
            return null;
        }
        Map hashMap = new HashMap();
        BufferedReader bufferedReader = null;
        String string;
        try {
            bufferedReader = new BufferedReader(new InputStreamReader(new FileInputStream(this.filename), "UTF-8"));
            while (true) {
                if ((string = bufferedReader.readLine()) == null) break;
                int n = string.indexOf(61);
                if (n > 0 && n < string.length() - 1) {
                    String string2 = string.substring(0, n);
                    String string3 = string.substring(n + 1);
                    hashMap.put(string2, string3);
                }
            }
            bufferedReader.close();
        }
        catch (IOException iOException) {
            this.logChannel.log(10000000, "AudiUpdateFile#readAudiUpdate( %1 ) - failed with IOException", (Object)this.filename, (Throwable)iOException);
            hashMap = null;
        }
        return hashMap;
    }

    public boolean isValid() {
        return this.data != null && this.data.size() > 0;
    }

    public String getFilename() {
        return this.filename;
    }

    private String getHmiLanguage() {
        return Framework.getLanguageManager().getHMILanguage();
    }

    public String getDeviceName() {
        String string = null;
        if (this.data != null) {
            string = (String)this.data.get("device");
        }
        return string;
    }

    public String getDisplayName() {
        String string = null;
        if (this.data != null && (string = (String)this.data.get("name." + this.getHmiLanguage())) == null) {
            string = (String)this.data.get("name.default");
        }
        return string;
    }

    public String getDisplayVersion() {
        String string = null;
        if (this.data != null && (string = (String)this.data.get("version." + this.getHmiLanguage())) == null) {
            string = (String)this.data.get("version.default");
        }
        return string;
    }

    public String toString() {
        StringBuffer stringBuffer = new StringBuffer();
        stringBuffer.append(this.filename).append(" [").append(this.getDisplayVersion()).append(']');
        return stringBuffer.toString();
    }
}

