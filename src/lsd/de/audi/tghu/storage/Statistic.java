/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.storage;

import java.util.ArrayList;

public class Statistic {
    static ArrayList statistics = new ArrayList();
    int namespace;
    int reads;
    long timeRead;
    int errorsRead;
    int timeoutsRead;
    int writes;
    long timeWrite;
    int errorsWrite;
    int timeoutsWrite;

    public static Statistic getStatistic(int n) {
        Statistic statistic;
        for (int i = 0; i < statistics.size(); ++i) {
            statistic = (Statistic)statistics.get(i);
            if (statistic.namespace == n) {
                return statistic;
            }
        }
        statistic = new Statistic(n);
        statistics.add(statistic);
        return statistic;
    }

    public static String dump() {
        StringBuffer stringBuffer = new StringBuffer();
        stringBuffer.append("Persistence Statistics:\n");
        Statistic statistic;
        for (int i = 0; i < statistics.size(); ++i) {
            statistic = (Statistic)statistics.get(i);
            stringBuffer.append(statistic).append("\n");
        }
        return stringBuffer.toString();
    }

    public static void resetAll() {
        statistics.clear();
    }

    private Statistic(int n) {
        this.namespace = n;
        this.reset();
    }

    public void reset() {
        this.reads = 0;
        this.timeRead = 0L;
        this.errorsRead = 0;
        this.timeoutsRead = 0;
        this.writes = 0;
        this.timeWrite = 0L;
        this.errorsWrite = 0;
        this.timeoutsWrite = 0;
    }

    public void countRead(long l) {
        ++this.reads;
        this.timeRead += l;
    }

    public void countReadError() {
        ++this.errorsRead;
    }

    public void countReadTimeout() {
        ++this.timeoutsRead;
    }

    public void countWrite(long l) {
        ++this.writes;
        this.timeWrite += l;
    }

    public void countWriteError() {
        ++this.errorsWrite;
    }

    public void countWriteTimeout() {
        ++this.timeoutsWrite;
    }

    public String toString() {
        StringBuffer stringBuffer = new StringBuffer();
        stringBuffer.append("Statistic(").append(this.namespace).append(")");
        stringBuffer.append(" Reads: ").append(this.reads).append(" ").append(this.timeRead).append("ms E").append(this.errorsRead).append(" T").append(this.timeoutsRead);
        stringBuffer.append(" Writes: ").append(this.writes).append(" ").append(this.timeWrite).append("ms E").append(this.errorsWrite).append(" T").append(this.timeoutsWrite);
        return stringBuffer.toString();
    }
}

