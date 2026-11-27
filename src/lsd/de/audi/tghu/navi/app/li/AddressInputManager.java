/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app.li;

import de.audi.atip.log.LogChannel;
import de.audi.tghu.navi.app.Navigation;
import de.audi.tghu.navi.app.command.Command;
import de.audi.tghu.navi.app.command.CommandList;
import de.audi.tghu.navi.app.command.DSIResponseContainer;
import de.audi.tghu.navi.app.command.LIGetStateCommand;
import de.audi.tghu.navi.app.command.LIRestoreStateCommand;
import de.audi.tghu.navi.app.li.SpellerStack;
import de.audi.tghu.navi.app.li.aih.AddressInputHandler;
import de.audi.tghu.navi.app.li.sc.SpellerContext;
import de.audi.tghu.navi.app.li.sc.SpellerContextManager;
import de.audi.tghu.navi.app.poi.POIContextManager;
import org.dsi.ifc.navigation.LISpellerData;
import org.dsi.ifc.navigation.Location;

public class AddressInputManager {
    private static AddressInputManager instance;
    private SpellerStack spellerStack = new SpellerStack();
    private LogChannel logChannel = Navigation.getLogChannel();

    private AddressInputManager() {
    }

    public static AddressInputManager getInstance() {
        if (instance == null) {
            instance = new AddressInputManager();
        }
        return instance;
    }

    public void restoreState() {
        SpellerStack.StackElement stackElement = this.spellerStack.pop();
        if (stackElement == null) {
            this.logChannel.log(10000, 263062);
        } else {
            CommandList commandList = new CommandList(1);
            commandList.add(new LIRestoreStateCommand(stackElement.spellerData, true));
            if (this.spellerStack.isEmpty()) {
                commandList.add(this.abortAddressInput(false));
            }
            commandList.execute("AddressInputManager#restoreState");
        }
    }

    public SpellerStack getSpellerStack() {
        return this.spellerStack;
    }

    public CommandList abortAddressInput(boolean bl) {
        CommandList commandList = new CommandList();
        if (bl) {
            commandList.add(new Command("AddressInputManager.abortAddressInput.restore"){

                public void execute() {
                    CommandList commandList = null;
                    if (!AddressInputManager.this.spellerStack.isEmpty()) {
                        commandList = new CommandList();
                        commandList.add(new LIRestoreStateCommand(AddressInputManager.this.getNDFBackupState(), true));
                    }
                    this.getCommandList().commandFinishedWithPostSequence(commandList);
                }
            });
        }
        commandList.add(new Command("AddressInputManager.abortAddressInput.reset"){

            public void execute() {
                AddressInputManager.this.spellerStack.reset();
                SpellerContextManager.reset();
                POIContextManager.getInstance().reset();
                this.getCommandList().commandFinished();
            }
        });
        return commandList;
    }

    public CommandList startAddressInput(final AddressInputHandler aih, final SpellerContext sc) {
        CommandList commandList = new CommandList();
        commandList.add(new Command("AddressInputManager.startAddressInput"){

            public void execute() {
                CommandList commandList = new CommandList();
                commandList.add(new LIGetStateCommand(aih, sc));
                this.getCommandList().commandFinishedWithPostSequence(commandList);
            }
        });
        return commandList;
    }

    public CommandList stopAddressInput() {
        CommandList commandList = new CommandList();
        commandList.add(new Command("AddressInputManager.stopAddressInput"){

            public void execute() {
                CommandList commandList = new CommandList();
                AddressInputHandler addressInputHandler = AddressInputManager.this.getSpellerStack().getActiveAIH();
                if (addressInputHandler != null) {
                    Location location = DSIResponseContainer.getInstance().getLiCurrentLD();
                    commandList.add(addressInputHandler.handleCompleteLocation(location, Command.logChannel));
                }
                commandList.add(AddressInputManager.this.abortAddressInput(false));
                this.getCommandList().commandFinishedWithPostSequence(commandList);
            }
        });
        return commandList;
    }

    public CommandList acceptCurrentInput(final AddressInputHandler aih) {
        CommandList commandList = new CommandList();
        commandList.add(new Command("AddressInputManager.acceptCurrentInput"){

            public void execute() {
                CommandList commandList = new CommandList();
                if (aih != null) {
                    Location location = DSIResponseContainer.getInstance().getLiCurrentLD();
                    commandList.add(aih.handleCompleteLocation(location, Command.logChannel));
                }
                commandList.add(AddressInputManager.this.abortAddressInput(false));
                this.getCommandList().commandFinishedWithPostSequence(commandList);
            }
        });
        return commandList;
    }

    private LISpellerData getNDFBackupState() {
        SpellerStack.StackElement stackElement = this.spellerStack.peekFirstStackElement();
        if (stackElement == null) {
            this.logChannel.log(10000, 263063);
            return null;
        }
        return stackElement.spellerData;
    }
}

