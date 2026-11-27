/*
 * Decompiled with CFR 0.152.
 */
package de.audi.atip.metrics;

import de.audi.atip.metrics.Metrics;
import java.util.Calendar;
import java.util.Date;

public class DateMetric
extends Metrics {
    public static final int DECORATION_24 = 0;
    public static final int DECORATION_AM = 1;
    public static final int DECORATION_PM = 2;
    public static final int TYPE_DATE = 0;
    public static final int TYPE_TIME = 1;
    public static final int TYPE_DATE_AND_TIME = 2;
    public static final int TYPE_DURATION = 3;
    public static final int TYPE_DATE_AND_TIME_LONG = 4;
    public static final int TYPE_DURATION_HOUR_MIN = 5;
    public static final int TYPE_TIME_LONG = 6;
    public static final int FORMAT_TIME_24 = 10;
    public static final int FORMAT_TIME_AM_PM = 11;
    public static final int FORMAT_DATE_DAYS_FIRST = 20;
    public static final int FORMAT_DATE_DAYS_FIRST_WEEKDAY_SHORT = 21;
    public static final int FORMAT_DATE_DAYS_FIRST_WEEKDAY_FULL = 22;
    public static final int FORMAT_DATE_MONTH_FIRST = 23;
    public static final int FORMAT_DATE_MONTH_FIRST_WEEKDAY_SHORT = 24;
    public static final int FORMAT_DATE_MONTH_FIRST_WEEKDAY_FULL = 25;
    public static final int UNIT_AMPM = 0;
    public static final int UNIT_NO_AMPM = 1;
    public static int timeFormat = 10;
    public static int dateFormat = 20;
    private Calendar cal;
    private Date date;
    private StringBuffer sb;
    private int type;

    public DateMetric(Date date, int n) throws NullPointerException, IllegalArgumentException {
        super(-1.0f, -1);
        if (date == null) {
            throw new NullPointerException("Given Date object is null!");
        }
        if (n < 0 || n > 6) {
            throw new IllegalArgumentException("Type [" + n + "] is not valid!");
        }
        if (!(n != 0 && n != 2 && n != 4 || dateFormat >= 20 && dateFormat <= 25)) {
            throw new IllegalArgumentException("Date format [" + dateFormat + "] is not valid!");
        }
        if (!(n != 1 && n != 2 && n != 4 && n != 6 || timeFormat >= 10 && timeFormat <= 11)) {
            throw new IllegalArgumentException("Time format [" + timeFormat + "] is not valid!");
        }
        this.date = date;
        this.type = n;
    }

    public void setValue(float f) {
        throw new UnsupportedOperationException("setValue(float) unsupported for DateMetric! Use setDate(long)");
    }

    public float getValue() {
        return this.date.getTime();
    }

    public float getValue(int n) {
        return this.getValue();
    }

    public void setDate(Date date) {
        this.date = date;
    }

    public void setDate(long l) {
        this.date.setTime(l);
    }

    public Date getDate() {
        return this.date;
    }

    public int getType() {
        return this.type;
    }

    public int getDecoration() {
        if (timeFormat == 10) {
            return 0;
        }
        if (this.cal.get(9) == 0) {
            return 1;
        }
        return 2;
    }

    public int getDateFormat() {
        return dateFormat;
    }

    public int getTimeFormat() {
        return timeFormat;
    }

    public String format(int n) {
        this.initCalendar();
        this.initStringBuffer();
        switch (this.type) {
            case 3: {
                this.appendDuration();
                break;
            }
            case 1: 
            case 6: {
                this.appendTime(n);
                break;
            }
            case 0: {
                this.appendDate();
                break;
            }
            case 2: 
            case 4: {
                this.appendDate();
                this.sb.append(' ');
                this.appendTime(n);
                break;
            }
            case 5: {
                this.appendDurationHourMin();
                break;
            }
            default:
        }
        return this.sb.toString();
    }

    public String format() {
        return this.format(0);
    }

    private void appendDate() {
        int n = this.cal.get(5);
        int n2 = this.cal.get(2) + 1;
        int n3 = this.cal.get(1);
        if (dateFormat == 20 || dateFormat == 22 || dateFormat == 21) {
            if (n < 10) {
                this.sb.append(0);
            }
            this.sb.append(n);
            this.sb.append('.');
            if (n2 < 10) {
                this.sb.append(0);
            }
            this.sb.append(n2);
            this.sb.append('.');
            this.sb.append(n3);
        } else {
            if (n2 < 10) {
                this.sb.append(0);
            }
            this.sb.append(n2);
            this.sb.append('/');
            if (n < 10) {
                this.sb.append(0);
            }
            this.sb.append(n);
            this.sb.append('/');
            this.sb.append(n3);
        }
    }

    private void appendTime(int n) {
        if (timeFormat == 10) {
            this.appendTime24();
        } else {
            this.appendTimeAMPM(n);
        }
    }

    private void appendTime24() {
        int n = this.cal.get(11);
        int n2 = this.cal.get(12);
        this.sb.append(n);
        this.sb.append(':');
        if (n2 < 10) {
            this.sb.append(0);
        }
        this.sb.append(n2);
        this.appendSeconds();
    }

    private void appendTimeAMPM(int n) {
        int n2 = this.cal.get(12);
        int n3 = this.cal.get(10);
        if (n3 == 0) {
            n3 = 12;
        }
        this.sb.append(n3);
        this.sb.append(':');
        if (n2 < 10) {
            this.sb.append(0);
        }
        this.sb.append(n2);
        this.appendSeconds();
        if (n == 0) {
            if (this.cal.get(9) == 0) {
                this.sb.append(" am");
            } else {
                this.sb.append(" pm");
            }
        }
    }

    private void appendSeconds() {
        if (this.type == 4 || this.type == 6) {
            this.sb.append(':');
            int n = this.cal.get(13);
            if (n < 10) {
                this.sb.append(0);
            }
            this.sb.append(n);
        }
    }

    private void appendDuration() {
        long l = this.date.getTime();
        long l2 = Math.round((double)(l / 1000L));
        long l3 = Math.round((double)(l2 / 60L));
        long l4 = Math.round((double)(l3 / 60L));
        long l5 = l3 - l4 * 60L;
        if (l4 < 10L) {
            this.sb.append(0);
        }
        this.sb.append(l4);
        this.sb.append(':');
        if (l5 < 10L) {
            this.sb.append(0);
        }
        this.sb.append(l5);
    }

    private void appendDurationHourMin() {
        long l = this.date.getTime();
        long l2 = Math.round((double)(l / 1000L));
        long l3 = Math.round((double)(l2 / 60L));
        long l4 = Math.round((double)(l3 / 60L));
        long l5 = l3 - l4 * 60L;
        if (l4 > 0L) {
            this.sb.append(l4);
            this.sb.append(" h");
        }
        if (l5 > 0L) {
            if (l4 > 0L) {
                this.sb.append(" ");
            }
            this.sb.append(l5);
            this.sb.append(" min");
        }
    }

    private void initStringBuffer() {
        if (this.sb == null) {
            this.sb = new StringBuffer(40);
        } else {
            this.sb.delete(0, this.sb.length());
            this.sb.ensureCapacity(40);
        }
    }

    private void initCalendar() {
        if (this.cal == null) {
            this.cal = Calendar.getInstance();
        }
        this.cal.setTime(this.date);
    }

    public String toString() {
        return "DateMetric(" + String.valueOf(this.cal) + "," + String.valueOf(this.date) + "," + String.valueOf(this.type) + "," + this.sb + ")";
    }
}

