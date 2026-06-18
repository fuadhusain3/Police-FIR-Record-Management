#include<stdio.h>
#include<stdlib.h>
#include<conio.h>
#include<string.h>

void addrecord();
void viewrecord();
void searchrecord();
void deleterecord();
void login();

struct record
{
	char id[10];
    char name[30];
    char age[6];
    char gender[10];
    char crime[40];
    char court[20];
	char act[20]; 
    char punishment[50];
    char faddress[20]; 
    char fir[20];
    char datearr[20];
} a;

int main()
{
	login();
    int ch;
    printf("\n\n\t******************************************\n");
    printf("\t   -|| POLICE FIR RECORD MANAGEMENT ||-\n");
    printf("\t******************************************\n");

while(1)
	{
		printf("\n\n\t\t::MAIN MENU::");
        printf("\n\n\t\tADD FIR RECORD\t[ENTER-1]");
        printf("\n\t\tSEARCH RECORD\t[ENTER-2]");
        printf("\n\t\tLIST RECORD\t[ENTER-3]");
		printf("\n\t\tDELETE RECORD\t[ENTER-4]");
        printf("\n\t\tEXIT\t\t[ENTER-5]");
        printf("\n\n\t=> ENTER YOUR CHOICE:");
        scanf("%d",&ch);
        
        switch(ch)
        {
		case 1:
            addrecord();
            break;
        case 2:
            searchrecord();
            break;
		case 3:
            viewrecord();
            break;
        case 4:
            deleterecord();
            break;
        case 5:
        	system("cls");
            getch();
            exit(0);
        default:
            printf("\nYOU ENTERED WRONG CHOICE.");
            printf("\nPRESS ANY KEY TO TRY AGAIN");
            getch();
            break;
        }
        system("cls");
    }
    return 0;
}

void addrecord( )   //ADDING FUNCTION
{
    system("cls");
    FILE *fp ;
    char another = 'Y',id[10];
    char filename[30];
    int choice;

    printf("\n\n\t\t***************************************\n");
    printf("\t\t\t  -|| ADD RECORDS ||-");
    printf("\n\t\t***************************************\n");
    printf("\n\n\tENTER FIRST NAME OF CONVICT(To Check whether record exists or not): ");
    fflush(stdin);
    gets(filename);

    fp = fopen ("Police-records", "ab+" ) ;

    if ( fp == NULL )
    {
        fp=fopen("Police-records","wb+");
        if(fp==NULL)
        {
            printf("\nSYSTEM ERROR...");
            printf("\nPRESS ANY KEY TO EXIT");
            getch();
            return ;
        }
    }
	while ( another == 'Y'|| another=='y' )
    {
        choice=0;
        fflush(stdin);
		printf ( "\tENTER CONVICT CODE(To check whether it matches or not): ");
        scanf("%s",id);
        
		rewind(fp);

        while(fread(&a,sizeof(a),1,fp)==1)
        {
            if(strcmp(a.id,id)==0)
            {
                printf("\n\tTHE RECORD ALREADY EXISTS.\n");
                choice=1;
            }
        }
        
        if(choice==0)
        {
            strcpy(a.id,id);

            printf("\n\tENTER NAME OF CONVICT: ");
            fflush(stdin);
            gets(a.name);
            
			printf("\tENTER SEX: ");
            gets(a.gender);
            fflush(stdin);

            printf("\tENTER AGE: ");
            gets(a.age);
            fflush(stdin);

            printf("\tENTER CRIME: ");
            gets(a.crime);
            fflush(stdin);
                  
            printf("\tENTER COURT: ");
            gets(a.court);
            fflush(stdin);
            
            printf("\tACT(under which convicted): ");
            gets(a.act);
            fflush(stdin);
            
            printf("\tENTER CONVICTION: ");
            gets(a.punishment);
            fflush(stdin);
            
            printf("\tCOMPLETE ADDRESS OF POLICE STATION: ");
            gets(a.faddress);
            fflush(stdin);
            
            printf("\tENTER FIR NUMBER: ");
            gets(a.fir);
            fflush(stdin);
            
            printf("\tENTER DATE OF ARREST: ");
            gets(a.datearr);
            
            fwrite ( &a, sizeof ( a ), 1, fp ) ;
            printf("\nYOUR RECORD IS ADDED...\n");
        }
        printf ( "\n\tADD ANOTHER RECORD...(Y/N) \t" ) ;
        fflush ( stdin ) ;
        another = getch( ) ;
    }
    fclose ( fp ) ;
    printf("\n\n\tPRESS ANY KEY TO EXIT...");
    getch();
}

void searchrecord( )   //SEARCHING FUNCTION
{
	system("cls");
    FILE *fp ;
	char id[16],choice,filename[14];
    int ch;

    printf("\n\n\t\t***************************************\n");
    printf("\t\t\t-|| SEARCH RECORDS ||-");
    printf("\n\t\t***************************************\n\n");

    do
	{
		printf("\n\tENTER THE PRISONER NAME TO BE SEARCHED:");
        fflush(stdin);
        gets(filename);
        
        fp = fopen ( "Police-records", "rb" ) ;
      
    		printf("\nENTER CONVICT CODE:");
            gets(id);
            system("cls");
            printf("\nTHE WHOLE RECORD IS:");
 
            while ( fread ( &a, sizeof ( a ), 1, fp ) == 1 )
         
          if(strcmpi(a.id,id)==0)
               { printf("\n");
                printf("\nCONVICT'S NAME IS: %s",a.name);
                printf("\nCONVICT'S GENDER IS: %s",a.gender);
                printf("\nCONVICT'S AGE IS: %s",a.age);
                printf("\nCONVICT'S CRIME IS: %s",a.crime);
                printf("\nCOURT IS: %s",a.court);
                printf("\nACT IS: %s",a.act);
                printf("\nPRISONER'S CONVICTION IS: %s",a.punishment);
                printf("\nADDRESS OF POLICE STATION: %s",a.faddress);
                printf("\nFIR NUMBER IS: %s",a.fir);
                printf("\nARRESTED DATE: %s",a.datearr);
                printf("\n");
            }
        
        printf("\n\nWOULD YOU LIKE TO CONTINUE VIEWING...(Y/N):");
        fflush(stdin);

        scanf("%c",&choice);
    }
  while(choice=='Y'||choice=='y');

    fclose ( fp) ;
	getch();
    return ;
getch();
}

void viewrecord()   //VIEWING FUNCTION
{
    system("cls");
    FILE *fp;
    //struct record a;
    char filename[30];
    
    printf("\n\n\t\t***************************************\n");
    printf("\t\t\t -|| LIST RECORDS ||-");
    printf("\n\t\t***************************************\n");
    
    fp=fopen("Police-records","rb");
    rewind(fp);
    while((fread(&a,sizeof(a),1,fp))==1)
    {
        printf("\n\n\t\t::PRESS ENTER TO VIEW MORE RECORDS!::\n");
        printf("\nCONVICT'S NAME IS: %s",a.name);
        printf("\nCONVICT'S SEX IS: %s",a.gender);
        printf("\nCONVICT'S AGE IS: %s",a.age);
        printf("\nCONVICT'S CRIME IS: %s",a.crime);
        printf("\nCOURT IS: %s",a.court);
        printf("\nACT: %s",a.act);
        printf("\nCONVICT'S CONVICTION IS: %s",a.punishment);
        printf("\nADDRESS OF POLICE STATION: %s",a.faddress);
        printf("\nFIR NUMBER: %s",a.fir);
        printf("\nARRESTED DATE: %s",a.datearr);
        getch();
    }
    fclose(fp);
	getch();
}

void deleterecord( )   //DELETING FUNCTION
{
    system("cls");
    FILE *fp,*ft ;
    struct record file ;
    char filename[15],another = 'Y' ,id[16];;
    int choice,check;
    int j=0;
    char pass[8];

    printf("\n\n\t\t***************************************\n");
    printf("\t\t\t-|| DELETE RECORDS ||-");
    printf("\n\t\t***************************************\n\n");
    
    printf("\nENTER PASSWORD\n");
    int i;
    for(  i=0;i<4;i++)
    {
    	pass[i]=getch();
    	printf("*");
	}
	if (strcmpi(pass,"pass")==0)
	{
     printf("\n\t\t*ACCESS GRANTED*\n\n");
   
   while ( another == 'Y' || another == 'y' )
    {
    	printf("\n\tENTER THE NAME OF CONVICT TO BE DELETED:");
		fflush(stdin);
        gets(filename);
        fp = fopen ("Police-records", "rb" ) ;
        if ( fp == NULL )
                {
                    printf("\nTHE FILE DOES NOT EXIST");
                    printf("\nPRESS ANY KEY TO GO BACK.");
                    getch();
                    return ;
				}
				ft=fopen("temp","wb");
				
				if(ft==NULL)
                {
                	printf("\nSYSTEM ERROR");
                    printf("\nPRESS ANY KEY TO GO BACK");
                    getch();
                    return ;
                }
                printf("\n\tENTER THE ID OF RECORD TO BE DELETED:");
                fflush(stdin);
                gets(id);

        		while(fread(&file,sizeof(file),1,fp)==1)
                {
                    if(strcmp(file.id,id)!=0)

                        fwrite(&file,sizeof(file),1,ft);
                }
        fclose(ft);
        fclose(fp);
        remove("Police-records");
        rename("temp","Police-records");
        printf("\nDELETED SUCCESFULLY...");
        getch();

        printf("\n\tDO YOU LIKE TO DELETE ANOTHER RECORD.(Y/N):");
        fflush(stdin);
        scanf("%c",&another);
    }
    printf("\n\n\tPRESS ANY KEY TO EXIT...");

    getch();
}
	else
	{
		printf("\nSorry!Invalid password\n");
		exit(0);
	}
}
void login()
{
	int a=0,i=0;
    char uname[10],c=' '; 
    char pword[10],code[10];
    char user[10]="user";
    char pass[10]="pass";
    do
{
    printf("\n  ======================||  LOGIN FORM  ||======================  \n");
    printf(" \n                       ENTER USERNAME:-");
	scanf("%s", &uname); 
	printf(" \n                       ENTER PASSWORD:-");
	while(i<10)
	{
	    pword[i]=getch();
	    c=pword[i];
	    if(c==13) break;
	    else printf("*");
	    i++;
	}
	pword[i]='\0';

	i=0;

	if(strcmp(uname,"user")==0 && strcmp(pword,"pass")==0)
	{
	printf("  \n\n\n    WELCOME TO POLICE FIR RECORD MANAGEMENT SYSTEM !! YOUR LOGIN IS SUCCESSFUL");
	printf("\n\n\n\t\t\tPress any key to continue...");
	getch();
	break;
	}
	else
	{
		printf("\n        SORRY !!!!  LOGIN IS UNSUCESSFUL");
		a++;
		
		getch();
		system("cls");
	}
}
	while(a<=2);
	if (a>2)
	{
		printf("\nSorry you have entered the wrong username and password for four times!!!");
		getch();
		}
		system("cls");	
}
