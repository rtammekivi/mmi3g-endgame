/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.phone.app;

import de.audi.atip.log.LogChannel;
import de.audi.atip.storage.NoSuchDataException;
import de.audi.atip.storage.StorageManager;
import de.audi.atip.storage.StorageUtils;
import de.audi.atip.sysapp.SysApp;

public class StorageAccess {
    static final int CACHE_SIZE = 10;
    private static final int NAMESPACE = StorageUtils.getNamespaceHash("de.audi.tghu.phone.app");
    private static final String EMPTY_SLOT = " ";
    private static final int SETUP_DIR = 1;
    private static final int SIMCARD_DIR = 1;
    private static final int AUTOPIN_DIR = 2;
    private static final int MAILBOX_DIR = 3;
    private static final int AUTOPIN_FLAG_DIR = 4;
    private static final int TIME_STAMP_DIR = 13;
    private static final int AUTO_ANSWER_DIR = 6;
    private static final int AUTO_REDIAL_DIR = 7;
    private static final int PRIVACY_MODE_DIR = 8;
    private static final int CALL_STACK_SORT_DIR = 9;
    private static final int STATUS_REPORT_ACTIVE_DIR = 10;
    private static final int VALIDITY_PERIOD_DIR = 11;
    private static final int STORE_SENT_SMS_DIR = 12;
    private static final int[] PATH_SIMCARD_ID = new int[]{NAMESPACE, 1, 1, 1};
    private static final int[] PATH_AUTOPIN = new int[]{NAMESPACE, 1, 2, 1};
    private static final int[] PATH_MAILBOX_NR = new int[]{NAMESPACE, 1, 3, 1};
    private static final int[] PATH_AUTOPIN_FLAG = new int[]{NAMESPACE, 1, 4, 1};
    private static final int[] PATH_TIME_STAMP = new int[]{NAMESPACE, 1, 13, 1};
    private static final int[] PATH_AUTO_ANSWER = new int[]{NAMESPACE, 1, 6, 1};
    private static final int[] PATH_AUTO_REDIAL = new int[]{NAMESPACE, 1, 7, 1};
    private static final int[] PATH_PRIVACY_MODE = new int[]{NAMESPACE, 1, 8, 1};
    private static final int[] PATH_CALL_STACK_SORT = new int[]{NAMESPACE, 1, 9, 1};
    private static final int[] PATH_SMS_STATUS_REPORT = new int[]{NAMESPACE, 1, 10, 1};
    private static final int[] PATH_SMS_VALIDITY_PERIOD = new int[]{NAMESPACE, 1, 11, 1};
    private static final int[] PATH_SMS_STORE_SENT = new int[]{NAMESPACE, 1, 12, 1};
    private LogChannel set;
    private StorageManager storageManager;
    private String[] simCardIDCache = new String[10];
    private String[] autoPINCache = new String[10];
    private String[] mailboxNrCache = new String[10];
    private int[] autoPINFlagCache = new int[10];
    private long[] timeStampCache = new long[10];
    private boolean initializedSIM = false;
    private int storeOnSentValue = -1;
    private int validityPeriodValue = -1;
    private int statusReportValue = -1;

    StorageAccess(LogChannel logChannel, StorageManager storageManager) {
        this.set = logChannel;
        this.storageManager = storageManager;
        this.initializedSIM = false;
        this.set.log(10000000, 197272);
    }

    private void updateCacheLine(int n, String string, String string2, String string3, int n2, long l) {
        this.simCardIDCache[n] = string;
        this.autoPINCache[n] = string2;
        this.mailboxNrCache[n] = string3;
        this.autoPINFlagCache[n] = n2;
        this.timeStampCache[n] = l;
    }

    private boolean initializeSIMValues(String string) {
        if (this.initializedSIM) {
            this.set.log(10000000, 197273, (Object)string);
            return true;
        }
        if (this.storageManager == null) {
            this.set.log(10000, 197274, (Object)string);
            return false;
        }
        this.set.log(10000000, 197275, (Object)string);
        this.initializedSIM = true;
        this.initCacheSIM();
        try {
            this.simCardIDCache = this.storageManager.getStringArray(PATH_SIMCARD_ID, this.simCardIDCache);
            this.set.log(10000000, 197276, (Object)string, (Object)this.simCardIDCache);
            this.autoPINCache = this.storageManager.getStringArray(PATH_AUTOPIN, this.autoPINCache);
            this.set.log(10000000, 197277, (Object)string, (Object)this.autoPINCache);
            this.mailboxNrCache = this.storageManager.getStringArray(PATH_MAILBOX_NR, this.mailboxNrCache);
            this.set.log(10000000, 197278, (Object)string, (Object)this.mailboxNrCache);
            this.autoPINFlagCache = this.storageManager.getIntArray(PATH_AUTOPIN_FLAG, this.autoPINFlagCache);
            this.set.log(10000000, 197279, (Object)string, (Object)this.autoPINFlagCache);
            this.timeStampCache = this.storageManager.getLongArray(PATH_TIME_STAMP, this.timeStampCache);
            this.set.log(10000000, 197280, (Object)string, (Object)this.timeStampCache);
        }
        catch (Exception exception) {
            this.set.log(100000, 197281, (Throwable)exception);
            this.storeCacheSIM();
        }
        return true;
    }

    private void initCacheSIM() {
        this.set.log(10000000, 197282);
        SysApp.getInstance();
        long l = SysApp.getCurrentTime();
        for (int i = 0; i < 10; ++i) {
            this.updateCacheLine(i, EMPTY_SLOT, EMPTY_SLOT, EMPTY_SLOT, 1, l);
        }
    }

    private void storeCacheSIM() {
        this.set.log(10000000, 197283);
        try {
            this.storageManager.setStringArray(PATH_SIMCARD_ID, this.simCardIDCache);
            this.storageManager.setStringArray(PATH_AUTOPIN, this.autoPINCache);
            this.storageManager.setStringArray(PATH_MAILBOX_NR, this.mailboxNrCache);
            this.storageManager.setIntArray(PATH_AUTOPIN_FLAG, this.autoPINFlagCache);
            this.storageManager.setLongArray(PATH_TIME_STAMP, this.timeStampCache);
            this.storageManager.flush();
        }
        catch (NoSuchDataException noSuchDataException) {
            this.set.log(100000, 197284, (Throwable)noSuchDataException);
        }
        catch (Exception exception) {
            this.set.log(100000, 197285, (Throwable)exception);
        }
    }

    private void initFlags() {
        this.set.log(10000000, 197286);
        try {
            this.storageManager.setInt(PATH_AUTO_ANSWER, 0);
            this.storageManager.setInt(PATH_AUTO_REDIAL, 0);
            this.storageManager.setInt(PATH_PRIVACY_MODE, 1);
            this.storageManager.setInt(PATH_CALL_STACK_SORT, 0);
            this.storageManager.flush();
        }
        catch (Exception exception) {
            this.set.log(100000, 197287, (Throwable)exception);
        }
    }

    void reset() {
        this.set.log(10000000, 197288);
        this.initCacheSIM();
        this.storeCacheSIM();
        this.initFlags();
    }

    private static boolean isEmpty(String string) {
        return EMPTY_SLOT.equals(string);
    }

    private static String decodeEmpty(String string) {
        return StorageAccess.isEmpty(string) ? null : string;
    }

    private static String encodeEmpty(String string) {
        return string == null ? EMPTY_SLOT : string;
    }

    private int getSIMCardIndex(String string) {
        for (int i = 0; i < 10; ++i) {
            String string2 = this.simCardIDCache[i];
            if (!(string2 == null || !string2.equals(string))) {
                return i;
            }
        }
        return -1;
    }

    private int getLRUIndex(long l) {
        this.set.log(10000000, 197289, l);
        int n = -1;
        long l2 = l;
        boolean bl = false;
        for (int i = 0; i < 10; ++i) {
            long l3 = l;
            try {
                l3 = this.timeStampCache[i];
            }
            catch (NullPointerException nullPointerException) {
                this.set.log(100000, 197290, (long)i);
            }
            this.set.log(10000000, 197291, l3, l2);
            if (!(l3 >= l2)) {
                l2 = l3;
                n = i;
                bl = true;
            }
        }
        if (!bl) {
            this.set.log(100000, 197292);
            n = 0;
        }
        return n;
    }

    private String getMailboxNumber(String string) {
        int n = this.getSIMCardIndex(string);
        return n < 0 ? null : StorageAccess.decodeEmpty(this.mailboxNrCache[n]);
    }

    private String getAutoPin(String string) {
        int n = this.getSIMCardIndex(string);
        return n < 0 ? null : StorageAccess.decodeEmpty(this.autoPINCache[n]);
    }

    private int getAutoPinFlag(String string) {
        int n = this.getSIMCardIndex(string);
        return n < 0 ? 1 : this.autoPINFlagCache[n];
    }

    private void setTimeStamp(String string) {
        if (string == null || StorageAccess.isEmpty(string)) {
            return;
        }
        SysApp.getInstance();
        long l = SysApp.getCurrentTime();
        int n = this.getSIMCardIndex(string);
        if (n >= 0) {
            this.timeStampCache[n] = l;
            this.set.log(10000000, 197293);
            this.storageManager.setLongArray(PATH_TIME_STAMP, this.timeStampCache);
            this.storageManager.flush();
            return;
        }
        n = this.getSIMCardIndex(EMPTY_SLOT);
        if (n < 0) {
            this.set.log(100000, 197294, (Object)string);
            return;
        }
        this.updateCacheLine(n, string, EMPTY_SLOT, EMPTY_SLOT, 1, l);
        this.set.log(10000000, 197295);
        this.storageManager.setStringArray(PATH_SIMCARD_ID, this.simCardIDCache);
        this.storageManager.setLongArray(PATH_TIME_STAMP, this.timeStampCache);
        this.storageManager.flush();
    }

    private void setMailboxNumber(String string, String string2) {
        if (string == null || StorageAccess.isEmpty(string)) {
            return;
        }
        String string3 = StorageAccess.encodeEmpty(string2);
        int n = this.getSIMCardIndex(string);
        if (n >= 0) {
            this.mailboxNrCache[n] = string3;
            this.set.log(10000000, 197296);
            this.storageManager.setStringArray(PATH_MAILBOX_NR, this.mailboxNrCache);
            this.storageManager.flush();
            return;
        }
        SysApp.getInstance();
        long l = SysApp.getCurrentTime();
        n = this.getSIMCardIndex(EMPTY_SLOT);
        if (n >= 0) {
            this.updateCacheLine(n, string, EMPTY_SLOT, string3, 1, l);
            this.set.log(10000000, 197297);
            this.storageManager.setStringArray(PATH_SIMCARD_ID, this.simCardIDCache);
            this.storageManager.setStringArray(PATH_MAILBOX_NR, this.mailboxNrCache);
            this.storageManager.flush();
            return;
        }
        n = this.getLRUIndex(l);
        this.set.log(10000000, 197298, (Object)this.simCardIDCache[n], (long)n);
        this.updateCacheLine(n, string, EMPTY_SLOT, string3, 1, l);
        this.storeCacheSIM();
    }

    private void setAutoPIN(String string, String string2) {
        if (string == null || StorageAccess.isEmpty(string)) {
            return;
        }
        String string3 = StorageAccess.encodeEmpty(string2);
        int n = this.getSIMCardIndex(string);
        if (n >= 0) {
            this.autoPINCache[n] = string3;
            this.set.log(10000000, 197299);
            this.storageManager.setStringArray(PATH_AUTOPIN, this.autoPINCache);
            this.storageManager.flush();
            return;
        }
        SysApp.getInstance();
        long l = SysApp.getCurrentTime();
        n = this.getSIMCardIndex(EMPTY_SLOT);
        if (n >= 0) {
            this.updateCacheLine(n, string, string3, EMPTY_SLOT, 1, l);
            this.set.log(10000000, 197300);
            this.storageManager.setStringArray(PATH_SIMCARD_ID, this.simCardIDCache);
            this.storageManager.setStringArray(PATH_AUTOPIN, this.autoPINCache);
            this.storageManager.setLongArray(PATH_TIME_STAMP, this.timeStampCache);
            this.storageManager.flush();
            return;
        }
        n = this.getLRUIndex(l);
        this.set.log(10000000, 197301, (Object)this.simCardIDCache[n], (Object)string, (long)n);
        this.updateCacheLine(n, string, string3, EMPTY_SLOT, 1, l);
        this.storeCacheSIM();
    }

    private void setAutoPINFlag(String string, int n) {
        if (string == null || StorageAccess.isEmpty(string)) {
            return;
        }
        int n2 = this.getSIMCardIndex(string);
        if (n2 >= 0) {
            this.autoPINFlagCache[n2] = n;
            this.set.log(10000000, 197302);
            this.storageManager.setIntArray(PATH_AUTOPIN_FLAG, this.autoPINFlagCache);
            this.storageManager.flush();
            return;
        }
        SysApp.getInstance();
        long l = SysApp.getCurrentTime();
        n2 = this.getSIMCardIndex(EMPTY_SLOT);
        if (n2 >= 0) {
            this.updateCacheLine(n2, string, EMPTY_SLOT, EMPTY_SLOT, n, l);
            this.set.log(10000000, 197303);
            this.storageManager.setStringArray(PATH_SIMCARD_ID, this.simCardIDCache);
            this.storageManager.setIntArray(PATH_AUTOPIN_FLAG, this.autoPINFlagCache);
            this.storageManager.setLongArray(PATH_TIME_STAMP, this.timeStampCache);
            this.storageManager.flush();
            return;
        }
        n2 = this.getLRUIndex(l);
        this.set.log(10000000, 197301, (Object)this.simCardIDCache[n2], (Object)string, (long)n2);
        this.updateCacheLine(n2, string, EMPTY_SLOT, EMPTY_SLOT, n, l);
        this.storeCacheSIM();
    }

    String loadMailboxNumber(String string) {
        this.set.log(10000000, 197304, (Object)string);
        return this.initializeSIMValues("loadMailboxNumber") ? this.getMailboxNumber(string) : null;
    }

    boolean storeMailboxNumber(String string, String string2) {
        this.set.log(10000000, 197305, (Object)string, (Object)string2);
        if (!this.initializeSIMValues("storeMailboxNumber")) {
            return false;
        }
        this.setMailboxNumber(string2, string);
        this.set.log(10000000, 197306, (Object)string, (Object)string2);
        return true;
    }

    String loadAutoPIN(String string) {
        this.set.log(10000000, 197307, (Object)string);
        return this.initializeSIMValues("loadAutoPIN") ? this.getAutoPin(string) : null;
    }

    boolean storeAutoPIN(String string, String string2) {
        this.set.log(10000000, 197308, (Object)string, (Object)string2);
        if (!this.initializeSIMValues("storeAutoPIN")) {
            return false;
        }
        this.setAutoPIN(string2, string);
        this.set.log(10000000, 197309, (Object)string, (Object)string2);
        return true;
    }

    int loadAutoPINFlag(String string) {
        this.set.log(10000000, 197310, (Object)string);
        return this.initializeSIMValues("loadAutoPINFlag") ? this.getAutoPinFlag(string) : 1;
    }

    boolean storeAutoPINFlag(int n, String string) {
        this.set.log(10000000, 197311, (Object)string, (long)n);
        if (!this.initializeSIMValues("storeAutoPINFlag")) {
            return false;
        }
        this.setAutoPINFlag(string, n);
        this.set.log(10000000, 197312, (Object)string, (long)n);
        return true;
    }

    boolean touch(String string) {
        this.set.log(10000000, 197313, (Object)string);
        if (!this.initializeSIMValues("touch")) {
            return false;
        }
        this.setTimeStamp(string);
        this.set.log(10000000, 197314, (Object)string);
        return true;
    }

    int loadAutoAnswerFlag() {
        this.set.log(10000000, 197315);
        try {
            int n = this.storageManager.getInt(PATH_AUTO_ANSWER, 0);
            this.set.log(10000000, 197316, (long)n);
            return n;
        }
        catch (Exception exception) {
            this.set.log(10000, 197317, (Throwable)exception);
            return 0;
        }
    }

    boolean storeAutoAnswerFlag(int n) {
        this.set.log(10000000, 197318, (long)n);
        try {
            this.storageManager.setInt(PATH_AUTO_ANSWER, n);
            this.set.log(10000000, 197319, (long)n);
        }
        catch (Exception exception) {
            this.set.log(10000, 197320, (Throwable)exception);
            return false;
        }
        return true;
    }

    int loadAutoRedialFlag() {
        this.set.log(10000000, 197321);
        try {
            int n = this.storageManager.getInt(PATH_AUTO_REDIAL, 0);
            this.set.log(10000000, 197322, (long)n);
            return n;
        }
        catch (Exception exception) {
            this.set.log(10000, 197323, (Throwable)exception);
            return 0;
        }
    }

    boolean storeAutoRedialFlag(int n) {
        this.set.log(10000000, 197324, (long)n);
        try {
            this.storageManager.setInt(PATH_AUTO_REDIAL, n);
            this.set.log(10000000, 197325, (long)n);
        }
        catch (Exception exception) {
            this.set.log(10000, 197326, (Throwable)exception);
            return false;
        }
        return true;
    }

    int loadPrivacyModeFlag() {
        this.set.log(10000000, 197327);
        try {
            int n = this.storageManager.getInt(PATH_PRIVACY_MODE, 1);
            this.set.log(10000000, 197328, (long)n);
            return n;
        }
        catch (Exception exception) {
            this.set.log(10000, 197329, (Throwable)exception);
            return 1;
        }
    }

    boolean storePrivacyModeFlag(int n) {
        this.set.log(10000000, 197330, (long)n);
        try {
            this.storageManager.setInt(PATH_PRIVACY_MODE, n);
            this.set.log(10000000, 197331, (long)n);
        }
        catch (Exception exception) {
            this.set.log(10000, 197332, (Throwable)exception);
            return false;
        }
        return true;
    }

    int loadCallStackSortFlag() {
        this.set.log(10000000, 197333);
        try {
            int n = this.storageManager.getInt(PATH_CALL_STACK_SORT, 0);
            this.set.log(10000000, 197334, (long)n);
            return n;
        }
        catch (Exception exception) {
            this.set.log(10000, 197335, (Throwable)exception);
            return 0;
        }
    }

    boolean storeCallStackSortFlag(int n) {
        this.set.log(10000000, 197336, (long)n);
        try {
            this.storageManager.setInt(PATH_CALL_STACK_SORT, n);
            this.set.log(10000000, 197337, (long)n);
        }
        catch (Exception exception) {
            this.set.log(10000, 197338, (Throwable)exception);
            return false;
        }
        return true;
    }

    public int loadStatusReportActive() {
        try {
            int n = this.storageManager.getInt(PATH_SMS_STATUS_REPORT, 0);
            this.set.log(10000000, 197339, (long)n);
            this.statusReportValue = n;
            return n;
        }
        catch (Exception exception) {
            this.set.log(10000, 197340, (Throwable)exception);
            return 0;
        }
    }

    public void storeStatusReportActive(int n) {
        try {
            if (this.statusReportValue != n) {
                this.set.log(10000000, 197341, (long)n);
                this.storageManager.setInt(PATH_SMS_STATUS_REPORT, n);
                this.statusReportValue = n;
            } else {
                this.set.log(10000000, 197342, (long)n);
            }
        }
        catch (Exception exception) {
            this.set.log(10000, 197343, (Throwable)exception);
        }
    }

    public int loadValidityPeriod() {
        try {
            int n = this.storageManager.getInt(PATH_SMS_VALIDITY_PERIOD, 255);
            this.set.log(10000000, 197344, (long)n);
            this.validityPeriodValue = n;
            return n;
        }
        catch (Exception exception) {
            this.set.log(10000, 197345, (Throwable)exception);
            return 0;
        }
    }

    public void storeValidityPeriod(int n) {
        try {
            if (this.validityPeriodValue != n) {
                this.set.log(10000000, 197346, (long)n);
                this.storageManager.setInt(PATH_SMS_VALIDITY_PERIOD, n);
                this.validityPeriodValue = n;
            } else {
                this.set.log(10000000, 197347, (long)n);
            }
        }
        catch (Exception exception) {
            this.set.log(10000, 197348, (Throwable)exception);
        }
    }

    public int loadStoreSentSMS() {
        try {
            int n = this.storageManager.getInt(PATH_SMS_STORE_SENT, 0);
            this.set.log(10000000, 197349, (long)n);
            this.storeOnSentValue = n;
            return n;
        }
        catch (Exception exception) {
            this.set.log(10000, 197350, (Throwable)exception);
            return 0;
        }
    }

    public void storeStoreSentSMS(int n) {
        try {
            if (this.storeOnSentValue != n) {
                this.set.log(10000000, 197351, (long)n);
                this.storageManager.setInt(PATH_SMS_STORE_SENT, n);
                this.storeOnSentValue = n;
            } else {
                this.set.log(10000000, 197352, (long)n);
            }
        }
        catch (Exception exception) {
            this.set.log(10000, 197353, (Throwable)exception);
        }
    }
}

