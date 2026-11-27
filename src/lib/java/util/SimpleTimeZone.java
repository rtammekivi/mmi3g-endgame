/*
 * Decompiled with CFR 0.152.
 */
package java.util;

import com.ibm.oti.util.Msg;
import java.io.IOException;
import java.io.ObjectInputStream;
import java.io.ObjectOutputStream;
import java.io.ObjectStreamField;
import java.util.Date;
import java.util.GregorianCalendar;
import java.util.TimeZone;

public class SimpleTimeZone
extends TimeZone {
    private static final long serialVersionUID = -403250971215465050L;
    private int rawOffset;
    private int startYear;
    private int startMonth;
    private int startDay;
    private int startDayOfWeek;
    private int startTime;
    private int endMonth;
    private int endDay;
    private int endDayOfWeek;
    private int endTime;
    private int startMode;
    private int endMode;
    private int startTimeMode;
    private int endTimeMode;
    private static final int DOM_MODE = 1;
    private static final int DOW_IN_MONTH_MODE = 2;
    private static final int DOW_GE_DOM_MODE = 3;
    private static final int DOW_LE_DOM_MODE = 4;
    static final int UTC_TIME = 2;
    static final int STANDARD_TIME = 1;
    static final int WALL_TIME = 0;
    private boolean useDaylight;
    private GregorianCalendar daylightSavings;
    private int dstSavings = 3600000;
    private static final ObjectStreamField[] serialPersistentFields;

    static {
        ObjectStreamField[] objectStreamFieldArray = new ObjectStreamField[18];
        objectStreamFieldArray[0] = new ObjectStreamField("dstSavings", Integer.TYPE);
        objectStreamFieldArray[1] = new ObjectStreamField("endDay", Integer.TYPE);
        objectStreamFieldArray[2] = new ObjectStreamField("endDayOfWeek", Integer.TYPE);
        objectStreamFieldArray[3] = new ObjectStreamField("endMode", Integer.TYPE);
        objectStreamFieldArray[4] = new ObjectStreamField("endMonth", Integer.TYPE);
        objectStreamFieldArray[5] = new ObjectStreamField("endTime", Integer.TYPE);
        objectStreamFieldArray[6] = new ObjectStreamField("endTimeMode", Integer.TYPE);
        Class clazz = byte[].class;
        objectStreamFieldArray[7] = new ObjectStreamField("monthLength", clazz);
        objectStreamFieldArray[8] = new ObjectStreamField("rawOffset", Integer.TYPE);
        objectStreamFieldArray[9] = new ObjectStreamField("serialVersionOnStream", Integer.TYPE);
        objectStreamFieldArray[10] = new ObjectStreamField("startDay", Integer.TYPE);
        objectStreamFieldArray[11] = new ObjectStreamField("startDayOfWeek", Integer.TYPE);
        objectStreamFieldArray[12] = new ObjectStreamField("startMode", Integer.TYPE);
        objectStreamFieldArray[13] = new ObjectStreamField("startMonth", Integer.TYPE);
        objectStreamFieldArray[14] = new ObjectStreamField("startTime", Integer.TYPE);
        objectStreamFieldArray[15] = new ObjectStreamField("startTimeMode", Integer.TYPE);
        objectStreamFieldArray[16] = new ObjectStreamField("startYear", Integer.TYPE);
        objectStreamFieldArray[17] = new ObjectStreamField("useDaylight", Boolean.TYPE);
        serialPersistentFields = objectStreamFieldArray;
    }

    public SimpleTimeZone(int n, String string) {
        this.setID(string);
        this.rawOffset = n;
    }

    public SimpleTimeZone(int n, String string, int n2, int n3, int n4, int n5, int n6, int n7, int n8, int n9) {
        this(n, string, n2, n3, n4, n5, n6, n7, n8, n9, 3600000);
    }

    public SimpleTimeZone(int n, String string, int n2, int n3, int n4, int n5, int n6, int n7, int n8, int n9, int n10) {
        this(n, string);
        if (n10 <= 0) {
            throw new IllegalArgumentException(Msg.getString("K00e9", n10));
        }
        this.dstSavings = n10;
        this.setStartRule(n2, n3, n4, n5);
        this.setEndRule(n6, n7, n8, n9);
    }

    SimpleTimeZone(int n, String string, int n2, int n3, int n4, int n5, int n6, int n7, int n8, int n9, int n10, int n11, int n12) {
        this(n, string);
        if (n12 <= 0) {
            throw new IllegalArgumentException(Msg.getString("K00e9", n12));
        }
        this.dstSavings = n12;
        this.setStartRule(n2, n3, n4, n5);
        this.setEndRule(n7, n8, n9, n10);
        if (n6 > 2 || n6 < 0) {
            throw new IllegalArgumentException(Msg.getString("K03c5", n6));
        }
        this.startTimeMode = n6;
        if (n11 > 2 || n11 < 0) {
            throw new IllegalArgumentException(Msg.getString("K03c5", n11));
        }
        this.endTimeMode = n11;
    }

    public Object clone() {
        SimpleTimeZone simpleTimeZone = (SimpleTimeZone)super.clone();
        if (this.daylightSavings != null) {
            simpleTimeZone.daylightSavings = (GregorianCalendar)this.daylightSavings.clone();
        }
        return simpleTimeZone;
    }

    public boolean equals(Object object) {
        if (!(object instanceof SimpleTimeZone)) {
            return false;
        }
        SimpleTimeZone simpleTimeZone = (SimpleTimeZone)object;
        return this.getID().equals(simpleTimeZone.getID()) && this.rawOffset == simpleTimeZone.rawOffset && this.useDaylight == simpleTimeZone.useDaylight && (!this.useDaylight || this.startYear == simpleTimeZone.startYear && this.startMonth == simpleTimeZone.startMonth && this.startDay == simpleTimeZone.startDay && this.startMode == simpleTimeZone.startMode && this.startDayOfWeek == simpleTimeZone.startDayOfWeek && this.startTime == simpleTimeZone.startTime && this.startTimeMode == simpleTimeZone.startTimeMode && this.endMonth == simpleTimeZone.endMonth && this.endDay == simpleTimeZone.endDay && this.endDayOfWeek == simpleTimeZone.endDayOfWeek && this.endTime == simpleTimeZone.endTime && this.endTimeMode == simpleTimeZone.endTimeMode && this.endMode == simpleTimeZone.endMode && this.dstSavings == simpleTimeZone.dstSavings);
    }

    public int getDSTSavings() {
        return this.dstSavings;
    }

    public int getOffset(int n, int n2, int n3, int n4, int n5, int n6) {
        int n7;
        int n8;
        if (n != 0 && n != 1) {
            throw new IllegalArgumentException(Msg.getString("K00ea", n));
        }
        this.checkRange(n3, n5, n6);
        if (n3 != 1 || n4 != 29 || !this.isLeapYear(n2)) {
            this.checkDay(n3, n4);
        }
        if ((n8 = n3 - 1) < 0) {
            n8 = 11;
        }
        if (!this.useDaylightTime() || n != 1 || n2 < this.startYear) {
            return this.rawOffset;
        }
        boolean bl = false;
        boolean bl2 = false;
        int n9 = 0;
        int n10 = this.mod7(n5 - n4);
        int n11 = this.startTime;
        if (this.startTimeMode == 2) {
            n11 += this.rawOffset;
        }
        int n12 = this.startMonth;
        int n13 = this.startMonth - 1;
        if (n13 < 0) {
            n13 = 11;
        }
        int n14 = GregorianCalendar.DaysInMonth[n13];
        if (n13 == 1 && this.isLeapYear(n2)) {
            ++n14;
        }
        if (n3 == this.startMonth || n11 < 0 && n3 == n13 && n4 == n14 || n11 >= 86400000 && n8 == this.startMonth && n4 == 1) {
            n7 = -1;
            switch (this.startMode) {
                case 1: {
                    n9 = this.startDay;
                    break;
                }
                case 2: {
                    if (this.startDay >= 0) {
                        n9 = this.mod7(this.startDayOfWeek - n10) + 1 + (this.startDay - 1) * 7;
                        break;
                    }
                    n7 = GregorianCalendar.DaysInMonth[this.startMonth];
                    if (this.startMonth == 1 && this.isLeapYear(n2)) {
                        ++n7;
                    }
                    n9 = n7 + 1 + this.mod7(this.startDayOfWeek - (n10 + n7)) + this.startDay * 7;
                    break;
                }
                case 3: {
                    n9 = this.startDay + this.mod7(this.startDayOfWeek - (n10 + this.startDay - 1));
                    break;
                }
                case 4: {
                    n9 = this.startDay + this.mod7(this.startDayOfWeek - (n10 + this.startDay - 1));
                    if (n9 == this.startDay) break;
                    n9 -= 7;
                }
            }
            if (n11 < 0) {
                n11 += 86400000;
                if (--n9 < 1) {
                    if (--n12 < 0) {
                        n12 = 11;
                    }
                    n9 = n14;
                }
            }
            if (n11 >= 86400000) {
                ++n9;
                n11 -= 86400000;
                if (n7 == -1) {
                    n7 = GregorianCalendar.DaysInMonth[this.startMonth];
                    if (this.startMonth == 1 && this.isLeapYear(n2)) {
                        ++n7;
                    }
                }
                if (n9 > n7) {
                    if (++n12 > 11) {
                        n12 = 0;
                    }
                    n9 = 1;
                }
            }
            if (n3 == n12 && (n4 > n9 || n4 == n9 && n6 >= n11)) {
                bl = true;
            }
        }
        n11 = this.endTime;
        if (this.endTimeMode == 0) {
            n11 -= this.dstSavings;
        } else if (this.endTimeMode == 2) {
            n11 += this.rawOffset;
        }
        n7 = this.endMonth;
        int n15 = this.endMonth - 1;
        if (n15 < 0) {
            n15 = 11;
        }
        int n16 = GregorianCalendar.DaysInMonth[n15];
        if (n15 == 1 && this.isLeapYear(n2)) {
            ++n16;
        }
        if (n3 == this.endMonth || n11 < 0 && n3 == n15 && n4 == n16 || n11 > 86400000 && n8 == this.endMonth && n4 == 1) {
            int n17 = -1;
            switch (this.endMode) {
                case 1: {
                    n9 = this.endDay;
                    break;
                }
                case 2: {
                    if (this.endDay >= 0) {
                        n9 = this.mod7(this.endDayOfWeek - n10) + 1 + (this.endDay - 1) * 7;
                        break;
                    }
                    n17 = GregorianCalendar.DaysInMonth[this.endMonth];
                    if (this.endMonth == 1 && this.isLeapYear(n2)) {
                        ++n17;
                    }
                    n9 = n17 + 1 + this.mod7(this.endDayOfWeek - (n10 + n17)) + this.endDay * 7;
                    break;
                }
                case 3: {
                    n9 = this.endDay + this.mod7(this.endDayOfWeek - (n10 + this.endDay - 1));
                    break;
                }
                case 4: {
                    n9 = this.endDay + this.mod7(this.endDayOfWeek - (n10 + this.endDay - 1));
                    if (n9 == this.endDay) break;
                    n9 -= 7;
                }
            }
            if (n11 < 0) {
                n11 += 86400000;
                if (--n9 < 1) {
                    if (--n7 < 0) {
                        n7 = 11;
                    }
                    n9 = n16;
                }
            }
            if (n11 >= 86400000) {
                ++n9;
                n11 -= 86400000;
                if (n17 == -1) {
                    n17 = GregorianCalendar.DaysInMonth[this.endMonth];
                    if (this.endMonth == 1 && this.isLeapYear(n2)) {
                        ++n17;
                    }
                }
                if (n9 > n17) {
                    if (++n7 > 11) {
                        n7 = 0;
                    }
                    n9 = 1;
                }
            }
            if (n3 == n7 && (n4 < n9 || n4 == n9 && n6 < n11)) {
                bl2 = true;
            }
        }
        if (n7 >= n12 ? !(!bl && n3 <= n12 || !bl2 && n3 >= n7) : !(!bl && n3 <= n12 && n3 > n7 || !bl2 && n3 >= n7 && n3 < n12)) {
            return this.rawOffset + this.dstSavings;
        }
        return this.rawOffset;
    }

    public int getRawOffset() {
        return this.rawOffset;
    }

    public synchronized int hashCode() {
        int n = this.getID().hashCode() + this.rawOffset;
        if (this.useDaylight) {
            n += this.startYear + this.startMonth + this.startDay + this.startDayOfWeek + this.startTime + this.startTimeMode + this.startMode + this.endMonth + this.endDay + this.endDayOfWeek + this.endTime + this.endTimeMode + this.endMode + this.dstSavings;
        }
        return n;
    }

    public boolean hasSameRules(TimeZone timeZone) {
        if (!(timeZone instanceof SimpleTimeZone)) {
            return false;
        }
        SimpleTimeZone simpleTimeZone = (SimpleTimeZone)timeZone;
        if (this.useDaylight != simpleTimeZone.useDaylight) {
            return false;
        }
        if (!this.useDaylight) {
            return this.rawOffset == simpleTimeZone.rawOffset;
        }
        return this.rawOffset == simpleTimeZone.rawOffset && this.dstSavings == simpleTimeZone.dstSavings && this.startYear == simpleTimeZone.startYear && this.startMonth == simpleTimeZone.startMonth && this.startDay == simpleTimeZone.startDay && this.startMode == simpleTimeZone.startMode && this.startDayOfWeek == simpleTimeZone.startDayOfWeek && this.startTime == simpleTimeZone.startTime && this.startTimeMode == simpleTimeZone.startTimeMode && this.endMonth == simpleTimeZone.endMonth && this.endDay == simpleTimeZone.endDay && this.endDayOfWeek == simpleTimeZone.endDayOfWeek && this.endTime == simpleTimeZone.endTime && this.endTimeMode == simpleTimeZone.endTimeMode && this.endMode == simpleTimeZone.endMode;
    }

    public boolean inDaylightTime(Date date) {
        long l = date.getTime();
        if (!this.useDaylightTime()) {
            return false;
        }
        if (this.daylightSavings == null) {
            this.daylightSavings = new GregorianCalendar(this);
        }
        return this.daylightSavings.getOffset(l + (long)this.rawOffset) != this.rawOffset;
    }

    private boolean isLeapYear(int n) {
        if (n > 1582) {
            return n % 4 == 0 && (n % 100 != 0 || n % 400 == 0);
        }
        return n % 4 == 0;
    }

    private int mod7(int n) {
        int n2 = n % 7;
        return n < 0 && n2 < 0 ? 7 + n2 : n2;
    }

    public void setDSTSavings(int n) {
        if (n <= 0) {
            throw new IllegalArgumentException();
        }
        this.dstSavings = n;
    }

    private void checkRange(int n, int n2, int n3) {
        if (n < 0 || n > 11) {
            throw new IllegalArgumentException(Msg.getString("K00e5", n));
        }
        if (n2 < 1 || n2 > 7) {
            throw new IllegalArgumentException(Msg.getString("K00e7", n2));
        }
        if (n3 < 0 || n3 >= 86400000) {
            throw new IllegalArgumentException(Msg.getString("K00e8", n3));
        }
    }

    private void checkDay(int n, int n2) {
        if (n2 <= 0 || n2 > GregorianCalendar.DaysInMonth[n]) {
            throw new IllegalArgumentException(Msg.getString("K00e6", n2));
        }
    }

    private void setEndMode() {
        if (this.endDayOfWeek == 0) {
            this.endMode = 1;
        } else if (this.endDayOfWeek < 0) {
            this.endDayOfWeek = -this.endDayOfWeek;
            if (this.endDay < 0) {
                this.endDay = -this.endDay;
                this.endMode = 4;
            } else {
                this.endMode = 3;
            }
        } else {
            this.endMode = 2;
        }
        boolean bl = this.useDaylight = this.startDay != 0 && this.endDay != 0;
        if (this.endDay != 0) {
            this.checkRange(this.endMonth, this.endMode == 1 ? 1 : this.endDayOfWeek, this.endTime);
            if (this.endMode != 2) {
                this.checkDay(this.endMonth, this.endDay);
            } else if (this.endDay < -5 || this.endDay > 5) {
                throw new IllegalArgumentException(Msg.getString("K00f8", this.endDay));
            }
        }
        if (this.endMode != 1) {
            --this.endDayOfWeek;
        }
    }

    public void setEndRule(int n, int n2, int n3) {
        this.endMonth = n;
        this.endDay = n2;
        this.endDayOfWeek = 0;
        this.endTime = n3;
        this.endTimeMode = 0;
        this.setEndMode();
    }

    public void setEndRule(int n, int n2, int n3, int n4) {
        this.endMonth = n;
        this.endDay = n2;
        this.endDayOfWeek = n3;
        this.endTime = n4;
        this.endTimeMode = 0;
        this.setEndMode();
    }

    public void setEndRule(int n, int n2, int n3, int n4, boolean bl) {
        this.endMonth = n;
        this.endDay = bl ? n2 : -n2;
        this.endDayOfWeek = -n3;
        this.endTime = n4;
        this.endTimeMode = 0;
        this.setEndMode();
    }

    public void setRawOffset(int n) {
        this.rawOffset = n;
    }

    private void setStartMode() {
        if (this.startDayOfWeek == 0) {
            this.startMode = 1;
        } else if (this.startDayOfWeek < 0) {
            this.startDayOfWeek = -this.startDayOfWeek;
            if (this.startDay < 0) {
                this.startDay = -this.startDay;
                this.startMode = 4;
            } else {
                this.startMode = 3;
            }
        } else {
            this.startMode = 2;
        }
        boolean bl = this.useDaylight = this.startDay != 0 && this.endDay != 0;
        if (this.startDay != 0) {
            this.checkRange(this.startMonth, this.startMode == 1 ? 1 : this.startDayOfWeek, this.startTime);
            if (this.startMode != 2) {
                this.checkDay(this.startMonth, this.startDay);
            } else if (this.startDay < -5 || this.startDay > 5) {
                throw new IllegalArgumentException(Msg.getString("K00f8", this.startDay));
            }
        }
        if (this.startMode != 1) {
            --this.startDayOfWeek;
        }
    }

    public void setStartRule(int n, int n2, int n3) {
        this.startMonth = n;
        this.startDay = n2;
        this.startDayOfWeek = 0;
        this.startTime = n3;
        this.startTimeMode = 0;
        this.setStartMode();
    }

    public void setStartRule(int n, int n2, int n3, int n4) {
        this.startMonth = n;
        this.startDay = n2;
        this.startDayOfWeek = n3;
        this.startTime = n4;
        this.startTimeMode = 0;
        this.setStartMode();
    }

    public void setStartRule(int n, int n2, int n3, int n4, boolean bl) {
        this.startMonth = n;
        this.startDay = bl ? n2 : -n2;
        this.startDayOfWeek = -n3;
        this.startTime = n4;
        this.startTimeMode = 0;
        this.setStartMode();
    }

    public void setStartYear(int n) {
        this.startYear = n;
        this.useDaylight = true;
    }

    public String toString() {
        return String.valueOf(this.getClass().getName()) + "[id=" + this.getID() + ",offset=" + this.rawOffset + ",dstSavings=" + this.dstSavings + ",useDaylight=" + this.useDaylight + ",startYear=" + this.startYear + ",startMode=" + this.startMode + ",startMonth=" + this.startMonth + ",startDay=" + this.startDay + ",startDayOfWeek=" + (this.useDaylight && this.startMode != 1 ? this.startDayOfWeek + 1 : 0) + ",startTime=" + this.startTime + ",startTimeMode=" + this.startTimeMode + ",endMode=" + this.endMode + ",endMonth=" + this.endMonth + ",endDay=" + this.endDay + ",endDayOfWeek=" + (this.useDaylight && this.endMode != 1 ? this.endDayOfWeek + 1 : 0) + ",endTime=" + this.endTime + ",endTimeMode=" + this.endTimeMode + "]";
    }

    public boolean useDaylightTime() {
        return this.useDaylight;
    }

    private void writeObject(ObjectOutputStream objectOutputStream) throws IOException {
        int n = this.endDay;
        int n2 = this.endDayOfWeek + 1;
        int n3 = this.startDay;
        int n4 = this.startDayOfWeek + 1;
        int n5 = this.endTime;
        int n6 = this.startTime;
        if (this.useDaylight) {
            if (this.endMode != 2) {
                n = this.endDay / 7 + 1;
                if (this.endMode == 1) {
                    n2 = 1;
                }
            }
            if (this.startMode != 2) {
                n3 = this.startDay / 7 + 1;
                if (this.startMode == 1) {
                    n4 = 1;
                }
            }
            if (this.endTimeMode == 1) {
                n5 += this.dstSavings;
            } else if (this.endTimeMode == 2) {
                n5 += this.rawOffset + this.dstSavings;
            }
            if (n5 < 0) {
                n5 += 86400000;
                --n2;
            } else if (n5 >= 86400000) {
                n5 -= 86400000;
                ++n2;
            }
            if (this.endTimeMode == 2) {
                n6 += this.rawOffset;
            }
            if (n6 < 0) {
                n6 += 86400000;
                --n4;
            } else if (n6 >= 86400000) {
                n6 -= 86400000;
                ++n4;
            }
        }
        ObjectOutputStream.PutField putField = objectOutputStream.putFields();
        putField.put("dstSavings", this.dstSavings);
        putField.put("endDay", n);
        putField.put("endDayOfWeek", (n2 + 6) % 7 + 1);
        putField.put("endMode", this.endMode);
        putField.put("endMonth", this.endMonth);
        putField.put("endTime", n5);
        putField.put("endTimeMode", this.endTimeMode);
        putField.put("monthLength", GregorianCalendar.DaysInMonth);
        putField.put("rawOffset", this.rawOffset);
        putField.put("serialVersionOnStream", 2);
        putField.put("startDay", n3);
        putField.put("startDayOfWeek", (n4 + 6) % 7 + 1);
        putField.put("startMode", this.startMode);
        putField.put("startMonth", this.startMonth);
        putField.put("startTime", n6);
        putField.put("startTimeMode", this.startTimeMode);
        putField.put("startYear", this.startYear);
        putField.put("useDaylight", this.useDaylight);
        objectOutputStream.writeFields();
        objectOutputStream.writeInt(6);
        byte[] byArray = new byte[]{(byte)this.startDay, (byte)(this.startMode == 1 ? 0 : this.startDayOfWeek + 1), (byte)this.endDay, (byte)(this.endMode == 1 ? 0 : this.endDayOfWeek + 1), (byte)this.startTimeMode, (byte)this.endTimeMode};
        objectOutputStream.write(byArray);
        objectOutputStream.writeObject(new int[]{this.startTime, this.endTime});
    }

    private void readObject(ObjectInputStream objectInputStream) throws IOException, ClassNotFoundException {
        ObjectInputStream.GetField getField = objectInputStream.readFields();
        int n = getField.get("serialVersionOnStream", 0);
        this.rawOffset = getField.get("rawOffset", 0);
        this.useDaylight = getField.get("useDaylight", false);
        if (this.useDaylight) {
            this.endMonth = getField.get("endMonth", 0);
            this.startMonth = getField.get("startMonth", 0);
            this.startYear = getField.get("startYear", 0);
            if (n < 2) {
                this.endTime = getField.get("endTime", 0);
                this.startTime = getField.get("startTime", 0);
            }
        }
        if (n == 0) {
            if (this.useDaylight) {
                this.endMode = 2;
                this.startMode = 2;
                this.endDay = getField.get("endDay", 0);
                this.endDayOfWeek = getField.get("endDayOfWeek", 0) - 1;
                this.startDay = getField.get("startDay", 0);
                this.startDayOfWeek = getField.get("startDayOfWeek", 0) - 1;
            }
        } else {
            this.dstSavings = getField.get("dstSavings", 0);
            if (this.useDaylight) {
                this.endMode = getField.get("endMode", 0);
                this.startMode = getField.get("startMode", 0);
                if (n > 1) {
                    this.startTimeMode = getField.get("startTimeMode", 0);
                    this.endTimeMode = getField.get("endTimeMode", 0);
                }
                int n2 = objectInputStream.readInt();
                byte[] byArray = new byte[n2];
                objectInputStream.readFully(byArray);
                if (n2 >= 4) {
                    this.startDay = byArray[0];
                    this.startDayOfWeek = byArray[1];
                    if (this.startMode != 1) {
                        --this.startDayOfWeek;
                    }
                    this.endDay = byArray[2];
                    this.endDayOfWeek = byArray[3];
                    if (this.endMode != 1) {
                        --this.endDayOfWeek;
                    }
                }
                if (n > 1) {
                    int[] nArray = (int[])objectInputStream.readObject();
                    this.startTime = nArray[0];
                    this.endTime = nArray[1];
                }
            }
        }
    }
}

