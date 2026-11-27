/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.smi;

import de.audi.atip.error.DumpInfoProvider;
import de.audi.atip.util.IntegerRingBuffer;
import de.audi.tghu.smi.AbstractStateMachine;
import java.io.PrintStream;

class ErrorLog
implements DumpInfoProvider {
    private static final int MAX_HISTORY_SIZE = 100;
    private final String name;
    private IntegerRingBuffer stateHistory = new IntegerRingBuffer(100);
    private IntegerRingBuffer eventHistory = new IntegerRingBuffer(100);
    private boolean processingEvent = false;
    private int executingEnterAction = -1;
    private int executingExitAction = -1;
    private int executingTransitionAction = -1;
    private int activatingScreen = -1;

    public ErrorLog(AbstractStateMachine abstractStateMachine) {
        int n = abstractStateMachine.getTerminalID();
        this.name = "sm-" + n + "-" + abstractStateMachine.getTerminalName() + "-" + abstractStateMachine.getTag();
    }

    public String getName() {
        return this.name;
    }

    public void dump(final PrintStream printStream, final String s) {
        printStream.println("+++ State Machine state +++");
        int value = -1;
        if (this.eventHistory.size() > 0) {
            value = this.eventHistory.get(this.eventHistory.size() - 1);
        }
        printStream.print("processing event: ");
        printStream.println(!this.processingEvent ? "no" : String.valueOf(value));
        printStream.print("activating screen: ");
        printStream.println((this.activatingScreen == -1) ? "no" : String.valueOf(this.activatingScreen));
        printStream.print("executing enter action: ");
        printStream.println((this.executingEnterAction == -1) ? "no" : String.valueOf(this.executingEnterAction));
        printStream.print("executing exit action: ");
        printStream.println((this.executingExitAction == -1) ? "no" : String.valueOf(this.executingExitAction));
        printStream.print("executing transition action: ");
        printStream.println((this.executingTransitionAction == -1) ? "no" : String.valueOf(this.executingTransitionAction));
        printStream.println();
        printStream.println();
        printStream.println();
        printStream.println("+++ event history +++");
        for (int i = 0; i < this.eventHistory.size(); ++i) {
            printStream.print('e');
            printStream.println(this.eventHistory.get(i));
        }
        printStream.println();
        printStream.println();
        printStream.println();
        printStream.println("+++ state history +++");
        for (int j = 0; j < this.stateHistory.size(); ++j) {
            printStream.print('s');
            printStream.println(this.stateHistory.get(j));
        }
    }

    public void startProcessingEvent(int n) {
        this.processingEvent = true;
        this.eventHistory.put(n);
    }

    public void finishedProcessingEvent() {
        this.processingEvent = false;
    }

    public void startExecutingEnterAction(int n) {
        this.executingEnterAction = n;
    }

    public void finishedExecutingEnterAction() {
        this.executingEnterAction = -1;
    }

    public void startExecutingExitAction(int n) {
        this.executingExitAction = n;
    }

    public void finishedExecutingExitAction() {
        this.executingExitAction = -1;
    }

    public void startExecutingTransitionAction(int n) {
        this.executingTransitionAction = n;
    }

    public void finishedExecutingTransitionAction() {
        this.executingTransitionAction = -1;
    }

    public void startActivatingScreen(int n, int n2) {
        this.stateHistory.put(n);
        this.activatingScreen = n2;
    }

    public void finishedActivatingScreen() {
        this.activatingScreen = -1;
    }
}

