// 
// Decompiled by Procyon v0.6.0
// 

package de.audi.tghu.phone.app.sms;

import java.util.Random;
import org.dsi.ifc.sms.SMDateTime;
import org.dsi.ifc.sms.SMListEntry;
import org.dsi.ifc.sms.SMStorage;
import org.dsi.ifc.sms.DSISMS;
import de.audi.tghu.phone.app.common.PhoneUtils;
import de.audi.atip.diag.sw.SwDiagnosisGateway;
import de.audi.tghu.phone.app.sms.SMSHandler;
import de.audi.tghu.phone.app.sms.SMSListener;
import de.audi.tghu.phone.app.sms.SMSSimulation;

public class SMSDiag implements SwDiagnosisGateway
{
    static String[] names;
    static String[] numbers;
    private static final String SMS_DELETE_STATUS = "smsDeleteStatus";
    private static final String INCOMING_SMS = "incomingSMS";
    private static final String OUTGOING_SMS = "outgoingSMS";
    private static final String IDS_TO_DELETE = "idsToDelete";
    private static final String IDS_TO_READ = "idsToRead";
    private static String[] keys;
    private static final String UPDATE_SM_LIST = "update_sms_list";
    private static final String UPDATE_SM_LIST_CONCAT = "update_sms_list_concatenated";
    private static final String ACTIVATE_SM_SIMULATION = "activate_sm_simulation";
    private static final String UPDATE_SMS_READY = "update_sms_ready";
    private static final String UPDATE_SMS_NOT_READY = "update_sms_not_ready";
    private static final String UPDATE_SM_INDICATION_NEW = "update_sm_indication_new";
    private static final String UPDATE_SM_INDICATION_NO_UNREAD = "update_sm_indication_no_unread";
    private static final String UPDATE_SM_STORAGE_FULL = "update_sm_storage_full";
    private static final String UPDATE_SM_STORAGE_NOT_FULL = "update_sm_storage_not_full";
    private static final String UPDATE_OVERFLOW_TRUE = "update_overflow_true";
    private static final String UPDATE_OVERFLOW_FALSE = "update_overflow_false";
    private String[] commands;
    private SMSHandler smsHandler;
    private SMSListener smsListener;
    
    public SMSDiag(final SMSHandler smsHandler, final SMSListener smsListener) {
        this.commands = new String[] { "activate_sm_simulation", "update_sms_list", "update_sms_list_concatenated", "update_sms_ready", "update_sms_not_ready", "update_overflow_true", "update_overflow_false", "update_sm_indication_new", "update_sm_indication_no_unread", "update_sm_storage_full", "update_sm_storage_not_full" };
        this.smsHandler = smsHandler;
        this.smsListener = smsListener;
    }
    
    public String[] getCommands() {
        return this.commands;
    }
    
    public int getId() {
        return 518;
    }
    
    public String[] getKeys() {
        return SMSDiag.keys;
    }
    
    public String getName() {
        return "SMS";
    }
    
    public Object getValue(final String s) {
        if (s.equals("smsDeleteStatus")) {
            return new Integer(this.smsHandler.getSMSDeleteStatus());
        }
        if (s.equals("incomingSMS")) {
            return this.smsListener.getIncomingSMS();
        }
        if (s.equals("outgoingSMS")) {
            return this.smsListener.getOutgoingSMS();
        }
        if (s.equals("idsToDelete")) {
            return this.smsListener.getIDsToDelete();
        }
        if (s.equals("idsToRead")) {
            return this.smsListener.getIDsToRead();
        }
        System.err.println("SMSDiag#getValue: Unhandled key '" + s + "'!");
        return null;
    }
    
    public int processCommand(String string, Object object) {
        try {
            String[] stringArray = PhoneUtils.parseArgs(object.toString());
            if (string.equals(ACTIVATE_SM_SIMULATION)) {
                this.smsHandler.setDSISMS(new SMSSimulation(this.smsListener));
            } else if (string.equals(UPDATE_SM_LIST)) {
                int n = 0;
                if (stringArray != null && stringArray.length > 0) {
                    n = Integer.parseInt(stringArray[0]);
                }
                if (n != 0) {
                    this.smsListener.updateSMList(SMSDiag.createFullSMSArray(), 1);
                } else {
                    this.smsListener.updateSMList(SMSDiag.createSMSArray(), 1);
                }
            } else if (string.equals(UPDATE_SMS_READY)) {
                this.smsListener.updateSMSConnected(true, 1);
            } else if (string.equals(UPDATE_SMS_NOT_READY)) {
                this.smsListener.updateSMSConnected(false, 1);
            } else if (string.equals(UPDATE_OVERFLOW_FALSE)) {
                this.smsListener.updateSMOverflowIndication(false, 1);
            } else if (string.equals(UPDATE_OVERFLOW_TRUE)) {
                this.smsListener.updateSMOverflowIndication(true, 1);
            } else if (string.equals(UPDATE_SM_LIST_CONCAT)) {
                this.smsListener.updateSMList(SMSDiag.createConcatenatedSMS(), 1);
            } else if (string.equals(UPDATE_SM_INDICATION_NEW)) {
                this.smsListener.updateSMIndication(1, 1);
            } else if (string.equals(UPDATE_SM_INDICATION_NO_UNREAD)) {
                this.smsListener.updateSMIndication(0, 1);
            } else if (string.equals(UPDATE_SM_STORAGE_FULL)) {
                this.smsListener.updateSMStorages(new SMStorage[]{new SMStorage(2, 20, 20)}, 1);
            } else if (string.equals(UPDATE_SM_STORAGE_NOT_FULL)) {
                this.smsListener.updateSMStorages(new SMStorage[]{new SMStorage(2, 18, 20)}, 1);
            } else {
                return -10;
            }
        }
        catch (Exception exception) {
            exception.printStackTrace();
            return -1;
        }
        return 0;
    }
    
    private static SMListEntry[] createFullSMSArray() {
        short s = 23;
        short s2 = 22;
        short s3 = 0;
        short s4 = 0;
        SMListEntry[] sMListEntryArray = new SMListEntry[26];
        int n;
        for (n = 0; n < 11; ++n) {
            sMListEntryArray[n] = new SMListEntry((long)((long)n), (int)2, (String)numbers[n], (String)names[n], (int)0, (int)4, (SMDateTime)SMSDiag.createInvalidSMDateTime(), (short)0, (short)s3, (short)s4);
        }
        for (n = 11; n < 15; ++n) {
            sMListEntryArray[n] = new SMListEntry((long)((long)n), (int)1, (String)numbers[n], (String)names[n], (int)3, (int)1, (SMDateTime)SMSDiag.createSMDateTime((int)n), (short)s2, (short)5, (short)((short)(n - 10)));
        }
        for (n = 15; n < 20; ++n) {
            sMListEntryArray[n] = new SMListEntry((long)((long)n), (int)2, (String)numbers[n], (String)names[n], (int)3, (int)2, (SMDateTime)SMSDiag.createSMDateTime((int)n), (short)s, (short)5, (short)((short)(n - 14)));
        }
        for (n = 20; n < 26; ++n) {
            String string = numbers[n];
            String string2 = names[n];
            sMListEntryArray[n] = new SMListEntry((long)((long)n), (int)2, (String)string, (String)string2, (int)0, (int)2, (SMDateTime)SMSDiag.createSMDateTime((int)n), (short)0, (short)s3, (short)s4);
        }
        return sMListEntryArray;
    }
    
    private static SMListEntry[] createSMSArray() {
        short s = 22;
        short s2 = 23;
        short[] sArray = new short[]{3, 5, 1, 2};
        short[] sArray2 = new short[]{5, 3, 1, 2, 4};
        int[] nArray = new int[]{2, 3, 1, 4, 1, 1, 5, 2, 0};
        SMListEntry[] sMListEntryArray = new SMListEntry[9];
        int n;
        for (n = 0; n < 4; ++n) {
            sMListEntryArray[n] = new SMListEntry((long)((long)n), (int)1, (String)numbers[n], (String)names[n], (int)0, (int)nArray[n], (SMDateTime)SMSDiag.createSMDateTime((int)n), (short)s, (short)5, (short)sArray[n]);
        }
        for (n = 4; n < 9; ++n) {
            sMListEntryArray[n] = new SMListEntry((long)((long)n), (int)1, (String)numbers[n], (String)names[n], (int)nArray[n], (int)10, (SMDateTime)SMSDiag.createSMDateTime((int)n), (short)s2, (short)5, (short)sArray2[n - 4]);
        }
        return sMListEntryArray;
    }
    
    private static SMListEntry[] createConcatenatedSMS() {
        SMListEntry[] sMListEntryArray = new SMListEntry[]{new SMListEntry((long)4L, (int)1, (String)"111", (String)"Foo", (int)3, (int)1, (SMDateTime)new SMDateTime((short)2007, (short)6, (short)11, (short)13, (short)34, (short)52), (short)17, (short)3, (short)3), new SMListEntry((long)3L, (int)1, (String)"111", (String)"Bar", (int)3, (int)1, (SMDateTime)new SMDateTime((short)2007, (short)6, (short)11, (short)13, (short)34, (short)52), (short)17, (short)3, (short)3), new SMListEntry((long)2L, (int)1, (String)"111", (String)"Bim", (int)3, (int)1, (SMDateTime)new SMDateTime((short)2007, (short)6, (short)11, (short)13, (short)34, (short)51), (short)17, (short)3, (short)2), new SMListEntry((long)1L, (int)1, (String)"111", (String)"Bam", (int)3, (int)1, (SMDateTime)new SMDateTime((short)2007, (short)6, (short)11, (short)9, (short)8, (short)1), (short)17, (short)3, (short)1)};
        return sMListEntryArray;
    }
    
    static SMDateTime createSMDateTime(int n) {
        Random random = new Random(n);
        short s = (short)(random.nextInt(10) + 2000);
        short s2 = (short)(random.nextInt(12) + 1);
        short s3 = (short)(random.nextInt(31) + 1);
        short s4 = (short)(random.nextInt(12) + 1);
        short s5 = (short)(random.nextInt(24) + 1);
        short s6 = (short)(random.nextInt(60) + 1);
        return new SMDateTime(s, s2, s3, s4, s5, s6);
    }
    
    static SMDateTime createInvalidSMDateTime() {
        short s = 0;
        short s2 = 0;
        short s3 = 0;
        short s4 = 0;
        short s5 = 0;
        short s6 = 0;
        return new SMDateTime(s, s2, s3, s4, s5, s6);
    }
    
    static {
        SMSDiag.names = new String[] { "Alpha", "Bravo", "Charlie", "Delta", "Echo", "Foxtrott", "Golf", "Hotel", "India", "Juliett", "Kilo", "Lima", "Mike", "November", "Oscar", "Papa", "Quebec", "Romeo", "Sierra", "Tango", "Uniform", "Viktor", "Whiskey", "X-Ray", "Yankee", "Zulu" };
        SMSDiag.numbers = new String[] { "555-0001", "555-0002", "555-0003", "555-0004", "555-0005", "555-0006", "555-0007", "555-0008", "555-0009", "555-0010", "555-0011", "555-0012", "555-0013", "555-0014", "555-0015", "555-0016", "555-0017", "555-0018", "555-0019", "555-0020", "555-0021", "555-0022", "555-0023", "555-0024", "555-0025", "555-0026" };
        SMSDiag.keys = new String[] { "smsDeleteStatus", "incomingSMS", "outgoingSMS", "idsToDelete", "idsToRead" };
    }
}
