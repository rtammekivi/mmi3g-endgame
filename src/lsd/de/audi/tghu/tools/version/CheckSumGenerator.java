/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.tools.version;

import de.audi.atip.base.Framework;
import de.audi.atip.log.LogChannel;
import java.io.FileInputStream;
import java.security.MessageDigest;

public class CheckSumGenerator {
    public static final int ALGORITHM_MD5 = 0;
    public static final int ALGORITHM_SHA = 1;
    private static LogChannel logCh = Framework.getLogChannel("Ext.VersionChecker");

    public String generateCheckSum(String string, int n) throws Exception {
        byte[] byArray = this.messageDigest(string, n);
        logCh.log(100000000, 1114645, (long)(byArray.length << 3));
        StringBuffer stringBuffer = new StringBuffer(byArray.length + 2);
        int n2 = 0;
        for (int i = 0; i < byArray.length; ++i) {
            n2 = byArray[i] & 0xFF;
            if (n2 < 16) {
                stringBuffer.append("0");
            }
            stringBuffer.append(Integer.toHexString(byArray[i] & 0xFF));
        }
        return stringBuffer.toString();
    }

    byte[] messageDigest(String string, int n) throws Exception {
        MessageDigest messageDigest;
        switch (n) {
            case 0: {
                messageDigest = MessageDigest.getInstance("MD5");
                break;
            }
            case 1: {
                messageDigest = MessageDigest.getInstance("SHA");
                break;
            }
            default: {
                logCh.log(100000, 1114646, (long)n);
                return new byte[0];
            }
        }
        byte[] byArray = new byte[8192];
        FileInputStream fileInputStream = new FileInputStream(string);
        int n2 = 0;
        while ((n2 = fileInputStream.read(byArray)) > -1) {
            messageDigest.update(byArray, 0, n2);
        }
        fileInputStream.close();
        return messageDigest.digest();
    }
}

