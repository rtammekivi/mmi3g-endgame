/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.info.app.tim;

import de.audi.atip.hmi.model.IntegerListCell;
import de.audi.atip.hmi.model.ListCell;
import de.audi.atip.hmi.model.ListRow;
import de.audi.atip.hmi.model.TextListCell;
import de.audi.atip.metrics.DateMetric;
import java.util.GregorianCalendar;

public class TIMMessageRow
extends ListRow {
    private static DateMetric dm;
    private static GregorianCalendar cal;
    public static final int TPMEMO_LIST_MAX_COLUMNS = 6;
    public static final int INDEX_NAME = 0;
    public static final int INDEX_TIME = 1;
    public static final int INDEX_MESSAGE_ID = 2;
    public static final int INDEX_LENGTH_IN_SEC = 3;
    public static final int INDEX_RECORD_TIME_HOURS = 4;
    public static final int INDEX_RECORD_TIME_MINUTES = 5;

    public TIMMessageRow() {
        super(new ListCell[6]);
    }

    public TIMMessageRow(String string, short s, short s2, short s3, int n) {
        super(new ListCell[]{new TextListCell(string), new TextListCell(TIMMessageRow.formatTime(s, s2)), new IntegerListCell(s3, Integer.MAX_VALUE), new IntegerListCell(n), new IntegerListCell(s), new IntegerListCell(s2)});
    }

    public short getMessageID() {
        return (short)((IntegerListCell)this.getCell(2)).getValue();
    }

    public int getMessageLength() {
        return ((IntegerListCell)this.getCell(3)).getValue();
    }

    public String getName() {
        return ((TextListCell)this.getCell(0)).getText();
    }

    public String getRecordTime() {
        return ((TextListCell)this.getCell(1)).getText();
    }

    private short getRecordTimeHours() {
        return (short)((IntegerListCell)this.getCell(4)).getValue();
    }

    private short getRecordTimeMinutes() {
        return (short)((IntegerListCell)this.getCell(5)).getValue();
    }

    public void updateTimeFormat() {
        ((TextListCell)this.getCell(1)).setText(TIMMessageRow.formatTime(this.getRecordTimeHours(), this.getRecordTimeMinutes()));
    }

    public boolean equals(Object object) {
        try {
            TIMMessageRow tIMMessageRow = (TIMMessageRow)object;
            short s = (short)((IntegerListCell)this.getCell(2)).getValue();
            short s2 = (short)((IntegerListCell)tIMMessageRow.getCell(2)).getValue();
            return s == s2;
        }
        catch (Exception exception) {
            return false;
        }
    }

    private static String formatTime(short s, short s2) {
        cal.set(11, s);
        cal.set(12, s2);
        dm.setDate(cal.getTime());
        return dm.format();
    }

    public String toString() {
        StringBuffer stringBuffer = new StringBuffer(100);
        stringBuffer.append("Name: ");
        stringBuffer.append(this.getName());
        stringBuffer.append(", ID: ");
        stringBuffer.append(this.getMessageID());
        stringBuffer.append(", record time: ");
        stringBuffer.append(this.getRecordTime());
        stringBuffer.append(", length in sec: ");
        stringBuffer.append(this.getMessageLength());
        return stringBuffer.toString();
    }

    static {
        cal = new GregorianCalendar();
        dm = new DateMetric(cal.getTime(), 1);
    }
}

