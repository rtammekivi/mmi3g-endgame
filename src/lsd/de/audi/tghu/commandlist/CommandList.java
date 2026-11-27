/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.commandlist;

import de.audi.atip.log.LogChannel;
import de.audi.tghu.commandlist.Command;
import de.audi.tghu.commandlist.CommandListManager;
import java.util.ArrayList;
import java.util.Collection;
import java.util.Iterator;

public class CommandList {
    private ArrayList commands;
    private int pos = 0;
    private LogChannel logCh;
    private CommandListManager cmdListMgr;

    public CommandList(CommandListManager commandListManager) {
        this.cmdListMgr = commandListManager;
        this.commands = new ArrayList();
        this.logCh = commandListManager.getLogChannel();
        this.logCh.log(10000000, 2032018);
    }

    public void add(Command command) {
        if (command == null) {
            return;
        }
        command.setCommandList(this);
        this.commands.add(command);
    }

    public void add(CommandList commandList) {
        if (commandList == null) {
            return;
        }
        Iterator iterator = commandList.getCommands().iterator();
        while (iterator.hasNext()) {
            Command command = (Command)iterator.next();
            this.add(command);
        }
    }

    public void execute() {
        this.logCh.log(10000000, 2032019);
        this.cmdListMgr.setActiveCommandList(this);
        this.logCh.log(10000000, 2032020);
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    void start() {
        synchronized (de.audi.tghu.commandlist.CommandList.class) {
            this.logCh.log(10000000, 2032021);
            this.pos = 0;
            this.executeNextCommand();
        }
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public void commandFinished() {
        synchronized (de.audi.tghu.commandlist.CommandList.class) {
            this.logCh.log(10000000, 2032022);
            ++this.pos;
            this.executeNextCommand();
        }
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public void commandFinishedWithPostSequence(CommandList commandList) {
        synchronized (de.audi.tghu.commandlist.CommandList.class) {
            if (commandList != null) {
                Collection collection = commandList.getCommands();
                Iterator iterator = collection.iterator();
                while (iterator.hasNext()) {
                    Command command = (Command)iterator.next();
                    command.setCommandList(this);
                }
                this.commands.addAll(this.pos + 1, collection);
            }
            this.commandFinished();
        }
    }

    void commandAborted() {
        this.commandListFinished();
    }

    void commandAborted(Exception exception) {
        this.cmdListMgr.handleDSIException(exception);
        this.commandListFinished();
    }

    Collection getCommands() {
        return this.commands;
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    Command getCommand(int n) throws ArrayIndexOutOfBoundsException {
        synchronized (de.audi.tghu.commandlist.CommandList.class) {
            if (n >= this.commands.size()) {
                throw new ArrayIndexOutOfBoundsException();
            }
            return (Command)this.commands.get(n);
        }
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    int getRemainingCommandCount() {
        synchronized (de.audi.tghu.commandlist.CommandList.class) {
            return this.commands.size() - this.pos;
        }
    }

    private void commandListFinished() {
        this.logCh.log(10000000, 2032023);
        this.cmdListMgr.removeActiveCommandList(this);
        this.logCh.log(10000000, 2032024);
    }

    private void executeNextCommand() {
        Command command = this.getCurrentCommand();
        if (command != null) {
            this.logCh.log(10000000, 2032025, (Object)command.toString());
            command.execute();
        } else {
            this.logCh.log(10000000, 2032026);
            this.commandListFinished();
        }
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public Command getCurrentCommand() {
        synchronized (de.audi.tghu.commandlist.CommandList.class) {
            if (this.commands.size() > this.pos) {
                return (Command)this.commands.get(this.pos);
            }
            return null;
        }
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public String toString() {
        synchronized (de.audi.tghu.commandlist.CommandList.class) {
            StringBuffer stringBuffer = new StringBuffer(100);
            stringBuffer.append("\ncommands: ");
            stringBuffer.append("\n");
            stringBuffer.append(this.commands.toString());
            return stringBuffer.toString();
        }
    }

}

