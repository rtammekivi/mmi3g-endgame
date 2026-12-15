package de.audi.tghu.hmi.view;

public class TextCheckBoxWidget
extends CheckBoxWidget {
    private final String text;

    public TextCheckBoxWidget(String string) {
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
