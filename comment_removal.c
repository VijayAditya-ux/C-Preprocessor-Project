#include"header.h"

void comment(FILE *fs)
{
	FILE *fd=fopen("op2.i","w");
	if(fd==0)
	{
		printf("File Not Present\n");
		return;
	}
	int c=0;
	int m=0;
	char ch;

	/*
	//Single Line Comment Removal
	
	while((ch=fgetc(fs))!=-1)
	{
		if(ch=='/')
		{
			if((ch=fgetc(fs))=='/')
				c=1;
		}
		else if(ch=='\n')
		{
			c=0;
			fputc(ch,fd);
		}
		else if(c<1)
			fputc(ch,fd);
	}

	//Multi Line Comment Removal
	rewind(fs);
	while((ch=fgetc(fs))!=-1)
	{
		if(ch=='/' && (ch=fgetc(fs))=='*')
			m++;
		else if(ch=='*' && m>1 && (ch=fgetc(fs))=='/')
			m=0;
		else if(m<1)
			fputc(ch,fd);
	}
	 */

	//Single and Multi Line Comment

	int mc=0,sc=0;
	char t;
	while((ch=fgetc(fs))!=-1)
	{
		if(ch=='/')
		{
			t=fgetc(fs);
			if(t=='/')
				sc++;
			else if(t=='*')
				mc++;
			else
			{
				/*
				   fputc(ch,fd);
				   fputc(t,fd);
				 */
				
				fputc(ch,fd);
				fseek(fs,-1,SEEK_CUR);
			}
		}
		else if(ch=='\n')
		{
			fputc(ch,fd);
			sc=0;
		}
		else if(ch=='*' && mc>0)
		{
			t=fgetc(fs);
			if(t=='/' && mc>0)
				mc=0;
			else
			{
				fputc(ch,fd);
				fputc(t,fd);
			}
		}
		else if(sc==0 && mc==0)
			fputc(ch,fd);
	}
	fclose(fd);
}
