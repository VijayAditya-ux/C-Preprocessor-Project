#include<stdio.h>
#include<string.h>
#include<stdlib.h>

void fileinclusion(FILE *);
void comment(FILE *);
void macro(FILE *);

struct macro
{
	char mn[100];
	char arg[10][30];
	char mb[200];
	int ac;
};

typedef struct macro mcr;
