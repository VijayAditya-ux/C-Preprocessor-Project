#include"header.h"

int main(int argc,char **argv)
{
	if(argc!=2)
	{
		printf("USAGE: ./mypreprocessor inputfile.c \n");
		return 1;
	}
	
	FILE *fi=fopen(argv[1],"r");
	if(fi==0)
	{
		printf("File Is Not Present\n");
		return 1;
	}
	
	fileinclusion(fi);
	fclose(fi);
	
	fi=fopen("op1.i","r");
	comment(fi);
	fclose(fi);
	remove("op1.i");
	
	fi=fopen("op2.i","r");
	macro(fi);
	fclose(fi);
	remove("op2.i");
	
	return 0;
}

//root@vansh:/usr/include#         :-> c library location 
