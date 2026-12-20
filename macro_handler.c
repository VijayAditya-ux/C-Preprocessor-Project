#include "header.h"

void macro(FILE *fs)
{
	char s[100], m[]="#define";
	int c=0;
	
	// Count a total macro in file
	while(fgets(s,sizeof(s),fs))
		if(strncmp(s,m,7)==0)
			c++;
			
	rewind(fs);
	
	// Allocate DMA for macros
	mcr **p=malloc(sizeof(mcr*)*c);
	if(p==NULL)
	{
		printf("Memory Not Allocated\n");
		return;
	}
	
	int i,j=0,mc=0,k=0,n,x;
	char *f;
	for(i=0;i<c;i++)
		p[i]=malloc(sizeof(mcr));
		
	// Store macro in structure
	while(fgets(s,sizeof(s),fs))
	{
		f=s;
		if(strncmp(f,m,7)==0)
		{
			f=f+strlen(m);
			mc=0;
			j=0;
			
			//Store macro name
			while(*f==' ' || *f=='\t')       //skip space to start macro name
				f++;
			/*
			   while(*f!=' ' && *f!='\n')       //store macro name in structure
			   {
			   p[k]->mn[j++]=*f;
			   f++;
			   }
			 */
			while(*f != '(' && *f != ' ' && *f != '\n')
			{
				p[k]->mn[j++]=*f;
				f++;
			}
			p[k]->mn[j]='\0';
			
			// Store macro name
			while(*f != '(' && *f != ' ' && *f != '\n')
			{
				p[k]->mn[j++]=*f;
				f++;
			}
			p[k]->mn[j]='\0';
			
			//Count and store Macro with Arguments
			p[k]->ac = 0;
			if(*f == '(')
			{
				f++;
				while(*f != ')')
				{
					j = 0;
					while(*f == ' ' || *f == '\t' || *f == ',')
						f++;
						
					while(*f != ',' && *f != ')' && *f != '\0')
					{
						if(j < 29)
							p[k]->arg[p[k]->ac][j++] = *f;
						f++;
					}
					p[k]->arg[p[k]->ac][j] = '\0';
					
					if(p[k]->ac < 9)
						p[k]->ac++;
				}
				f++;
			}
			
			j=0;
			while(*f==' ' || *f=='\t')      // Skip spaces to start macro body
				f++;
				
			//Store macro body
			while(1)
			{
				n=strlen(f);         //check length upto macro body
				if(f[n-1]=='\n')     //remove \n in lines
					n--;
				if(f[n-1]=='\\')       //Check multi-line macro (\) and store 
				{
					n--;
					for(x=0;x<n;x++)
						p[k]->mb[j++]=f[x];
					if(fgets(s, sizeof(s), fs) == NULL)       //check macro second line
						break;
					f=s;
					while(*f == ' ')       //skip the spaces
						f++;
				}
				else             //Store a simpal macro
				{
					for(x=0;x<n;x++)
						p[k]->mb[j++]=f[x];
					break;
				}
			}
			p[k]->mb[j]='\0';
			k++;
		}
	}
	
	//print stored macros
	/*
	for(i=0;i<k;i++)
	{
		printf("Macro Name: %s\n",p[i]->mn);
		printf("Macro Body: %s\n\n",p[i]->mb);
	}*/
	
	// Macro Replacement Logic
	FILE *fd = fopen("op.i", "w");
	if(fd == NULL)
	{
		printf("File Not Opened\n");
		return;
	}
	rewind(fs);
	
	char word[100];
	char args[10][100];
	char temp[100];
	char *q, *t;
	int a, b, z;
	
	while(fgets(s,sizeof(s),fs))
	{
		f = s;
		while(*f == ' ' || *f == '\t')
			f++;
		// Skip #define lines and their continuation lines
		if(strncmp(f,"#define",7) == 0)
		{
			while(strchr(s,'\\'))
				if(fgets(s,sizeof(s),fs) == NULL)
					break;
			continue;
		}
		f=s;
		
		while(*f)
		{
			if((*f>='A' && *f<='Z') || (*f>='a' && *f<='z') || (*f>='0' && *f<='9') | *f=='_')
			{
				j = 0;
				//Find and store Word
				while((*f>='A' && *f<='Z') || (*f>='a' && *f<='z') || (*f>='0' && *f<='9') || *f=='_')
				{
					if(j < 99)
						word[j++] = *f;
					f++;
				}
				word[j] = '\0';
				
				// Search macro name
				for(a = 0; a < k; a++)
				{
					if(strcmp(word,p[a]->mn) == 0)
						break;
				}
				
				if(a < k)
				{
					// Macro without arguments
					if(p[a]->ac == 0)
						fputs(p[a]->mb,fd);
						
					// Macro with arguments
					else
					{
						q = f;
						while(*q == ' ' || *q == '\t')
							q++;
							
						if(*q == '(')
						{
							q++;
							z = 0;
							j = 0;
							
							// Read Macro arguments
							while(*q && *q != ')')
							{
								if(*q == ',')
								{
									args[z][j] = '\0';
									z++;
									j = 0;
								}
								else if(j < 99)
									args[z][j++] = *q;
								q++;
							}
							
							args[z][j] = '\0';
							z++;
							
							// Check argument Count
							if(*q == ')' && z == p[a]->ac)
							{
								t = p[a]->mb;
								
								// Replace Macro arguments
								while(*t)
								{
									if((*t>='A' && *t<='Z') || (*t>='a' && *t<='z') || *t == '_')
									{
										j = 0;
										while((*t>='A' && *t<='Z') || (*t>='a' && *t<='z') || (*t>='0' && *t<='9') || *t == '_')
										{
											if(j < 99)
												temp[j++] = *t;
											t++;
										}
										temp[j]='\0';
										for(b = 0; b < p[a]->ac; b++)
										{
											if(strcmp(temp,p[a]->arg[b]) == 0)
												break;
										}
										if(b < p[a]->ac)
											fputs(args[b],fd);
										else
											fputs(temp,fd);
									}
									else
									{
										fputc(*t,fd);
										t++;
									}
								}
								f = q + 1;
							}
							else
								fputs(word,fd);
						}
						else
							fputs(word,fd);
					}
				}
				else
					fputs(word,fd);
			}
			else
			{
				fputc(*f,fd);
				f++;
			}
		}
	}
	fclose(fd);
	
	// Free DMA memory
	for(i=0;i<c;i++)
	{
		free(p[i]);
		p[i]=0;
	}
	
	free(p);
	p=0;
}
