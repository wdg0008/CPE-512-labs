#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <float.h>
#include <stdbool.h>

#define MAX_PATH_SZ      256
#define MAX_LN_SZ        256
#define MAX_TIMING_RUNS  128
#define MAX_STR_SZ       128
#define NUM_MPI_IMPS     5
#define NUM_SEQ_IMPS     1
#define NUM_TOTAL_IMPS (NUM_MPI_IMPS+NUM_SEQ_IMPS)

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

int  arg_fetch(char *argout,char *strin,int argnm)
{
    int argstrt=0;
    char ch,buf[MAX_STR_SZ+1];
    int curarg= -1;
    int indx=0;
    int strin_len = strlen(strin);
    do {
        curarg++;
        /* finding starting letter of next argument */
        while (isblank(strin[indx]) && (indx < strin_len)) indx++;

        /* if end of strin is reached argnm too large */
        /* exit routine returning a "false" value     */
        if ((strin[indx]=='\0')||(strin[indx]=='\n') || (indx >= strin_len)) {
            argout[0]= '\0';
            return 0;
        }

        /* save beginning character index of argument */
        argstrt=indx;

        /* find ending character index of argument */
        while (!isblank(strin[indx]) && (indx < strin_len)) indx++;

    }  while (curarg!=argnm);
    int j=0;
    for (int i=argstrt;i<indx;++i) {
        buf[j]=strin[i];
        j=j+1;
    }
    buf[j]='\0';

    strcpy(argout,buf);

    /* success */
    return 1;
}


int main(int argc, char *argv[])
{
    FILE *file_pt[MAX_TIMING_RUNS];

    if (argc!=3) {
        printf("usage:  [timing file name] [sub dir name]\n");
        exit(1);
    }

   
    int run_cnt=0;
    char file_name[MAX_PATH_SZ+1];
    while (1) {
        sprintf(file_name,"./sync_run_%d/%s",run_cnt+1,argv[1]); 
        if ((file_pt[run_cnt]=fopen(file_name,"r"))!=NULL) run_cnt++;
        else break;
    }
    if (run_cnt==0) {
        printf("Error: no input files to open\n");
        exit(1);
    }
    char line_str[MAX_LN_SZ+1];
    char active_points[MAX_LN_SZ+1];
    char run_time[MAX_LN_SZ+1];

    FILE *fout=NULL;
    char command[MAX_STR_SZ+1];
    sprintf(command,"mkdir %s -p\n",argv[2]);
    system(command);
    sprintf(file_name,"./%s/%s",argv[2],argv[1]); 
    if ((fout=fopen(file_name,"w"))==NULL) {
        printf("Error: creating output file '%s'",file_name);
        exit(1);
    }
    fprintf(fout,"# Minimum Run Times Recorded for all runs");

    int n=0;
    double rt=0.0f;
    int n_base=0;
    bool term_flg=false;
    while (!term_flg) {
        double min_rt = DBL_MAX;
        double max_rt = DBL_MIN;
        for (int i=0;i<run_cnt;i++) {
            if (fgets(line_str,MAX_LN_SZ,file_pt[i])!=NULL) {
                arg_fetch(active_points,line_str,0);
                arg_fetch(run_time,line_str,1);
                n = atoi(active_points);
                if (i==0) { 
                    n_base=n;
                }
                else {
                    if (n!=n_base) {
                        printf("Error with Parsing timing files ");
                        printf("--Check file formats\n");
                        exit(1);
                    }
                }  
                rt = atof(run_time);
                if (min_rt>rt) min_rt=rt;
                if (max_rt<rt) max_rt=rt;
                //printf("active_points=%d run time = %f\n",n,rt);

                // printf("[%d] => %s\n",i,line_str);
            }
            else {
                term_flg=true;
                break;
            }
        }
        double delta = (max_rt-min_rt)/2;
        if (!term_flg) fprintf(fout,"%d  %f\n",n,min_rt);
        //if (!term_flg) fprintf(fout,"%d  %f  %f\n",n,min_rt+delta,delta);
    }
    //   printf("run_cnt=%d\n",run_cnt);

    /*   

    // Open all files
    for (i=0;i<argc;i++) {
    if((file_pt[i]=fopen(argv[i],"r"))==NULL) {
    printf("Cannot open '%s' file\n",argv[i]);
    exit(1);
    }
    }
    // perform vertical concat
    do {
    fl_cnt=argc-1;
    dst_line[0]='\0';
    for (i=1;i<argc;i++) {
    l_str[0]='\0';
    if (fgets(l_str,256,file_pt[i-1])!=NULL) {
    if (l_str[strlen(l_str)-1]=='\n') l_str[strlen(l_str)-1]=' ';
    else strcat(l_str," ");
    strcat(dst_line,l_st;

    }
    else {
    fl_cnt--; // mark file as not opened
    strcat(dst_line," ");
    }
    }

    // print vcat line
    if (fl_cnt!=0) {
    dst_line[strlen(dst_line)-1]='\0'; // cut off last space 
    printf("%s\n",dst_line);
    }

    } while (fl_cnt!=0);
    */
    // close all files 
    for (int i=0;i<run_cnt;i++) fclose(file_pt[i]);
    fclose(fout);

}

