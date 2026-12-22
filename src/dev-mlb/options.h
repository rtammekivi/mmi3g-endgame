#ifndef OPTIONS_H
#define OPTIONS_H

typedef struct {
	unsigned				verbose;
	unsigned				queue_elements;
	unsigned				vendor;
	unsigned				device;
	unsigned				offset;
	unsigned				bar;
	int						irq;
	int						priority;
	unsigned char			channel;
	unsigned				flags;
	unsigned				max_modules;
	unsigned				instance;
	char					mount[100];
} OPTIONS;

extern OPTIONS options;

void optionsInit(void);
void optionsParse(int argc, char **argv);
void optionsPrint(void);
void infoPrint(void);

#endif
