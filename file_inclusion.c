#include"header.h"

void fileinclusion(FILE *fs)
{
	int flag=0;
	char ch;
	char s[20];
	int i=0;
	FILE* fd=fopen("op1.i","w");

//With #include all content print
	/*
	while((ch=fgetc(fs))!=-1)
	{
		if(ch=='"' && flag==0)
			flag=1;
		else if(ch=='"' && flag==1)
		{
			s[i]='\0';
			
			//////
			char path[100];
			//sprintf(path,"/usr/include%s",s);
			sprintf(path,"%s",s);
			FILE* fl=fopen(path,"r");
			if(fl==0)
			{
				printf("Library Not Found\n");
				return 0;
			}
			char ch1;
			while((ch1=fgetc(fl))!=-1)
				fputc(ch1,fd);
			
			fclose(fl);
			//////
			
			flag=0;
			i=0;
		}
		else if(flag==1)
			s[i++]=ch;
		else
			fputc(ch,fd);
	}*/

//#include is complete but #define is not print
	
	char h1[25],h2[]="include";
	int l=0;
	while((ch=fgetc(fs))!=-1)
	{
		if(ch=='#')
		{
			//this logic for find include in file otherwise condition fail and print 
			fgets(h1,sizeof(h1),fs);
			l=strlen(h1);
			fseek(fs,-l,SEEK_CUR);
			if(strstr(h1,h2))
			{
			
			////////
				while((ch=fgetc(fs))!='\n')
				{
					if(ch=='"' && flag==0)
						flag=1;
					else if(ch=='"' && flag==1)
					{
						s[i]='\0';
						
						//////
						char path[100];
						//sprintf(path,"/usr/include%s",s);
						sprintf(path,"%s",s);
						FILE* fl=fopen(path,"r");
						if(fl==0)
						{
							printf("Library Not Found\n");
							return;
						}
						char ch1;
						while((ch1=fgetc(fl))!=-1)
							fputc(ch1,fd);
						fputc('\n',fd);
						fclose(fl);
						//////
						
						flag=0;
						i=0;
					}
					else if(flag==1)
						s[i++]=ch;
				}
			////////////
			
			}
			else
				fputc(ch,fd);
			
		}
		else
			fputc(ch,fd);
	}
	fclose(fd);
}
