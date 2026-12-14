// program reads a text file and averages the numeric value of the 
// specified column which is specified as a command line argument

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#define TRUE 1
#define FALSE 0
// isint
// returns true if string is an integer
int isint (char * num) {
   int i;
   int ret_flg = 1;
   for (i=0;i<strlen(num);i++) {
      if (!isdigit(num[i])) {
         ret_flg=0;
         break;
      }
   }
   return ret_flg;
}
/* arg_fetch:  This routine allows individual arguments    */
/* to be parsed out from a string that contains a number   */
/* of arguments separated from one another by spaces.      */
/* argout: is a string outputted by the routine containing */
/*         the separted argument.                          */
/* strin:  is the string containing a number of arguments. */
/* argnm:  is the desired argument number starting at 0    */
/*         for the first argument.                         */
/* If argument exists function returns a 1.  Otherwise a 0 */
/* is returned by the function                             */

int  arg_fetch(char argout[],char strin[],int argnm)
{
   int indx,curarg,argstrt,i,j;
   char buf[80];
   curarg= -1;
   indx=0;
   do {
      curarg++;
      /* finding starting letter of next argument */
      while (!isalpha(strin[indx])&&!isdigit(strin[indx])&&strin[indx]!='+'
         &&strin[indx]!='-'&&strin[indx]!='\0' && strin[indx]!='!'
         &&strin[indx]!='.' && strin[indx]!='#')
         indx++;
      /* if end of strin is reached argnm too large */
      /* exit routine returning a "false" value     */
      if ((strin[indx]=='\0') || (strin[indx]=='!')) {
         argout[0]='\0';
         return FALSE;
      }

      /* save beginning character of argument */
      argstrt=indx;

      /* find ending character of argument */
      while (isalpha(strin[indx])||isdigit(strin[indx])||strin[indx]=='+'
         ||strin[indx]=='-'||strin[indx]=='.'|| strin[indx]=='#')
         indx++;

   }  while (curarg!=argnm);
   j=0;
   for (i=argstrt;i<indx;++i) {
      buf[j]=strin[i];
      j=j+1;
   }
   buf[j]='\0';

   strcpy(argout,buf);

   /* success */
   return TRUE;
}

int main (int argc, char **argv) {
   char *in_file,line1[514],line2[514],arg1[80],arg2[80];
   int element_nm,col_num;
   double sum;

   if (argc!=3) {
      printf("Usage: gnu_sp [ref runtime text file] [cur runtime text file]\n");
      exit(1);
   }
   FILE* fp1 = fopen(argv[1], "r");
   if (fp1 == NULL) {
      printf("Failed to open \"%s\" file (fopen).\n",argv[1]);
      exit(1);
   }
   FILE* fp2 = fopen(argv[2], "r");
   if (fp2 == NULL) {
      printf("Failed to open \"%s\" file (fopen).\n",argv[2]);
      exit(1);
   }
   if (argc != 3) {
      if (!isint(argv[3])) {
         printf("Usage: gnu_sp [ref runtime text file] [cur runtime text file]\n");
         exit(1);
      }
   }
   sum=0.0;
   int eflag1=FALSE,eflag2=FALSE;
   do {
       while(1) {
          if (fgets(line1,513,fp1)==NULL) {
              eflag1=TRUE;
              break;
          }
          // skip line
          if (arg_fetch(arg1,line1,0))  {
             if (arg1[0]!='#') {
                 break;
             }
          }
      }
      while(1) {
          if (fgets(line2,513,fp2)==NULL) {
              eflag2=TRUE;
              break;
          }
          // skip line
          if (arg_fetch(arg2,line2,0))  {
             if (arg2[0]!='#') {
                 break;
             }
          }
      }
      int element_nm = 0;
      double ts,tp;
      while(!(eflag1 || eflag2)) {
         if (arg_fetch(arg1,line1,element_nm) && (arg_fetch(arg2,line2,element_nm++))) {
             if (element_nm!=2) printf("%s ",arg1);
             else {
                 ts=atof(arg1);
                 tp=atof(arg2);
                 printf("%f ",ts/tp);
             }
         }
         else {
             printf("\n");
             break;
         }
      }
   } while (!(eflag1 || eflag2));
}   

