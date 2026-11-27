/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.phone.app;

import de.audi.atip.base.Framework;
import de.audi.atip.hmi.model.ListRow;
import de.audi.atip.hmi.model.TooltipListener;
import de.audi.atip.hmi.modelaccess.ListModelApp;
import de.audi.atip.hmi.modelaccess.TooltipModelApp;
import de.audi.atip.interapp.CallListEntry;
import de.audi.atip.log.LogChannel;
import de.audi.atip.sds.GCFList;
import de.audi.tghu.addressbook.app.common.ADBPhoneUtils;
import de.audi.tghu.addressbook.app.common.ADBUtils;
import de.audi.tghu.phone.app.CallRelatedListener;
import de.audi.tghu.phone.app.CallStackTooltipListRow;
import de.audi.tghu.phone.app.ModelAccess;
import de.audi.tghu.phone.app.PhoneModelBank;
import de.audi.tghu.phone.app.SetupListener;
import de.audi.tghu.phone.app.TelephoneListener;
import de.audi.tghu.phone.app.adb.AddressBookHandler;
import java.util.Comparator;
import org.dsi.ifc.calllists.DSICallListsListener;
import org.dsi.ifc.calllists.ListEntry;
import de.audi.atip.hmi.app.AppPhoneTextConstants;
import de.audi.tghu.tuner.ifc.ISimpleTuner;

public class CallListListener
implements DSICallListsListener,
TooltipListener {
    private static CallListListener instance = null;
    private LogChannel list;
    boolean meDataValid = false;
    private CallListEntry[] lc = new CallListEntry[0];
    private CallListEntry[] mc = new CallListEntry[0];
    private CallListEntry[] rc = new CallListEntry[0];
    private ListEntry[] lcHU;
    private ListEntry[] lcME;
    private ListEntry[] rcME;
    private int[] callListHULen = new int[3];
    private int callStackScreenType = -1;

    static CallListListener getInstance(LogChannel logChannel) {
        if (instance == null) {
            instance = new CallListListener(logChannel);
        }
        return instance;
    }

    public static CallListListener getInstance() {
        return instance;
    }

    private CallListListener(LogChannel logChannel) {
        this.list = logChannel;
        this.initModels();
        this.initListeners();
        this.callStackScreenType = -1;
        this.list.log(10000000, 197613);
    }

    private void initModels() {
        PhoneModelBank phoneModelBank = ModelAccess.getModels();
        phoneModelBank.callsLastDialedTooltip.setMaxRows(2);
        phoneModelBank.callsLastDialedTooltip.setMaxColumns(6);
        phoneModelBank.callsMissedTooltip.setMaxRows(2);
        phoneModelBank.callsMissedTooltip.setMaxColumns(6);
        phoneModelBank.callsReceivedTooltip.setMaxRows(2);
        phoneModelBank.callsReceivedTooltip.setMaxColumns(6);
    }

    private void initListeners() {
        PhoneModelBank phoneModelBank = ModelAccess.getModels();
        phoneModelBank.callsLastDialedTooltip.setListener(this);
        phoneModelBank.callsMissedTooltip.setListener(this);
        phoneModelBank.callsReceivedTooltip.setListener(this);
    }

    void stop() {
        this.list = null;
        instance = null;
    }

    public void updateMEDataValidity(int n, int n2) {
        if (n2 != 1) {
            this.list.log(10000000, 197614, (long)n2);
            return;
        }
        switch (n) {
            case 0: {
                this.meDataValid = true;
                break;
            }
            case 1: {
                this.meDataValid = false;
                break;
            }
            default: {
                this.list.log(10000, 197615, (long)n);
                this.meDataValid = false;
            }
        }
        this.list.log(10000000, 197616, this.meDataValid);
    }

    private void setupCallList(final ListEntry[] array, final int n, final int n2) {
        this.list.log(10000000, 197617, GCFList.arrayToString(array, true), new Integer(n), new Integer(n2));
        if (array == null) {
            this.list.log(10000, 197618);
            return;
        }
        final int length = array.length;
        CallListEntry[] array2 = new CallListEntry[length];
        for (int i = 0; i < length; ++i) {
            final ListEntry listEntry = array[i];
            array2[i] = new CallListEntry(listEntry.getClEntryID(), listEntry.getClNumber(), listEntry.getClName(), this.getStorageType(n), ADBUtils.getIconTypeForPhoneNumber((int)listEntry.getClEntryType()), listEntry.getClYear(), listEntry.getClMonth(), listEntry.getClDay(), listEntry.getClHour(), listEntry.getClMinute(), listEntry.getClSecond());
        }
        array2 = this.insertCallList(array2, n, n2);
        this.list.log(10000000, 197619, GCFList.arrayToString(array2, true));
        final ListModelApp callStackListModel = getCallStackListModel(n2);
        final ListModelApp combiListModel = getCombiListModel(n2);
        this.resetSelectedPos(callStackListModel, combiListModel, n2, array2);
        ADBPhoneUtils.fillCallStackLists(callStackListModel, combiListModel, array2);
        AddressBookHandler.getInstance().updateCallListStatus();
    }

    private void resetSelectedPos(ListModelApp listModelApp, ListModelApp listModelApp2, int n, CallListEntry[] callListEntryArray) {
        this.list.log(10000000, 197620, (long)n);
        if (this.callStackScreenType != n) {
            this.list.log(10000000, "resetSelectedPos: callStackScreenType=%1 != csScreenType=%2 => no resetting!", (long)this.callStackScreenType, (long)n);
            return;
        }
        int n2 = this.getIndexToSelect(n, callListEntryArray);
        if (n2 == -1) {
            this.list.log(10000000, 197622);
            n2 = CallRelatedListener.getInstance().getFocusedCSIndex(n);
        }
        this.list.log(10000000, 197623, (long)n2);
        listModelApp.setSelected(n2);
        listModelApp2.setSelected(n2);
    }

    void resetAllCursorPos() {
        this.list.log(10000000, 197624);
        PhoneModelBank phoneModelBank = ModelAccess.getModels();
        phoneModelBank.callsLastDialedList.setSelected(0);
        phoneModelBank.callsMissedList.setSelected(0);
        phoneModelBank.callsReceivedList.setSelected(0);
        phoneModelBank.telCombiDialedList.setSelected(0);
        phoneModelBank.telCombiMissedList.setSelected(0);
        phoneModelBank.telCombiReceivedList.setSelected(0);
    }

    private int getIndexToSelect(int n, CallListEntry[] callListEntryArray) {
        CallRelatedListener callRelatedListener = CallRelatedListener.getInstance();
        String string = callRelatedListener.getFocusedCSName(n);
        String string2 = callRelatedListener.getFocusedCSNumber(n);
        int n3 = callRelatedListener.getFocusedCSType(n);
        int n4 = callListEntryArray.length;
        int n2;
        for (n2 = 0; n2 < n4; ++n2) {
            if (!(string == null || !string.equals(callListEntryArray[n2].getName()) || string2 == null || !string2.equals(callListEntryArray[n2].getNumber()) || n3 != callListEntryArray[n2].getNumberType())) {
                this.list.log(10000000, 197625, (long)n2, callListEntryArray[n2].getEntryID());
                return n2;
            }
        }
        this.list.log(10000000, 197626);
        for (n2 = 0; n2 < n4; ++n2) {
            String string3 = callListEntryArray[n2].getName();
            if (!(string != null && !string.equals("") && string3 != null && !string3.equals("") || string2 == null || !string2.equals(callListEntryArray[n2].getNumber()))) {
                this.list.log(10000000, 197627, (long)n2, callListEntryArray[n2].getEntryID());
                return n2;
            }
        }
        this.list.log(10000000, 197628, (long)callRelatedListener.getFocusedCSID(n));
        return -1;
    }

    private int getStorageType(int n) {
        switch (n) {
            case 1: {
                return 1;
            }
            case 0: {
                return 0;
            }
        }
        this.list.log(100000, 197629, (long)n);
        return 1;
    }

    private CallListEntry[] assignCallList(CallListEntry[] callListEntryArray, int n) {
        this.list.log(10000000, 197630, (Object)GCFList.arrayToString(callListEntryArray, true));
        switch (n) {
            case 0: {
                this.list.log(10000000, 197631);
                this.lc = callListEntryArray;
                return this.lc;
            }
            case 1: {
                this.list.log(10000000, 197632);
                this.mc = callListEntryArray;
                return this.mc;
            }
            case 2: {
                this.list.log(10000000, 197633);
                this.rc = callListEntryArray;
                return this.rc;
            }
        }
        this.list.log(10000, 197634, (long)n);
        return callListEntryArray;
    }

    private CallListEntry[] insertCallList(CallListEntry[] callListEntryArr, int i, int i2) {
        CallListEntry[] callList;
        this.list.log(10000000, 197635, GCFList.arrayToString(callListEntryArr, true));
        callList = getCallList(i2);
        if (callList == null) {
            this.list.log(10000, 197636, i2);
            return callListEntryArr;
        }
        this.list.log(10000000, 197637, GCFList.arrayToString(callList, true));
        int callListHULen = getCallListHULen(i2);
        int length = callList.length;
        int length2 = callListEntryArr.length;
        CallListEntry[] callListEntryArr2;
        switch (i) {
            case 1:
                callListEntryArr2 = new CallListEntry[(length2 + length) - callListHULen];
                System.arraycopy((Object) callListEntryArr, 0, (Object) callListEntryArr2, 0, length2);
                System.arraycopy((Object) callList, callListHULen, (Object) callListEntryArr2, length2, length - callListHULen);
                this.callListHULen[getCallListHUPos(i2)] = length2;
                break;
            case 0:
                callListEntryArr2 = new CallListEntry[length2 + callListHULen];
                System.arraycopy((Object) callList, 0, (Object) callListEntryArr2, 0, callListHULen);
                System.arraycopy((Object) callListEntryArr, 0, (Object) callListEntryArr2, callListHULen, length2);
                break;
            default:
                this.list.log(10000, 197638, i);
                return callListEntryArr;
        }
        this.list.log(10000000, 197639, GCFList.arrayToString(callListEntryArr2, true));
        return assignCallList(callListEntryArr2, i2);
    }

    public void updateLastDialedNumbersHU(ListEntry[] listEntryArray, int n) {
        if (n != 1) {
            this.list.log(10000000, 197640, (long)n);
            return;
        }
        this.list.log(10000000, 197641, (Object)GCFList.arrayToString(listEntryArray, true));
        if (listEntryArray == null || listEntryArray.length == 0) {
            this.list.log(10000000, 197642);
            ModelAccess.setLastDialedDeletableModel(0);
        } else {
            this.list.log(10000000, 197643);
            ModelAccess.setLastDialedDeletableModel(1);
        }
        this.lcHU = listEntryArray;
        this.setupCallList(listEntryArray, 1, 0);
    }

    public void updateLastDialedNumbersME(ListEntry[] listEntryArray, int n) {
        if (n != 1) {
            this.list.log(10000000, 197644, (long)n);
            return;
        }
        if (!this.meDataValid) {
            this.list.log(10000000, 197645);
            return;
        }
        this.list.log(10000000, 197646, (Object)GCFList.arrayToString(listEntryArray, true));
        this.lcME = listEntryArray;
        this.setupCallList(listEntryArray, 0, 0);
    }

    public void updateLastAnsweredNumbersHU(ListEntry[] listEntryArray, int n) {
        if (n != 1) {
            this.list.log(10000000, 197647, (long)n);
            return;
        }
        this.list.log(10000000, 197648, (Object)GCFList.arrayToString(listEntryArray, true));
        if (listEntryArray == null || listEntryArray.length == 0) {
            this.list.log(10000000, 197649);
            ModelAccess.setReceivedDeletableModel(0);
        } else {
            this.list.log(10000000, 197650);
            ModelAccess.setReceivedDeletableModel(1);
        }
        this.setupCallList(listEntryArray, 1, 2);
    }

    public void updateLastAnsweredNumbersME(ListEntry[] listEntryArray, int n) {
        if (n != 1) {
            this.list.log(10000000, 197651, (long)n);
            return;
        }
        if (!this.meDataValid) {
            this.list.log(10000000, 197652);
            return;
        }
        this.list.log(10000000, 197653, (Object)GCFList.arrayToString(listEntryArray, true));
        this.rcME = listEntryArray;
        this.setupCallList(listEntryArray, 0, 2);
    }

    public void updateMissedNumbersHU(ListEntry[] listEntryArray, int n) {
        if (n != 1) {
            this.list.log(10000000, 197654, (long)n);
            return;
        }
        this.list.log(10000000, 197655, (Object)GCFList.arrayToString(listEntryArray, true));
        if (listEntryArray == null || listEntryArray.length == 0) {
            this.list.log(10000000, 197656);
            ModelAccess.setMissedDeletableModel(0);
        } else {
            this.list.log(10000000, 197657);
            ModelAccess.setMissedDeletableModel(1);
        }
        this.setupCallList(listEntryArray, 1, 1);
    }

    public void updateMissedNumbersME(ListEntry[] listEntryArray, int n) {
        if (n != 1) {
            this.list.log(10000000, 197658, (long)n);
            return;
        }
        if (!this.meDataValid) {
            this.list.log(10000000, 197659);
            return;
        }
        this.list.log(10000000, 197660, (Object)GCFList.arrayToString(listEntryArray, true));
        this.setupCallList(listEntryArray, 0, 1);
    }

    public void updateMissedCallIndicator(int n, int n2) {
        this.list.log(10000000, 197661, (long)n);
        if (n2 != 1) {
            this.list.log(10000000, 197662, (long)n2);
            return;
        }
        int n3 = 0;
        switch (n) {
            case 0: {
                if (TelephoneListener.getInstance().getTelMode() != 3) {
                    n3 = 1;
                    break;
                }
                this.list.log(10000000, 197663);
                break;
            }
            case 1: {
                n3 = 0;
                break;
            }
            default: {
                this.list.log(10000, 197664, (long)n);
            }
        }
        ModelAccess.setMissedCallModel(n3);
    }

    public void updateIsReverted(boolean bl, int n) {
        this.list.log(10000000, 197665, bl);
        if (n != 1) {
            this.list.log(10000000, 197666, (long)n);
            return;
        }
        SetupListener.getInstance().setCallStackSortFlag(bl ? 1 : 0);
    }

    public void asyncException(int n, String string, int n2) {
        this.list.log(10000, 197667, (Object)string, (long)n, (long)n2);
    }

    private static ListModelApp getCallStackListModel(int n) {
        PhoneModelBank phoneModelBank = ModelAccess.getModels();
        switch (n) {
            case 0: {
                return phoneModelBank.callsLastDialedList;
            }
            case 1: {
                return phoneModelBank.callsMissedList;
            }
            case 2: {
                return phoneModelBank.callsReceivedList;
            }
        }
        return null;
    }

    public ListModelApp getCallStackListModel() {
        return CallListListener.getCallStackListModel(this.callStackScreenType);
    }

    static ListModelApp getCombiListModel(int n) {
        PhoneModelBank phoneModelBank = ModelAccess.getModels();
        switch (n) {
            case 0: {
                return phoneModelBank.telCombiDialedList;
            }
            case 1: {
                return phoneModelBank.telCombiMissedList;
            }
            case 2: {
                return phoneModelBank.telCombiReceivedList;
            }
        }
        return null;
    }

    private CallListEntry[] getCallList(int n) {
        this.list.log(10000000, 197668, (long)n);
        switch (n) {
            case 0: {
                this.list.log(10000000, 197669);
                return this.lc;
            }
            case 1: {
                this.list.log(10000000, 197670);
                return this.mc;
            }
            case 2: {
                this.list.log(10000000, 197671);
                return this.rc;
            }
        }
        this.list.log(10000, 197672, (long)n);
        return null;
    }

    public CallListEntry[] getCallList() {
        return this.getCallList(this.callStackScreenType);
    }

    private int getCallListHULen(int n) {
        this.list.log(10000000, 197673, (long)n);
        int n2 = 0;
        switch (n) {
            case 0: {
                n2 = this.callListHULen[0];
                this.list.log(10000000, 197674, (long)n2);
                break;
            }
            case 1: {
                n2 = this.callListHULen[1];
                this.list.log(10000000, 197675, (long)n2);
                break;
            }
            case 2: {
                n2 = this.callListHULen[2];
                this.list.log(10000000, 197676, (long)n2);
                break;
            }
            default: {
                this.list.log(10000, 197677, (long)n);
            }
        }
        return n2;
    }

    private int getCallListHUPos(int n) {
        this.list.log(10000000, 197678, (long)n);
        int n2 = 0;
        switch (n) {
            case 0: {
                n2 = 0;
                this.list.log(10000000, 197679, (long)n2);
                break;
            }
            case 1: {
                n2 = 1;
                this.list.log(10000000, 197680, (long)n2);
                break;
            }
            case 2: {
                n2 = 2;
                this.list.log(10000000, 197681, (long)n2);
                break;
            }
            default: {
                this.list.log(10000, 197682, (long)n, 0L);
            }
        }
        return n2;
    }

    public void tooltipDataRequested(int n, int n2, int n3, boolean bl) {
        this.list.log(10000000, 197683, (long)n, (long)n2);
        this.list.log(10000000, 197684, bl, (long)n3);
        this.fillTooltipList((ListModelApp)((Object)ModelAccess.getModel(n2)), (TooltipModelApp)((Object)ModelAccess.getModel(n)), n3, bl);
    }

    public void tooltipDataRequested(int n, int n2, ListRow listRow, boolean bl) {
        this.list.log(10000000, 197685, (Object)listRow, (long)n, (long)n2);
    }

    public void tooltipVisible(int n, int n2) {
        this.list.log(10000000, 197686, (long)n, (long)n2);
    }

    public void tooltipHidden(int n, int n2) {
        this.list.log(10000000, 197687, (long)n, (long)n2);
    }

    private void fillTooltipList(ListModelApp listModelApp, TooltipModelApp tooltipModelApp, int n, boolean bl) {
        if (tooltipModelApp == null || listModelApp == null) {
            this.list.log(10000, 197688, (Object)tooltipModelApp, (Object)listModelApp);
            return;
        }
        String string = ADBPhoneUtils.getName(listModelApp, n);
        String string2 = ADBPhoneUtils.getNumber(listModelApp, n);
        String string3 = ADBPhoneUtils.getDate(listModelApp, n);
        String string4 = ADBPhoneUtils.getTime(listModelApp, n);
        CallListEntry callListEntry = CallListListener.findEntry(this.getCallList(), ADBPhoneUtils.getID(listModelApp, n));
        try {
            string3 = callListEntry.getDateStamp();
            string4 = callListEntry.getTimeStamp();
        }
        catch (NullPointerException nullPointerException) {
            this.list.log(100000, "fillTooltipList: No callListEntry found for dynamic data, using static values!");
        }
        String string5 = this.combineTooltipData(string, string2, string3, string4, bl);
        if (string5 == null) {
            this.list.log(10000000, 197689);
            return;
        }
        int n2 = 0;
        int n3 = ADBPhoneUtils.getNumberType(listModelApp, n);
        this.list.log(10000000, 197690, (Object)string5, (long)n2);
        tooltipModelApp.setData(new ListRow[]{new CallStackTooltipListRow(string5, "", "", "", n2, n3)});
    }

    private static CallListEntry findEntry(final CallListEntry[] array, final int n) {
        if (array == null) {
            return null;
        }
        for (int length = array.length, i = 0; i < length; ++i) {
            final CallListEntry callListEntry = array[i];
            if (callListEntry.getEntryID() == n) {
                return callListEntry;
            }
        }
        return null;
    }

    private String combineTooltipData(final String s, final String s2, final String s3, final String s4, final boolean b) {
        final boolean b2 = s != null && !s.equals(s2);
        final boolean b3 = s4 != null && !s4.equals("");
        if (!b2 && !b3 && !b) {
            this.list.log(100000, 197691);
            return null;
        }
        final boolean b4 = s != null && !s.equals(Framework.getHMIService().getText(37011));
        final String string = "\n" + s3 + " " + s4;
        if (b2 && b4 && b3) {
            this.list.log(10000000, 197692);
            return s + ", " + s2 + string;
        }
        if (b2 && b4) {
            this.list.log(10000000, 197693);
            return s + ", " + s2;
        }
        if (b2 && b3) {
            this.list.log(10000000, 197694);
            return s + string;
        }
        if (b4 && b3) {
            this.list.log(10000000, 197695);
            return s2 + string;
        }
        if (b) {
            this.list.log(10000000, 197696);
            return s;
        }
        this.list.log(100000, 197697);
        return null;
    }

    public static String getDescr(int n) {
        switch (n) {
            case -1: {
                return "no";
            }
            case 0: {
                return "last dialed";
            }
            case 1: {
                return "missed";
            }
            case 2: {
                return "received";
            }
        }
        System.err.println("getDescr: Unhandled screenID " + n + "!");
        return "no";
    }

    public int getCallStackType() {
        switch (this.callStackScreenType) {
            case 0: {
                return 0;
            }
            case 1: {
                return 2;
            }
            case 2: {
                return 1;
            }
        }
        this.list.log(10000, 197698, (long)this.callStackScreenType);
        return -1;
    }

    public CallListEntry[] getLastDialedNumbers() {
        return this.lc;
    }

    public CallListEntry[] getMissedNumbers() {
        return this.mc;
    }

    public CallListEntry[] getReceivedNumbers() {
        return this.rc;
    }

    public int getCallStackScreenType() {
        return this.callStackScreenType;
    }

    public void setCallStackScreenType(int n) {
        this.list.log(10000000, 197699, (Object)CallListListener.getDescr(n), (long)n);
        this.callStackScreenType = n;
    }

    ListEntry[] getLcHU() {
        return this.lcHU;
    }

    ListEntry[] getLcME() {
        return this.lcME;
    }

    ListEntry[] getRcME() {
        return this.rcME;
    }

    protected class CallListListenerComparator
    implements Comparator {
        protected CallListListenerComparator() {
        }

        public int compare(Object object, Object object2) {
            CallListEntry callListEntry = (CallListEntry)object;
            CallListEntry callListEntry2 = (CallListEntry)object2;
            String string = callListEntry.getName();
            String string2 = callListEntry2.getName();
            return string.compareToIgnoreCase(string2);
        }
    }
}

