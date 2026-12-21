package de.audi.tghu.hmi.view;

public class TextSubmenuWidget
extends SubmenuWidget {
    private final String text;

    public TextSubmenuWidget(String string) {
        this.text = string;
    }

    protected void setCurrentLineDescription(LineDescription lineDescription) {
        super.setCurrentLineDescription(lineDescription);
        if (this.cells != null && this.cells[0] != null) {
            ((LabelCellWidget)this.cells[0]).setText(this.text);
        }
    }

    public String getText() {
        return this.text;
    }
}
