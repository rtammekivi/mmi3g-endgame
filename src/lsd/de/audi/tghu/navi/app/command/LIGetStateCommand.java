/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app.command;

import de.audi.tghu.navi.app.Navigation;
import de.audi.tghu.navi.app.command.Command;
import de.audi.tghu.navi.app.li.AddressInputManager;
import de.audi.tghu.navi.app.li.SpellerStack;
import de.audi.tghu.navi.app.li.aih.AddressInputHandler;
import de.audi.tghu.navi.app.li.sc.SpellerContext;
import org.dsi.ifc.navigation.LISpellerData;

public class LIGetStateCommand
extends Command {
    private final String selectionInput;
    private final AddressInputHandler aih;
    private final SpellerContext sc;

    public LIGetStateCommand(AddressInputHandler addressInputHandler, SpellerContext spellerContext) {
        this(null, addressInputHandler, spellerContext);
    }

    public LIGetStateCommand(String string) {
        this(string, null, null);
    }

    public LIGetStateCommand(String string, AddressInputHandler addressInputHandler, SpellerContext spellerContext) {
        this.selectionInput = string;
        this.aih = addressInputHandler;
        this.sc = spellerContext;
    }

    public void execute() {
        try {
            Command.logChannel.log(10000000, 262606);
            Navigation.getInstance().getDSINav().liGetState();
        }
        catch (Exception exception) {
            this.getCommandList().commandAborted(exception);
        }
    }

    public void liGetStateResult(LISpellerData lISpellerData) {
        Command.logChannel.log(10000000, 262607);
        AddressInputManager.getInstance().getSpellerStack().push(new SpellerStack.StackElement(lISpellerData, this.selectionInput, this.aih, this.sc));
        this.getCommandList().commandFinished();
    }
}

