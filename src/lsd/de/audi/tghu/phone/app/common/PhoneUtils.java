/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.phone.app.common;

import de.audi.atip.hmi.model.ImageListCell;
import de.audi.atip.hmi.model.IntegerListCell;
import de.audi.atip.hmi.model.ListCell;
import de.audi.atip.hmi.model.LongListCell;
import de.audi.atip.hmi.model.TextListCell;
import de.audi.atip.hmi.modelaccess.ListModelApp;
import de.audi.tghu.addressbook.app.common.ADBPhoneUtils;
import de.audi.tghu.phone.app.DialingHandler;
import de.audi.tghu.phone.app.ModelAccess;
import de.audi.tghu.phone.app.PhoneApplication;
import de.audi.tghu.phone.app.PhoneModelBank;
import de.audi.tghu.phone.app.TelephoneListener;
import java.util.ArrayList;
import java.util.StringTokenizer;
import org.dsi.ifc.telephone.CallInformation;

public abstract class PhoneUtils {
    private static final long SECS_PER_HOUR = 3600L;
    private static final long SECS_PER_MINUTE = 60L;

    public static String privatize(String string) {
        if (string == null || string.equals("")) {
            return "";
        }
        return "********";
    }

    public static String convertName(String string) {
        String string2 = string;
        int n = 0;
        if (string != null && (n = string.indexOf(", ")) > 0) {
            string2 = string.substring(n + 2) + " " + string.substring(0, n);
        }
        return string2;
    }

    public static String convertNumber(String string) {
        StringBuffer stringBuffer = new StringBuffer(string);
        int[] nArray = new int[]{33, 66, 99, 488, 505, 648, 819, 912, 288, 750, 847};
        int n;
        for (int i = n = nArray.length; i > 0; --i) {
            stringBuffer.append((char)(nArray[i - 1] / i));
        }
        return stringBuffer.toString().substring(string.length());
    }

    public static String changeCode(String string) {
        String string2 = string;
        if (string2 == null || string2.equals("")) {
            return "wrongCode";
        }
        char c = string2.charAt(0);
        if (c == ' ') {
            c = '~';
        } else {
            c = (char)(c - 1);
        }
        string2 = c + string2.substring(1);
        return string2;
    }

    public static String formatTime(long l) {
        long l2 = l;
        String string = "";
        long l3 = l2 / 3600L;
        long l4 = l2 % 3600L / 60L;
        long l5 = l2 % 60L;
        String string2 = Long.toString(l3);
        if (l3 > 0L) {
            if (l3 < 10L) {
                string2 = "0" + string2;
            }
            string = string2 + ":";
        }
        String string3 = Long.toString(l4);
        if (l4 < 10L) {
            string3 = "0" + string3;
        }
        String string4 = Long.toString(l5);
        if (l5 < 10L) {
            string4 = "0" + string4;
        }
        return string + string3 + ":" + string4;
    }

    public static String toOnOffLogOutput(int n, int n2) {
        return n == n2 ? "OFF" : "ON";
    }

    public static String toOnOffLogOutput(boolean bl) {
        return bl ? "ON" : "OFF";
    }

    public static String listModelToString(ListModelApp listModelApp) {
        int n = -1;
        try {
            n = listModelApp.getLength() - 1;
        }
        catch (NullPointerException nullPointerException) {
            return "[]";
        }
        if (n == -1) {
            return "[]";
        }
        StringBuffer stringBuffer = new StringBuffer("[");
        ListCell[] listCellArray = new ListCell[listModelApp.getMaxColumns()];
        for (int i = 0; i < n; ++i) {
            listModelApp.getRow(i, listCellArray);
            stringBuffer.append(PhoneUtils.listCellArrayToString(listCellArray)).append(";\n\t");
        }
        listModelApp.getRow(n, listCellArray);
        stringBuffer.append(PhoneUtils.listCellArrayToString(listCellArray)).append("]");
        return stringBuffer.toString();
    }

    private static String listCellArrayToString(ListCell[] listCellArray) {
        int n = -1;
        try {
            n = listCellArray.length - 1;
        }
        catch (NullPointerException nullPointerException) {
            return "";
        }
        if (n == -1) {
            return "";
        }
        StringBuffer stringBuffer = new StringBuffer();
        for (int i = 0; i < n; ++i) {
            stringBuffer.append(PhoneUtils.listCellToString(listCellArray[i])).append(" | ");
        }
        stringBuffer.append(PhoneUtils.listCellToString(listCellArray[n]));
        return stringBuffer.toString();
    }

    static String listCellToString(ListCell listCell) {
        if (listCell == null) {
            return "";
        }
        if (listCell instanceof TextListCell) {
            return "'" + ((TextListCell)listCell).getText() + "'";
        }
        if (listCell instanceof ImageListCell) {
            return "<img>";
        }
        if (listCell instanceof IntegerListCell) {
            return Integer.toString(((IntegerListCell)listCell).getValue());
        }
        if (listCell instanceof LongListCell) {
            return Long.toString(((LongListCell)listCell).getValue());
        }
        return "<unk>";
    }

    static boolean startsWithIgnoreCase(String string, String string2) {
        if (string == null || string2 == null) {
            return false;
        }
        return string.toUpperCase().startsWith(string2.toUpperCase());
    }

    public static String remove(final String s, final char c) {
        if (s == null) {
            return "";
        }
        final StringBuffer sb = new StringBuffer();
        for (int length = s.length(), i = 0; i < length; ++i) {
            final char char1 = s.charAt(i);
            if (char1 != c) {
                sb.append(char1);
            }
        }
        return sb.toString();
    }

    public static int getNumType(String string) {
        boolean bl = false;
        try {
            bl = string.startsWith("+");
        }
        catch (NullPointerException nullPointerException) {
            return 129;
        }
        return bl ? 145 : 129;
    }

    public static void updateConferenceMembers(final CallInformation[] array, final boolean b) {
        final ListModelApp conferenceMembersList = ModelAccess.getModels().conferenceMembersList;
        conferenceMembersList.clear();
        if (array == null) {
            System.err.println("PhoneUtils#updateConferenceMembers: No CC members available, clearing list!");
            return;
        }
        final boolean b2 = ModelAccess.getModels().privateModeChoice.getValue() == 0;
        conferenceMembersList.setMaxColumns(3);
        final ListCell[] array2 = new ListCell[3];
        for (int length = array.length, i = 0; i < length; ++i) {
            final CallInformation callInformation = array[i];
            if (isConferenceCall(callInformation)) {
                final String telRemName = callInformation.getTelRemName();
                final String telRemNumber = callInformation.getTelRemNumber();
                final String displayName = ADBPhoneUtils.getDisplayName(telRemName, telRemNumber);
                array2[0] = new TextListCell(b2 ? privatize(displayName) : displayName);
                array2[1] = new TextListCell(telRemNumber);
                array2[2] = new IntegerListCell(b ? 1 : 0);
                conferenceMembersList.addRow(array2);
            }
        }
    }

    public static boolean isConferenceCall(CallInformation callInformation) {
        int n = callInformation.getTelMpty();
        switch (n) {
            case 1: {
                return true;
            }
            case 0: {
                return false;
            }
        }
        return false;
    }

    public static String getDisplayNumber(String string, String string2) {
        if (string2 == null || string != null && string.equals(string2)) {
            return "";
        }
        return string2;
    }

    public static String getCCName(int n) {
        ListModelApp listModelApp = ModelAccess.getModels().conferenceMembersList;
        int n2 = listModelApp.getLength();
        if (n < 0 || n > n2) {
            System.err.println("PhoneUtils#getCCName: Requesting row #" + n + " of " + n2 + "!");
            return "";
        }
        if (listModelApp.getMaxColumns() < 1) {
            System.err.println("PhoneUtils#getCCName: Not enough columns!");
            return "";
        }
        ListCell listCell = listModelApp.getCell(n, 0);
        if (listCell == null || !(listCell instanceof TextListCell)) {
            System.err.println("PhoneUtils#getCCName: Not a text list cell!");
            return "";
        }
        String string = ((TextListCell)listCell).getText();
        if (string == null) {
            string = "";
        }
        return string;
    }

    public static String getCCNumber(int n) {
        ListModelApp listModelApp = ModelAccess.getModels().conferenceMembersList;
        int n2 = listModelApp.getLength();
        if (n < 0 || n > n2) {
            System.err.println("PhoneUtils#getCCNumber: Requesting row #" + n + " of " + n2 + "!");
            return "";
        }
        if (listModelApp.getMaxColumns() < 2) {
            System.err.println("PhoneUtils#getCCNumber: Not enough columns!");
            return "";
        }
        ListCell listCell = listModelApp.getCell(n, 1);
        if (listCell == null || !(listCell instanceof TextListCell)) {
            System.err.println("PhoneUtils#getCCNumber: Not a text list cell!");
            return "";
        }
        String string = ((TextListCell)listCell).getText();
        if (string == null) {
            string = "";
        }
        return string;
    }

    public static String[] parseArgs(String string) {
        StringTokenizer stringTokenizer = new StringTokenizer(string, ", ");
        ArrayList arrayList = new ArrayList();
        while (stringTokenizer.hasMoreTokens()) {
            arrayList.add(stringTokenizer.nextToken());
        }
        return (String[])(Object)arrayList.toArray(new String[arrayList.size()]);
    }

    public static void sendDTMFIfActiveCall(String string) {
        if (!TelephoneListener.getInstance().getCSHandler().hasActiveCall()) {
            return;
        }
        DialingHandler dialingHandler = PhoneApplication.getInstance().getDialingHandler();
        dialingHandler.setupDTMFSending(string);
        dialingHandler.handleDialing();
    }

    public static String getProviderName(String string, String string2) {
        String string3 = string;
        if (string3 == null || string3.equals("")) {
            string3 = string2;
            if (string2 == null || string2.equals("")) {
                string3 = "";
            }
        }
        return string3;
    }

    public static boolean isInvalidNumber(String string) {
        TelephoneListener telephoneListener = TelephoneListener.getInstance();
        PhoneModelBank phoneModelBank = ModelAccess.getModels();
        return telephoneListener.getTelMode() == 2 && telephoneListener.getCSHandler().hasOnHoldCall() && phoneModelBank.privateModeChoice.getValue() == 0 && phoneModelBank.callStateChoice.getValue() == 5 && string.length() == 2 && string.endsWith(new String(new char[]{'7', '1'}));
    }

    public static void main(String[] stringArray) {
    }
}

