/*
 * Decompiled with CFR 0.152.
 */
package java.util;

import com.ibm.oti.util.ExtendedResourceBundle;
import java.io.IOException;
import java.io.ObjectInputStream;
import java.io.ObjectOutputStream;
import java.io.ObjectStreamField;
import java.io.Serializable;
import java.util.Date;
import java.util.GregorianCalendar;
import java.util.Locale;
import java.util.TimeZone;

public abstract class Calendar
implements Serializable,
Cloneable {
    private static final long serialVersionUID = -1807547505821590642L;
    protected boolean areFieldsSet = false;
    protected int[] fields = new int[17];
    protected boolean[] isSet = new boolean[17];
    protected boolean isTimeSet = false;
    protected long time;
    transient int lastTimeFieldSet;
    transient int lastDateFieldSet;
    private boolean lenient;
    private int firstDayOfWeek;
    private int minimalDaysInFirstWeek;
    private TimeZone zone;
    public static final int JANUARY = 0;
    public static final int FEBRUARY = 1;
    public static final int MARCH = 2;
    public static final int APRIL = 3;
    public static final int MAY = 4;
    public static final int JUNE = 5;
    public static final int JULY = 6;
    public static final int AUGUST = 7;
    public static final int SEPTEMBER = 8;
    public static final int OCTOBER = 9;
    public static final int NOVEMBER = 10;
    public static final int DECEMBER = 11;
    public static final int UNDECIMBER = 12;
    public static final int SUNDAY = 1;
    public static final int MONDAY = 2;
    public static final int TUESDAY = 3;
    public static final int WEDNESDAY = 4;
    public static final int THURSDAY = 5;
    public static final int FRIDAY = 6;
    public static final int SATURDAY = 7;
    public static final int ERA = 0;
    public static final int YEAR = 1;
    public static final int MONTH = 2;
    public static final int WEEK_OF_YEAR = 3;
    public static final int WEEK_OF_MONTH = 4;
    public static final int DATE = 5;
    public static final int DAY_OF_MONTH = 5;
    public static final int DAY_OF_YEAR = 6;
    public static final int DAY_OF_WEEK = 7;
    public static final int DAY_OF_WEEK_IN_MONTH = 8;
    public static final int AM_PM = 9;
    public static final int HOUR = 10;
    public static final int HOUR_OF_DAY = 11;
    public static final int MINUTE = 12;
    public static final int SECOND = 13;
    public static final int MILLISECOND = 14;
    public static final int ZONE_OFFSET = 15;
    public static final int DST_OFFSET = 16;
    public static final int FIELD_COUNT = 17;
    public static final int AM = 0;
    public static final int PM = 1;
    private static String[] fieldNames = new String[]{"ERA=", "YEAR=", "MONTH=", "WEEK_OF_YEAR=", "WEEK_OF_MONTH=", "DAY_OF_MONTH=", "DAY_OF_YEAR=", "DAY_OF_WEEK=", "DAY_OF_WEEK_IN_MONTH=", "AM_PM=", "HOUR=", "HOUR_OF_DAY", "MINUTE=", "SECOND=", "MILLISECOND=", "ZONE_OFFSET=", "DST_OFFSET="};
    private static final ObjectStreamField[] serialPersistentFields;

    static {
        ObjectStreamField[] objectStreamFieldArray = new ObjectStreamField[11];
        objectStreamFieldArray[0] = new ObjectStreamField((String)"areFieldsSet", (Class)Boolean.TYPE);
        Class clazz = int[].class;
        objectStreamFieldArray[1] = new ObjectStreamField((String)"fields", (Class)clazz);
        objectStreamFieldArray[2] = new ObjectStreamField((String)"firstDayOfWeek", (Class)Integer.TYPE);
        Class clazz2 = boolean[].class;
        objectStreamFieldArray[3] = new ObjectStreamField((String)"isSet", (Class)clazz2);
        objectStreamFieldArray[4] = new ObjectStreamField((String)"isTimeSet", (Class)Boolean.TYPE);
        objectStreamFieldArray[5] = new ObjectStreamField((String)"lenient", (Class)Boolean.TYPE);
        objectStreamFieldArray[6] = new ObjectStreamField((String)"minimalDaysInFirstWeek", (Class)Integer.TYPE);
        objectStreamFieldArray[7] = new ObjectStreamField((String)"nextStamp", (Class)Integer.TYPE);
        objectStreamFieldArray[8] = new ObjectStreamField((String)"serialVersionOnStream", (Class)Integer.TYPE);
        objectStreamFieldArray[9] = new ObjectStreamField((String)"time", (Class)Long.TYPE);
        Class clazz3 = java.util.TimeZone.class;
        objectStreamFieldArray[10] = new ObjectStreamField((String)"zone", (Class)clazz3);
        serialPersistentFields = objectStreamFieldArray;
    }

    protected Calendar() {
        this((TimeZone)TimeZone.getDefault(), (Locale)Locale.getDefault());
    }

   	Calendar(TimeZone timezone) {
   		fields = new int[FIELD_COUNT];
   		isSet = new boolean[FIELD_COUNT];
   		areFieldsSet = isTimeSet = false;
   		setLenient(true);
   		setTimeZone(timezone);
   	}

    protected Calendar(TimeZone timeZone, Locale locale) {
        this((TimeZone)timeZone);
        ExtendedResourceBundle extendedResourceBundle = (ExtendedResourceBundle)Locale.getBundle((String)"Locale", (Locale)locale);
        this.setFirstDayOfWeek((int)((Integer)extendedResourceBundle.getObject((Integer)com.ibm.oti.locale.Locale.FIRST_DAY)).intValue());
        this.setMinimalDaysInFirstWeek((int)((Integer)extendedResourceBundle.getObject((Integer)com.ibm.oti.locale.Locale.MINIMAL_DAYS)).intValue());
    }

    public abstract void add(int var1, int var2);

    public boolean after(Object object) {
        if (!(object instanceof Calendar)) {
            return false;
        }
        return this.getTimeInMillis() > ((Calendar)object).getTimeInMillis();
    }

    public boolean before(Object object) {
        if (!(object instanceof Calendar)) {
            return false;
        }
        return this.getTimeInMillis() < ((Calendar)object).getTimeInMillis();
    }

    public final void clear() {
        int n = 0;
        while (n < 17) {
            this.fields[n] = 0;
            this.isSet[n] = false;
            ++n;
        }
        this.isTimeSet = false;
        this.areFieldsSet = false;
    }

    public final void clear(int n) {
        this.fields[n] = 0;
        this.isSet[n] = false;
        this.isTimeSet = false;
        this.areFieldsSet = false;
    }

    public Object clone() {
        try {
            Calendar calendar = (Calendar)super.clone();
            calendar.fields = (int[])this.fields.clone();
            calendar.isSet = (boolean[])this.isSet.clone();
            return calendar;
        }
        catch (CloneNotSupportedException cloneNotSupportedException) {
            return null;
        }
    }

    protected void complete() {
        if (!this.isTimeSet) {
            this.computeTime();
            this.isTimeSet = true;
        }
        if (this.areFieldsSet) {
            int n = 0;
            while (n < this.isSet.length) {
                this.isSet[n] = true;
                ++n;
            }
        } else {
            this.computeFields();
            this.areFieldsSet = true;
        }
    }

    protected abstract void computeFields();

    protected abstract void computeTime();

    public boolean equals(Object object) {
        if (this == object) {
            return true;
        }
        if (!(object instanceof Calendar)) {
            return false;
        }
        Calendar calendar = (Calendar)object;
        return this.getTimeInMillis() == calendar.getTimeInMillis() && this.isLenient() == calendar.isLenient() && this.getFirstDayOfWeek() == calendar.getFirstDayOfWeek() && this.getMinimalDaysInFirstWeek() == calendar.getMinimalDaysInFirstWeek() && this.getTimeZone().equals((Object)calendar.getTimeZone());
    }

    public final int get(int n) {
        this.complete();
        return this.fields[n];
    }

   	public int getActualMaximum(int field) {
   		int value, next;
   		if (getMaximum(field) == (next = getLeastMaximum(field)))
   			return next;
   		complete();
   		long orgTime = time;
   		set(field, next);
   		do {
   			value = next;
   			roll(field, true);
   			next = get(field);
   		} while (next > value);
   		time = orgTime;
   		areFieldsSet = false;
   		return value;
   	}

   	public int getActualMinimum(int field) {
   		int value, next;
   		if (getMinimum(field) == (next = getGreatestMinimum(field)))
   			return next;
   		complete();
   		long orgTime = time;
   		set(field, next);
   		do {
   			value = next;
   			roll(field, false);
   			next = get(field);
   		} while (next < value);
   		time = orgTime;
   		areFieldsSet = false;
   		return value;
   	}

    public static synchronized Locale[] getAvailableLocales() {
        return Locale.getAvailableLocales();
    }

    public int getFirstDayOfWeek() {
        return this.firstDayOfWeek;
    }

    public abstract int getGreatestMinimum(int var1);

    public static synchronized Calendar getInstance() {
        return new GregorianCalendar();
    }

    public static synchronized Calendar getInstance(Locale locale) {
        return new GregorianCalendar((Locale)locale);
    }

    public static synchronized Calendar getInstance(TimeZone timeZone) {
        return new GregorianCalendar((TimeZone)timeZone);
    }

    public static synchronized Calendar getInstance(TimeZone timeZone, Locale locale) {
        return new GregorianCalendar((TimeZone)timeZone, (Locale)locale);
    }

    public abstract int getLeastMaximum(int var1);

    public abstract int getMaximum(int var1);

    public int getMinimalDaysInFirstWeek() {
        return this.minimalDaysInFirstWeek;
    }

    public abstract int getMinimum(int var1);

    public final Date getTime() {
        return new Date((long)this.getTimeInMillis());
    }

    protected long getTimeInMillis() {
        if (!this.isTimeSet) {
            this.computeTime();
            this.isTimeSet = true;
        }
        return this.time;
    }

    public TimeZone getTimeZone() {
        return this.zone;
    }

    public int hashCode() {
        return (this.isLenient() ? 1237 : 1231) + this.getFirstDayOfWeek() + this.getMinimalDaysInFirstWeek() + this.getTimeZone().hashCode();
    }

    protected final int internalGet(int n) {
        return this.fields[n];
    }

    public boolean isLenient() {
        return this.lenient;
    }

    public final boolean isSet(int n) {
        return this.isSet[n];
    }

    public void roll(int n, int n2) {
        boolean bl = n2 >= 0;
        int n3 = bl ? n2 : -n2;
        int n4 = 0;
        while (n4 < n3) {
            this.roll((int)n, (boolean)bl);
            ++n4;
        }
    }

    public abstract void roll(int var1, boolean var2);

    public final void set(int n, int n2) {
        this.fields[n] = n2;
        this.isSet[n] = true;
        this.isTimeSet = false;
        this.areFieldsSet = false;
        if (n > 2 && n < 9) {
            this.lastDateFieldSet = n;
        }
        if (n == 10 || n == 11) {
            this.lastTimeFieldSet = n;
        }
    }

    public final void set(int n, int n2, int n3) {
        this.set((int)1, (int)n);
        this.set((int)2, (int)n2);
        this.set((int)5, (int)n3);
    }

    public final void set(int n, int n2, int n3, int n4, int n5) {
        this.set((int)n, (int)n2, (int)n3);
        this.set((int)11, (int)n4);
        this.set((int)12, (int)n5);
    }

    public final void set(int n, int n2, int n3, int n4, int n5, int n6) {
        this.set((int)n, (int)n2, (int)n3, (int)n4, (int)n5);
        this.set((int)13, (int)n6);
    }

    public void setFirstDayOfWeek(int n) {
        this.firstDayOfWeek = n;
    }

    public void setLenient(boolean bl) {
        this.lenient = bl;
    }

    public void setMinimalDaysInFirstWeek(int n) {
        this.minimalDaysInFirstWeek = n;
    }

    public final void setTime(Date date) {
        this.setTimeInMillis((long)date.getTime());
    }

    protected void setTimeInMillis(long l) {
        this.time = l;
        this.isTimeSet = true;
        this.areFieldsSet = false;
        this.complete();
    }

    public void setTimeZone(TimeZone timeZone) {
        this.zone = timeZone;
    }

    public String toString() {
        StringBuffer stringBuffer = new StringBuffer((String)(String.valueOf((Object)this.getClass().getName()) + "[time=" + (this.isTimeSet ? String.valueOf((long)this.time) : "?") + ",areFieldsSet=" + this.areFieldsSet + ",lenient=" + this.lenient + ",zone=" + this.zone + ",firstDayOfWeek=" + this.firstDayOfWeek + ",minimalDaysInFirstWeek=" + this.minimalDaysInFirstWeek));
        int n = 0;
        while (n < 17) {
            stringBuffer.append((char)',');
            stringBuffer.append((String)fieldNames[n]);
            stringBuffer.append((char)'=');
            if (this.isSet[n]) {
                stringBuffer.append((int)this.fields[n]);
            } else {
                stringBuffer.append((char)'?');
            }
            ++n;
        }
        stringBuffer.append((char)']');
        return stringBuffer.toString();
    }

    private void writeObject(ObjectOutputStream objectOutputStream) throws IOException {
        this.complete();
        ObjectOutputStream.PutField putField = objectOutputStream.putFields();
        putField.put((String)"areFieldsSet", (boolean)this.areFieldsSet);
        putField.put((String)"fields", (Object)this.fields);
        putField.put((String)"firstDayOfWeek", (int)this.firstDayOfWeek);
        putField.put((String)"isSet", (Object)this.isSet);
        putField.put((String)"isTimeSet", (boolean)this.isTimeSet);
        putField.put((String)"lenient", (boolean)this.lenient);
        putField.put((String)"minimalDaysInFirstWeek", (int)this.minimalDaysInFirstWeek);
        putField.put((String)"nextStamp", (int)2);
        putField.put((String)"serialVersionOnStream", (int)1);
        putField.put((String)"time", (long)this.time);
        putField.put((String)"zone", (Object)this.zone);
        objectOutputStream.writeFields();
    }

    private void readObject(ObjectInputStream objectInputStream) throws IOException, ClassNotFoundException {
        ObjectInputStream.GetField getField = objectInputStream.readFields();
        this.areFieldsSet = getField.get((String)"areFieldsSet", (boolean)false);
        this.fields = (int[])getField.get((String)"fields", null);
        this.firstDayOfWeek = getField.get((String)"firstDayOfWeek", (int)1);
        this.isSet = (boolean[])getField.get((String)"isSet", null);
        this.isTimeSet = getField.get((String)"isTimeSet", (boolean)false);
        this.lenient = getField.get((String)"lenient", (boolean)true);
        this.minimalDaysInFirstWeek = getField.get((String)"minimalDaysInFirstWeek", (int)1);
        this.time = getField.get((String)"time", (long)0L);
        this.zone = (TimeZone)getField.get((String)"zone", null);
    }
}

