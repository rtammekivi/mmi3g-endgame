/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.phone.app.sds;

import de.audi.atip.log.LogChannel;
import de.audi.atip.sds.GCFList;
import de.audi.tghu.phone.app.common.PhoneUtils;
import de.audi.tghu.phone.app.sds.PhoneSequenceElement;
import java.util.ArrayList;

public class PhoneSequenceHandler {
    static final String SEQUENCE_DELIMITER = " ";
    static final int EDIT_PHONE_NUMBER = 0;
    static final int EDIT_PIN_CODE = 1;
    static final String EMPTY_LIST = "{ }";
    private LogChannel sds;
    private ArrayList numberSequence = new ArrayList();
    private ArrayList pinSequence = new ArrayList();

    PhoneSequenceHandler(LogChannel logChannel) {
        this.sds = logChannel;
        this.clearNumberSequence();
        this.clearPINSequence();
    }

    public void clearNumberSequence() {
        this.sds.log(10000000, 198148);
        this.numberSequence.clear();
    }

    public void clearPINSequence() {
        this.sds.log(10000000, 198149);
        this.pinSequence.clear();
    }

    void addToSequence(PhoneSequenceElement phoneSequenceElement, int n) {
        if (phoneSequenceElement == null) {
            this.sds.log(10000, 198150);
            return;
        }
        ArrayList arrayList = this.getSequence(n);
        if (arrayList == null) {
            this.sds.log(10000, 198151, (long)n);
            return;
        }
        this.sds.log(10000, 198152, (Object)phoneSequenceElement);
        arrayList.add(phoneSequenceElement);
    }

    String removeLastFromSequence(int n) {
        ArrayList arrayList = this.getSequence(n);
        if (arrayList == null) {
            return null;
        }
        return ((PhoneSequenceElement)arrayList.remove(arrayList.size() - 1)).getNumber();
    }

    void matchTextWithSequence(String string, int n) {
        this.sds.log(10000000, 198153, (Object)string, (long)n);
        switch (n) {
            case 0: {
                this.numberSequence = PhoneSequenceHandler.matchChangedText(string, this.numberSequence);
                this.sds.log(10000000, 198154, (Object)this.numberSequence);
                break;
            }
            case 1: {
                this.pinSequence = PhoneSequenceHandler.matchChangedText(string, this.pinSequence);
                this.sds.log(10000000, 198155, (Object)this.pinSequence);
                break;
            }
            default: {
                this.sds.log(10000, 198156, (long)n);
            }
        }
    }

    private static ArrayList matchChangedText(String string, ArrayList arrayList) {
        String string2 = PhoneUtils.remove(string, ' ');
        int n = string2.length();
        ArrayList arrayList2 = new ArrayList();
        if (n == 0) {
            return arrayList2;
        }
        String string3 = PhoneSequenceHandler.sequenceToString(arrayList);
        int n2 = string3.length();
        if (n == n2) {
            return arrayList;
        }
        int n3 = PhoneSequenceHandler.getDiffPos(string2, string3);
        if (n3 == n2) {
            return PhoneSequenceHandler.appendToSequence(arrayList, string2.substring(n3));
        }
        int n4 = 0;
        int n5 = 0;
        boolean bl = false;
        int n6 = arrayList.size();
        for (int i = 0; i < n6; ++i) {
            PhoneSequenceElement phoneSequenceElement = (PhoneSequenceElement)arrayList.get(i);
            if (bl) {
                arrayList2.add(phoneSequenceElement);
                continue;
            }
            String string4 = phoneSequenceElement.getNumber();
            int n7 = string4.length();
            if (n7 == 1 && n < n2) {
                bl = true;
                continue;
            }
            if ((n5 += n7) <= n3) {
                n4 = n5;
                arrayList2.add(phoneSequenceElement);
                continue;
            }
            bl = true;
            phoneSequenceElement.setNumber(string2.substring(n4, n5 + (n > n2 ? 1 : -1)));
            arrayList2.add(phoneSequenceElement);
        }
        return arrayList2;
    }

    private static ArrayList appendToSequence(ArrayList arrayList, String string) {
        ArrayList arrayList2 = new ArrayList(arrayList);
        if (arrayList2.isEmpty()) {
            arrayList2.add(new PhoneSequenceElement(string, true));
            return arrayList2;
        }
        PhoneSequenceElement phoneSequenceElement = (PhoneSequenceElement)arrayList2.get(arrayList2.size() - 1);
        if (phoneSequenceElement.isHaptical()) {
            String string2 = phoneSequenceElement.getNumber();
            phoneSequenceElement.setNumber(string2 + string);
            return arrayList2;
        }
        arrayList2.add(new PhoneSequenceElement(string, true));
        return arrayList2;
    }

    String sequenceToString(int n) {
        return PhoneSequenceHandler.sequenceToString(this.getSequence(n));
    }

    private static String sequenceToString(ArrayList arrayList) {
        int n = arrayList.size();
        StringBuffer stringBuffer = new StringBuffer();
        for (int i = 0; i < n; ++i) {
            stringBuffer.append(((PhoneSequenceElement)arrayList.get(i)).getNumber());
        }
        return stringBuffer.toString();
    }

    String sequenceToString(int n, String string) {
        return PhoneSequenceHandler.sequenceToString(this.getSequence(n), string);
    }

    private static String sequenceToString(ArrayList arrayList, String string) {
        int n;
        try {
            n = arrayList.size() - 1;
        }
        catch (NullPointerException nullPointerException) {
            System.err.println("PhoneSequenceHandler#sequenceToString: No sequence given!");
            return null;
        }
        if (n == -1) {
            return "";
        }
        StringBuffer stringBuffer = new StringBuffer();
        for (int i = 0; i < n; ++i) {
            PhoneSequenceElement phoneSequenceElement = (PhoneSequenceElement)arrayList.get(i);
            stringBuffer.append(phoneSequenceElement.getNumber());
        }
        PhoneSequenceElement phoneSequenceElement = (PhoneSequenceElement)arrayList.get(n);
        stringBuffer.append(n > 0 && !phoneSequenceElement.isHaptical() ? string : "").append(phoneSequenceElement.getNumber());
        return stringBuffer.toString();
    }

    private static int getDiffPos(String string, String string2) {
        int n = 0;
        try {
            n = Math.min(string.length(), string2.length());
        }
        catch (NullPointerException nullPointerException) {
            System.err.println("PhoneSequenceHandler#getDiffPos: No actual or no expected string given!");
            return n;
        }
        for (int i = 0; i < n; ++i) {
            if (string.charAt(i) != string2.charAt(i)) {
                return i;
            }
        }
        return n;
    }

    String phoneSequenceToGCFListStr(int n) {
        ArrayList arrayList = this.getSequence(n);
        int n2 = -1;
        try {
            n2 = arrayList.size() - 1;
        }
        catch (NullPointerException nullPointerException) {
            return EMPTY_LIST;
        }
        if (n2 == -1) {
            return EMPTY_LIST;
        }
        StringBuffer stringBuffer = new StringBuffer("{ ");
        for (int i = 0; i < n2; ++i) {
            stringBuffer.append("'").append(((PhoneSequenceElement)arrayList.get(i)).getNumber()).append("', ");
        }
        stringBuffer.append("'").append(((PhoneSequenceElement)arrayList.get(n2)).getNumber()).append("' }");
        return stringBuffer.toString();
    }

    private ArrayList getSequence(int n) {
        this.sds.log(10000000, 198157, (long)n);
        switch (n) {
            case 0: {
                this.sds.log(10000000, 198158);
                return this.numberSequence;
            }
            case 1: {
                this.sds.log(10000000, 198159);
                return this.pinSequence;
            }
        }
        this.sds.log(10000000, 198160, (long)n);
        return null;
    }

    boolean hasSequenceElements(int n) {
        ArrayList arrayList = this.getSequence(n);
        if (arrayList == null) {
            return false;
        }
        return !arrayList.isEmpty();
    }

    public static void main(String[] stringArray) {
        ArrayList arrayList = new ArrayList();
        arrayList.add(new PhoneSequenceElement("1", true));
        arrayList.add(new PhoneSequenceElement("45", false));
        arrayList.add(new PhoneSequenceElement("678", false));
        String string = "Old sequence: " + GCFList.arrayListToGCFListStr(arrayList);
        String string2 = "45678";
        String string3 = PhoneSequenceHandler.sequenceToString(arrayList);
        System.out.println("Expected: " + string3 + "\nActual:   " + string2);
        System.out.println("Differing position: " + PhoneSequenceHandler.getDiffPos(string3, PhoneUtils.remove(string2, ' ')));
        ArrayList arrayList2 = PhoneSequenceHandler.matchChangedText(string2, arrayList);
        System.out.println(string + "\nNew sequence: " + GCFList.arrayListToGCFListStr(arrayList2));
    }
}

