#ifndef OPTIONS_H
#define OPTIONS_H

typedef struct {
	unsigned				verbose;
	unsigned char			channel;
	char					library[100];
	int						priority;
	char					args[100];
} OPTIONS;

extern OPTIONS options;

void optionsInit(void);
void optionsParse(int argc, char **argv);
void optionsPrint(void);
void infoPrint(void);

#endif
