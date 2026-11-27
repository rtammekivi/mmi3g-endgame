/*
 * Decompiled with CFR 0.152.
 * 
 * Could not load the following classes:
 *  de.audi.atip.base.SystemOutLogChannel
 */
package de.audi.tghu.phone.app.sms;

import de.audi.atip.base.Framework;
import de.audi.atip.base.SystemOutLogChannel;
import de.audi.atip.hmi.model.IntegerListCell;
import de.audi.atip.hmi.model.ListCell;
import de.audi.atip.hmi.model.LongListCell;
import de.audi.atip.hmi.model.TextListCell;
import de.audi.atip.hmi.modelaccess.ListModelApp;
import de.audi.atip.log.LogChannel;
import de.audi.atip.sds.GCFList;
import de.audi.tghu.addressbook.app.common.ADBPhoneUtils;
import de.audi.tghu.phone.app.ModelAccess;
import de.audi.tghu.phone.app.sms.SMSDiag;
import de.audi.tghu.phone.app.sms.SMSListRow;
import de.audi.tghu.phone.app.sms.SMSNumberExtractor;
import java.util.ArrayList;
import java.util.HashMap;
import java.util.Map;
import org.dsi.ifc.sms.SMData;
import org.dsi.ifc.sms.SMDateTime;
import org.dsi.ifc.sms.SMListEntry;

public abstract class SMSUtils {
    static LogChannel logger = Framework.getLogChannel((String)"App.Phone.SMS");
    private static final int LIST_COLUMN_NAME = 1;
    private static final int LIST_COLUMN_NUMBER = 6;
    private static final int NUMBER_COLUMN_NUMBER = 0;

    static boolean isIncoming(final SMListEntry smListEntry) {
        if (smListEntry == null) {
            return false;
        }
        final int status = smListEntry.getStatus();
        return status == 1 || status == 2;
    }

    static boolean isOutgoing(final SMListEntry smListEntry) {
        if (smListEntry == null) {
            return false;
        }
        final int status = smListEntry.getStatus();
        return status == 3 || status == 4;
    }

    static boolean isNew(final SMListEntry smListEntry) {
        if (smListEntry == null) {
            return false;
        }
        final int status = smListEntry.getStatus();
        return status == 1 || status == 4;
    }

    static long getIdentifier(final ListModelApp listModelApp, final int n) {
        if (listModelApp == null) {
            System.err.println("getIdentifier: No list given!");
            return -1L;
        }
        final int length = listModelApp.getLength();
        if (n < 0 || n > length) {
            System.err.println("getIdentifier: Requesting row #" + n + " of " + length + "!");
            return -1L;
        }
        if (listModelApp.getMaxColumns() < 3) {
            System.err.println("getIdentifier: Not enough columns!");
            return -1L;
        }
        final ListCell cell = listModelApp.getCell(n, 3);
        if (cell == null || !(cell instanceof LongListCell)) {
            System.err.println("getIdentifier: Not a long list cell!");
            return -1L;
        }
        return ((LongListCell)cell).getValue();
    }

    static int getType(final ListModelApp listModelApp, final int n) {
        if (listModelApp == null) {
            System.err.println("getType: No list given!");
            return -1;
        }
        final int length = listModelApp.getLength();
        if (n < 0 || n > length) {
            System.err.println("getType: Requesting row #" + n + " of " + length + "!");
            return -1;
        }
        if (listModelApp.getMaxColumns() < 4) {
            System.err.println("getType: Not enough columns!");
            return -1;
        }
        final ListCell cell = listModelApp.getCell(n, 4);
        if (cell == null || !(cell instanceof IntegerListCell)) {
            System.err.println("getType: Not an integer list cell!");
            return -1;
        }
        return ((IntegerListCell)cell).getValue();
    }

    static short getReference(final ListModelApp listModelApp, final int n) {
        if (listModelApp == null) {
            System.err.println("getReference: No list given!");
            return -1;
        }
        final int length = listModelApp.getLength();
        if (n < 0 || n > length) {
            System.err.println("getReference: Requesting row #" + n + " of " + length + "!");
            return -1;
        }
        if (listModelApp.getMaxColumns() < 5) {
            System.err.println("getReference: Not enough columns!");
            return -1;
        }
        final ListCell cell = listModelApp.getCell(n, 5);
        if (cell == null || !(cell instanceof IntegerListCell)) {
            System.err.println("getReference: Not an integer list cell!");
            return -1;
        }
        return (short)((IntegerListCell)cell).getValue();
    }

    static String getCombinedReference(ListModelApp listModelApp, int n) {
        String string = SMSUtils.getReference(listModelApp, n) + SMSUtils.getPhoneNumberAsPartOfCombinedReference(listModelApp, n);
        return string;
    }

    static HashMap fillSMSList(ArrayList arrayList, ListModelApp listModelApp) {
        HashMap hashMap = SMSUtils.findConcatReferences((ArrayList)arrayList);
        logger.log((int)10000000, (int)198376, (Object)hashMap);
        listModelApp.clear();
        if (arrayList == null) {
            logger.log((int)10000000, (int)198377);
            return hashMap;
        }
        listModelApp.setMaxColumns((int)7);
        int n = arrayList.size();
        if (listModelApp.getMaxRows() < n) {
            listModelApp.setMaxRows((int)n);
        }
        int n2 = 0;
        while (n2 < n) {
            SMListEntry sMListEntry = (SMListEntry)arrayList.get((int)n2);
            long l = sMListEntry.getIdentifier();
            String string = SMSUtils.getCombinedReference((SMListEntry)sMListEntry);
            short s = sMListEntry.getConcatIndex();
            int n3 = sMListEntry.getType();
            if (SMSUtils.isConcatenatedSMS((int)n3) && s > 1 && hashMap.containsKey((Object)string)) {
                logger.log((int)10000000, (int)198378, (Object)string, (long)((long)s), (long)l);
            } else {
                SMSListRow sMSListRow = new SMSListRow((int)SMSUtils.getIcon((SMListEntry)sMListEntry), (String)SMSUtils.getName((SMListEntry)sMListEntry), (long)l, (int)n3, (short)sMListEntry.getReference(), (String)sMListEntry.getPhoneNumber());
                logger.log((int)10000000, (int)198379, (Object)sMSListRow);
                listModelApp.addRow(sMSListRow.getCells());
            }
            ++n2;
        }
        return hashMap;
    }

    static String getCombinedReference(final SMListEntry smListEntry) {
        String s;
        if (smListEntry.getPhoneNumber() == null) {
            s = smListEntry.getReference() + "";
        }
        else {
            s = smListEntry.getReference() + smListEntry.getPhoneNumber();
        }
        SMSUtils.logger.log(10000000, 198380, s);
        return s;
    }

    static HashMap findConcatReferences(ArrayList arrayList) {
        HashMap hashMap = new HashMap();
        if (arrayList == null || arrayList.isEmpty()) {
            return hashMap;
        }
        ArrayList arrayList2 = new ArrayList();
        String object2 = "";
        boolean[] blArray = null;
        int n = 0;
        long l = -1L;
        Object object3 = null;
        int n2 = arrayList.size();
        while (n < n2) {
            SMListEntry sMListEntry = (SMListEntry)arrayList.get(n);
            if (SMSUtils.isConcatenatedSMS(sMListEntry.getType())) {
                l = sMListEntry.getIdentifier();
                String object = SMSUtils.getCombinedReference(sMListEntry);
                short s2 = sMListEntry.getConcatIndex();
                short s = sMListEntry.getConcatNrMsgs();
                if (s2 > s) {
                    logger.log(10000, 198381, (long)s2, (long)s);
                    ++n;
                    continue;
                }
                if (blArray == null) {
                    blArray = SMSUtils.initRefsFound(s);
                    object2 = object;
                }
                if (object.equals(object2)) {
                    blArray[s2] = true;
                    object3 = object;
                    hashMap.put(object3, SMSUtils.addSMSID2(hashMap, sMListEntry));
                } else {
                    logger.log(10000000, 198382, (long)s2, l);
                    arrayList2.add(sMListEntry);
                }
            }
            ++n;
        }
        int n3 = SMSUtils.getMissingReference(blArray);
        if (n3 > -1) {
            logger.log(100000, 198383, object2, (long)n3);
            ArrayList object = (ArrayList)hashMap.remove(object3);
            logger.log(100000, 198384, object3, object);
        }
        hashMap.putAll(SMSUtils.findConcatReferences(arrayList2));
        return hashMap;
    }

    private static boolean[] initRefsFound(short n) {
        boolean[] blArray = new boolean[n + 1];
        int n2 = 1;
        while (n2 <= n) {
            blArray[n2] = false;
            ++n2;
        }
        return blArray;
    }

    private static int getMissingReference(final boolean[] array) {
        if (array == null) {
            SMSUtils.logger.log(100000, 198385);
            return -1;
        }
        for (int length = array.length, i = 1; i < length; ++i) {
            if (!array[i]) {
                SMSUtils.logger.log(10000000, 198386, i);
                return i;
            }
        }
        SMSUtils.logger.log(10000000, 198387);
        return -1;
    }

    static void fillSMSNumberList(SMData sMData, String string) {
        logger.log((int)10000000, (int)198388);
        ListModelApp listModelApp = ModelAccess.getModels().smsNumberList;
        listModelApp.clear();
        if (sMData == null) {
            logger.log((int)10000000, (int)198389);
            return;
        }
        if (string == null) {
            logger.log((int)10000000, (int)198390);
        }
        String string2 = sMData.getPhoneNumber();
        logger.log((int)10000000, (int)198391);
        if (string2 != null && !string2.equals((Object)"")) {
            boolean bl = SMSUtils.containsLetters((String)string2);
            if (!bl) {
                logger.log((int)10000000, (int)198392);
                listModelApp.addRow((ListCell)new TextListCell((String)string2));
            }
        }
        java.util.List arrayList = SMSNumberExtractor.extractPhoneNumbers((String)string);
        int n = arrayList.size();
        if (listModelApp.getMaxRows() <= n) {
            listModelApp.setMaxRows((int)(n + 1));
        }
        int n2 = 0;
        while (n2 < n) {
            listModelApp.addRow((ListCell)new TextListCell((String)arrayList.get((int)n2).toString()));
            ++n2;
        }
    }

    private static ArrayList addSMSID2(HashMap hashMap, SMListEntry sMListEntry) {
        ArrayList arrayList;
        String string = SMSUtils.getCombinedReference(sMListEntry);
        if (!hashMap.containsKey(string)) {
            arrayList = new ArrayList();
            hashMap.put(string, arrayList);
        } else {
            arrayList = (ArrayList)hashMap.get(string);
        }
        int n = arrayList.size();
        if (n == 0) {
            arrayList.add(sMListEntry);
        } else {
            boolean bl = false;
            for (int i = 0; i < n; ++i) {
                SMListEntry sMListEntry2 = (SMListEntry)arrayList.get(i);
                if (!(sMListEntry.getConcatIndex() >= sMListEntry2.getConcatIndex())) {
                    arrayList.add(i, sMListEntry);
                    bl = true;
                    break;
                }
            }
            if (!bl) {
                arrayList.add(sMListEntry);
            }
        }
        return arrayList;
    }

    private static boolean isConcatenatedSMS(final int n) {
        return n == 4 || n == 3;
    }

    static boolean isReadable(final int n) {
        return n == 2 || n == 0 || n == 3 || n == 5;
    }

    static boolean isReport(int n) {
        return n == 5;
    }

    static int getIcon(SMListEntry sMListEntry) {
        if (sMListEntry == null) {
            return 0;
        }
        int n = sMListEntry.getType();
        int n2 = sMListEntry.getStatus();
        switch (n) {
            case 1: 
            case 4: {
                return 0;
            }
            case 5: {
                return n2 == 2 ? 6 : 2;
            }
        }
        System.out.println("getIcon: Unhandled type " + n + "!");
        switch (n2) {
            case 2: {
                return 1;
            }
            case 3: {
                return 3;
            }
            case 1: {
                return 4;
            }
            case 4: {
                return 5;
            }
            case 0: 
        }
        System.err.println("getIcon: Unhandled status " + n2 + "!");
        return 0;
    }

    static String getName(final SMListEntry smListEntry) {
        if (smListEntry == null) {
            return null;
        }
        return ADBPhoneUtils.getDisplayName(smListEntry.getMatchedName(), smListEntry.getPhoneNumber());
    }

    static String getTimeStamp(SMDateTime sMDateTime) {
        return SMSUtils.fillDate((short)sMDateTime.getDay()) + "." + SMSUtils.fillDate((short)sMDateTime.getMonth()) + "." + sMDateTime.getYear() + "   " + SMSUtils.fillDate((short)sMDateTime.getHour()) + ":" + SMSUtils.fillDate((short)sMDateTime.getMinute()) + ":" + SMSUtils.fillDate((short)sMDateTime.getSecond());
    }

    private static String fillDate(short s) {
        String string = new Short((short)s).toString();
        if (string.length() == 1) {
            string = "0" + string;
        }
        return string;
    }

    static boolean hasValidTimeStamp(final SMDateTime smDateTime) {
        return smDateTime.getDay() != 0 || smDateTime.getMonth() != 0 || smDateTime.getYear() != 0 || smDateTime.getHour() != 0 || smDateTime.getMinute() != 0 || smDateTime.getSecond() != 0;
    }

    public static String getName(ListModelApp listModelApp, int n) {
        return SMSUtils.getEntryText((ListModelApp)listModelApp, (int)n, (int)1);
    }

    public static String getNumber(final ListModelApp listModelApp, final int n) {
        int n2 = 6;
        if (listModelApp == ModelAccess.getModels().smsNumberList) {
            n2 = 0;
        }
        final String entryText = getEntryText(listModelApp, n, n2);
        if (containsLetters(entryText)) {
            return "";
        }
        return entryText;
    }

    static String getPhoneNumberAsPartOfCombinedReference(ListModelApp listModelApp, int n) {
        int n2 = 6;
        if (listModelApp == ModelAccess.getModels().smsNumberList) {
            n2 = 0;
        }
        return SMSUtils.getEntryText((ListModelApp)listModelApp, (int)n, (int)n2);
    }

    private static String getEntryText(ListModelApp listModelApp, int n, int n2) {
        int n3 = 0;
        try {
            n3 = listModelApp.getLength();
        }
        catch (NullPointerException nullPointerException) {
            System.err.println("SMSUtils#getEntry: No list given!");
            return "";
        }
        if (n < 0 || n > n3) {
            System.err.println("SMSUtils#getEntry: Requesting row #" + n + " of " + n3 + "!");
            return "";
        }
        if (listModelApp.getMaxColumns() < n2 + 1) {
            System.err.println("SMSUtils#getEntry: Not enough columns!");
            return "";
        }
        ListCell listCell = listModelApp.getCell(n, n2);
        if (listCell == null || !(listCell instanceof TextListCell)) {
            System.err.println("SMSUtils#getEntry: Not a text list cell!");
            return "";
        }
        String string = ((TextListCell)listCell).getText();
        if (string == null) {
            string = "";
        }
        return string;
    }

    static short getValidityPeriod(int n) {
        switch (n) {
            case 0: {
                return 11;
            }
            case 1: {
                return 143;
            }
            case 2: {
                return 167;
            }
            case 3: {
                return 173;
            }
            case 4: {
                return 255;
            }
        }
        System.err.println((String)("getValidityPeriod: Unhandled value " + n + ", assuming maximal period!"));
        return 255;
    }

    static short getValidityModelValue(short s) {
        if (s >= 0 && s <= 11) {
            return 0;
        }
        if (s >= 12 && s <= 143) {
            return 1;
        }
        if (s >= 144 && s <= 167) {
            return 2;
        }
        if (s >= 168 && s <= 173) {
            return 3;
        }
        if (s >= 174 && s <= 255) {
            return 4;
        }
        System.err.println((String)("getValidityModelValue: Unhandled period " + s + ", assuming maximum!"));
        return 4;
    }

    static int getStatusReportFlag(int n) {
        switch (n) {
            case 0: {
                return 0;
            }
            case 1: {
                return 1;
            }
        }
        System.err.println((String)("getStatusReportFlag: Unhandled value " + n + ", assuming OFF!"));
        return 0;
    }

    static int getStatusReportModelValue(int n) {
        switch (n) {
            case 0: {
                return 0;
            }
            case 1: {
                return 1;
            }
        }
        System.err.println((String)("getStatusReportModelValue: Unhandled flag " + n + ", assuming OFF!"));
        return 0;
    }

    static boolean containsLetters(String string) {
        int n = string.length();
        int n2 = 0;
        while (n2 < n) {
            char c = string.charAt((int)n2);
            if (Character.isLetter((char)c)) {
                return true;
            }
            ++n2;
        }
        return false;
    }

    static int getStoreSentFlag(int n) {
        switch (n) {
            case 0: {
                return 0;
            }
            case 1: {
                return 1;
            }
        }
        System.err.println((String)("getStoreSentFlag: Unhandled value " + n + ", assuming OFF!"));
        return 0;
    }

    static int getStoreSentModelValue(int n) {
        switch (n) {
            case 0: {
                return 0;
            }
            case 1: {
                return 1;
            }
        }
        System.err.println((String)("getStoreSentModelValue: Unhandled flag " + n + ", assuming OFF!"));
        return 0;
    }

    private static ArrayList createSMSArrayList() {
        short s = 22;
        short s2 = 23;
        short[] sArray = new short[]{3, 5, 1, 2};
        short[] sArray2 = new short[]{5, 3, 1, 2, 4};
        ArrayList arrayList = new ArrayList();
        int n;
        for (n = 0; n < 4; ++n) {
            arrayList.add((Object)new SMListEntry((long)((long)n), (int)1, (String)SMSDiag.numbers[n], (String)SMSDiag.names[n], (int)3, (int)1, (SMDateTime)SMSDiag.createSMDateTime((int)n), (short)s, (short)5, (short)sArray[n]));
        }
        n = 4;
        while (n < 9) {
            arrayList.add((Object)new SMListEntry((long)((long)n), (int)1, (String)SMSDiag.numbers[n], (String)SMSDiag.names[n], (int)3, (int)1, (SMDateTime)SMSDiag.createSMDateTime((int)n), (short)s2, (short)5, (short)sArray2[n - 4]));
            ++n;
        }
        return arrayList;
    }

    static String normalizeNumber(String string) {
        int n;
        try {
            n = string.length();
        }
        catch (NullPointerException nullPointerException) {
            return null;
        }
        StringBuffer stringBuffer = new StringBuffer((String)"");
        int n2 = 0;
        while (n2 < n) {
            stringBuffer.append((String)SMSUtils.filterStr((String)string.substring((int)n2, (int)(n2 + 1))));
            ++n2;
        }
        return stringBuffer.toString();
    }

    static String filterStr(final String s) {
        return ("0".equals(s) || "1".equals(s) || "2".equals(s) || "3".equals(s) || "4".equals(s) || "5".equals(s) || "6".equals(s) || "7".equals(s) || "8".equals(s) || "9".equals(s) || "+".equals(s) || "*".equals(s) || "#".equals(s) || "p".equalsIgnoreCase(s) || "w".equalsIgnoreCase(s)) ? s : "";
    }

    public static void main(String[] stringArray) {
        logger = new SystemOutLogChannel();
        String string = "+49(170)123-456789p12345";
        System.out.println((String)("Number: " + string + "; normalized number: " + SMSUtils.normalizeNumber((String)string) + "\n"));
        ArrayList arrayList = SMSUtils.createSMSArrayList();
        System.out.println((Object)GCFList.arrayListToGCFListStr((ArrayList)arrayList, (boolean)true));
        System.out.println((Object)SMSUtils.findConcatReferences((ArrayList)arrayList));
    }
}

