/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.addressbook.app.common;

import de.audi.atip.base.Framework;
import de.audi.atip.hmi.model.IntegerListCell;
import de.audi.atip.hmi.model.ListCell;
import de.audi.atip.hmi.model.TextListCell;
import de.audi.atip.hmi.modelaccess.ListModelApp;
import de.audi.atip.interapp.CallListEntry;

public class ADBPhoneUtils {
    public static void fillCallStackLists(ListModelApp listModelApp, ListModelApp listModelApp2, CallListEntry[] callListEntryArray, boolean bl) {
        listModelApp.beginTransaction();
        listModelApp.clear();
        if (callListEntryArray == null) {
            listModelApp.endTransaction();
            return;
        }
        int n = callListEntryArray.length;
        if (listModelApp.getMaxRows() < n) {
            listModelApp.setMaxRows(n);
        }
        if (listModelApp2 != null) {
            listModelApp2.beginTransaction();
            listModelApp2.clear();
            listModelApp2.setMaxColumns(3);
            if (listModelApp2.getMaxRows() < n) {
                listModelApp2.setMaxRows(n);
            }
        }
        listModelApp.setMaxColumns(9);
        for (int i = 0; i < n; ++i) {
            CallListEntry callListEntry = callListEntryArray[i];
            String string = callListEntry.getNumber();
            if (bl && (string == null || string.length() == 0)) continue;
            String string2 = callListEntry.getName();
            String string3 = ADBPhoneUtils.getDisplayName(string2, string);
            IntegerListCell integerListCell = new IntegerListCell(callListEntry.getNumberType());
            TextListCell textListCell = new TextListCell(string3);
            TextListCell textListCell2 = new TextListCell(ADBPhoneUtils.encode(string));
            IntegerListCell integerListCell2 = new IntegerListCell(callListEntry.getStorageType());
            TextListCell textListCell3 = new TextListCell(callListEntry.hasValidTimeStamp() ? callListEntry.getDateStamp() : "");
            TextListCell textListCell4 = new TextListCell(callListEntry.hasValidTimeStamp() ? callListEntry.getTimeStamp() : "");
            IntegerListCell integerListCell3 = new IntegerListCell(string3.equals("") ? 1 : 0);
            IntegerListCell integerListCell4 = new IntegerListCell((int)callListEntry.getEntryID());
            IntegerListCell integerListCell5 = new IntegerListCell(ADBPhoneUtils.retrieveRecordSetColumn(string2, string));
            listModelApp.addRow(new ListCell[]{integerListCell, textListCell, textListCell3, textListCell4, integerListCell3, textListCell2, integerListCell2, integerListCell4, integerListCell5});
            if (listModelApp2 != null && string != null && !string.equals("")) {
                listModelApp2.addRow(new ListCell[]{integerListCell, textListCell, textListCell2});
            }
        }
        if (listModelApp2 != null) {
            listModelApp2.endTransaction();
        }
        listModelApp.endTransaction();
    }

    private static int retrieveRecordSetColumn(String string, String string2) {
        if (string == null || string.equals("")) {
            if (string2 == null || string2.equals("")) {
                return 2;
            }
            return 1;
        }
        return 0;
    }

    public static void fillCallStackLists(ListModelApp listModelApp, ListModelApp listModelApp2, CallListEntry[] callListEntryArray) {
        ADBPhoneUtils.fillCallStackLists(listModelApp, listModelApp2, callListEntryArray, false);
    }

    public static void fillCallStackList(ListModelApp listModelApp, CallListEntry[] callListEntryArray, boolean bl) {
        ADBPhoneUtils.fillCallStackLists(listModelApp, null, callListEntryArray, bl);
    }

    public static String encode(String string) {
        return string == null ? "" : string;
    }

    public static String getDisplayName(String string, String string2) {
        if (string == null || string.equals("")) {
            if (string2 == null || string2.equals("")) {
                return Framework.getHMIService().getText(37011);
            }
            return string2;
        }
        return string;
    }

    public static String getName(ListModelApp listModelApp, int n) {
        if (listModelApp == null) {
            System.err.println("ADBPhoneUtils#getName: No list given!");
            return "";
        }
        int n2 = listModelApp.getLength();
        if (n < 0 || n > n2) {
            System.err.println("ADBPhoneUtils#getName: Requesting row #" + n + " of " + n2 + "!");
            return "";
        }
        if (listModelApp.getMaxColumns() < 2) {
            System.err.println("ADBPhoneUtils#getName: Not enough columns!");
            return "";
        }
        ListCell listCell = listModelApp.getCell(n, 1);
        if (listCell == null || !(listCell instanceof TextListCell)) {
            System.err.println("ADBPhoneUtils#getName: Not a text list cell!");
            return "";
        }
        String string = ((TextListCell)listCell).getText();
        if (string == null) {
            string = "";
        }
        return string;
    }

    public static String getDate(ListModelApp listModelApp, int n) {
        if (listModelApp == null) {
            System.err.println("ADBPhoneUtils#getDate: No list given!");
            return "";
        }
        int n2 = listModelApp.getLength();
        if (n < 0 || n > n2) {
            System.err.println("ADBPhoneUtils#getDate: Requesting row #" + n + " of " + n2 + "!");
            return "";
        }
        if (listModelApp.getMaxColumns() < 3) {
            System.err.println("ADBPhoneUtils#getDate: Not enough columns!");
            return "";
        }
        ListCell listCell = listModelApp.getCell(n, 2);
        if (listCell == null || !(listCell instanceof TextListCell)) {
            System.err.println("ADBPhoneUtils#getDate: Not a text list cell!");
            return "";
        }
        String string = ((TextListCell)listCell).getText();
        if (string == null) {
            string = "";
        }
        return string;
    }

    public static String getTime(ListModelApp listModelApp, int n) {
        if (listModelApp == null) {
            System.err.println("ADBPhoneUtils#getTime: No list given!");
            return "";
        }
        int n2 = listModelApp.getLength();
        if (n < 0 || n > n2) {
            System.err.println("ADBPhoneUtils#getTime: Requesting row #" + n + " of " + n2 + "!");
            return "";
        }
        if (listModelApp.getMaxColumns() < 4) {
            System.err.println("ADBPhoneUtils#getTime: Not enough columns!");
            return "";
        }
        ListCell listCell = listModelApp.getCell(n, 3);
        if (listCell == null || !(listCell instanceof TextListCell)) {
            System.err.println("ADBPhoneUtils#getTime: Not a text list cell!");
            return "";
        }
        String string = ((TextListCell)listCell).getText();
        if (string == null) {
            string = "";
        }
        return string;
    }

    public static String getNumber(ListModelApp listModelApp, int n) {
        if (listModelApp == null) {
            System.err.println("ADBPhoneUtils#getNumber: No list given!");
            return "";
        }
        int n2 = listModelApp.getLength();
        if (n < 0 || n > n2) {
            System.err.println("ADBPhoneUtils#getNumber: Requesting row #" + n + " of " + n2 + "!");
            return "";
        }
        if (listModelApp.getMaxColumns() < 6) {
            System.err.println("ADBPhoneUtils#getNumber: Not enough columns!");
            return "";
        }
        ListCell listCell = listModelApp.getCell(n, 5);
        if (listCell == null || !(listCell instanceof TextListCell)) {
            System.err.println("ADBPhoneUtils#getNumber: Not a text list cell!");
            return "";
        }
        String string = ((TextListCell)listCell).getText();
        if (string == null) {
            string = "";
        }
        return string;
    }

    public static String getCombiNumber(ListModelApp listModelApp, int n) {
        if (listModelApp == null) {
            System.err.println("ADBPhoneUtils#getCombiNumber: No list given!");
            return "";
        }
        int n2 = listModelApp.getLength();
        if (n < 0 || n > n2) {
            System.err.println("ADBPhoneUtils#getCombiNumber: Requesting row #" + n + " of " + n2 + "!");
            return "";
        }
        if (listModelApp.getMaxColumns() < 3) {
            System.err.println("ADBPhoneUtils#getCombiNumber: Not enough columns!");
            return "";
        }
        ListCell listCell = listModelApp.getCell(n, 2);
        if (listCell == null || !(listCell instanceof TextListCell)) {
            System.err.println("ADBPhoneUtils#getCombiNumber: Not a text list cell!");
            return "";
        }
        String string = ((TextListCell)listCell).getText();
        if (string == null) {
            string = "";
        }
        return string;
    }

    public static int getNumberType(ListModelApp listModelApp, int n) {
        int n2 = 0;
        if (listModelApp == null) {
            System.err.println("ADBPhoneUtils#getNumberType: No list given!");
            return n2;
        }
        int n3 = listModelApp.getLength();
        if (n < 0 || n > n3) {
            System.err.println("ADBPhoneUtils#getNumberType: Requesting row #" + n + " of " + n3 + "!");
            return n2;
        }
        if (listModelApp.getMaxColumns() < 1) {
            System.err.println("ADBPhoneUtils#getNumberType: Not enough columns!");
            return n2;
        }
        ListCell listCell = listModelApp.getCell(n, 0);
        if (listCell == null || !(listCell instanceof IntegerListCell)) {
            System.err.println("ADBPhoneUtils#getNumberType: Not an integer list cell!");
            return n2;
        }
        return ((IntegerListCell)listCell).getValue();
    }

    public static int getStorageType(ListModelApp listModelApp, int n) {
        int n2 = 1;
        if (listModelApp == null) {
            System.err.println("ADBPhoneUtils#getStorageType: No list given!");
            return n2;
        }
        int n3 = listModelApp.getLength();
        if (n < 0 || n > n3) {
            System.err.println("ADBPhoneUtils#getStorageType: Requesting row #" + n + " of " + n3 + "!");
            return n2;
        }
        if (listModelApp.getMaxColumns() < 7) {
            System.err.println("ADBPhoneUtils#getStorageType: Not enough columns!");
            return n2;
        }
        ListCell listCell = listModelApp.getCell(n, 6);
        if (listCell == null || !(listCell instanceof IntegerListCell)) {
            System.err.println("ADBPhoneUtils#getStorageType: Not an integer list cell!");
            return n2;
        }
        return ((IntegerListCell)listCell).getValue();
    }

    public static int getID(ListModelApp listModelApp, int n) {
        if (listModelApp == null) {
            System.err.println("ADBPhoneUtils#getID: No list given!");
            return -1;
        }
        int n2 = listModelApp.getLength();
        if (n < 0 || n > n2) {
            System.err.println("ADBPhoneUtils#getID: Requesting row #" + n + " of " + n2 + "!");
            return -1;
        }
        if (listModelApp.getMaxColumns() < 8) {
            System.err.println("ADBPhoneUtils#getID: Not enough columns!");
            return -1;
        }
        ListCell listCell = listModelApp.getCell(n, 7);
        if (listCell == null || !(listCell instanceof IntegerListCell)) {
            System.err.println("ADBPhoneUtils#getID: Not an integer list cell!");
            return -1;
        }
        return ((IntegerListCell)listCell).getValue();
    }

    public static int getRecordSetColumnToolTip(ListModelApp listModelApp, int n) {
        if (listModelApp == null) {
            System.err.println("ADBPhoneUtils#getRecordSetColumnToolTip: No list given!");
            return -1;
        }
        int n2 = listModelApp.getLength();
        if (n < 0 || n > n2) {
            System.err.println("ADBPhoneUtils#getRecordSetColumnToolTip: Requesting row #" + n + " of " + n2 + "!");
            return -1;
        }
        if (listModelApp.getMaxColumns() < 9) {
            System.err.println("ADBPhoneUtils#getRecordSetColumnToolTip: Not enough columns!");
            return -1;
        }
        ListCell listCell = listModelApp.getCell(n, 8);
        if (listCell == null || !(listCell instanceof IntegerListCell)) {
            System.err.println("ADBPhoneUtils#getRecordSetColumnToolTip: Not an integer list cell!");
            return -1;
        }
        return ((IntegerListCell)listCell).getValue();
    }
}

