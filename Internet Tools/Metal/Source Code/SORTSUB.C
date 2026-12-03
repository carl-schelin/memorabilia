/* []---------------------------------------------------------------------[] */
/* |            SortSub.c: Sorting Routines for Subject Lists.             | */
/* |                                                                       | */
/* |             The SortSub.c source code and concepts are                | */
/* |      Copyright (C) 1995 by Carl Schelin, All Rights Reserved          | */
/* |                                                                       | */
/* []---------------------------------------------------------------------[] */

#define __SORTSUBJECT__

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <TcxlDef.H>

#include "..\Back\Swap.h"
#include "Main.H"

VOID FormatSubject(NOARG)
{
    FILE *ioSubject, *ioOutput;
    ChrT readSubject[COMBUFSIZE];
    ChrT temp[COMBUFSIZE];
    ChrT article[15];
    IntT j;

    sprintf(temp, "%s.Fmt", Newsrc);
    ioOutput = fopen(temp, "w");

    sprintf(BuildLine, "%s.%s", Root, CurGroup);
    sprintf(temp, "%s.Lst", Newsrc);
    CheckPath(BuildLine, temp);
    ioSubject = fopen(BuildLine, "r");

    KillSubjectLine(KF_OPEN, "");

    PrtStatus("Build Reformatted Subject List...");
    while (fgets(readSubject, COMBUFSIZE, ioSubject) != NULL) {
        readSubject[strlen(readSubject)-1] = '\0';
        if (!KillSubjectLine(KF_TESTLOCAL, readSubject)) { 
            for (j = 0; j < (IntT)strlen(readSubject); j++) {
                if (readSubject[j] == 0xFB)
                    readSubject[j]  = 0x20;
                if (readSubject[j] == 0x20)
                    break;
            }
            sscanf(readSubject, "%s", article);
            if (strnicmp(readSubject + strlen(article) + 2, " Re:", 4) == 0)
                sprintf(temp, "%10s %s", article, readSubject + strlen(article) + 3);
            else
                sprintf(temp, "%10s     %s", article, readSubject + strlen(article) + 3);
            fprintf(ioOutput, "%s\n", temp);
        }
    }
    fclose(ioSubject);
    fclose(ioOutput);
    KillSubjectLine(KF_CLOSE, "");
}

IntT KillSubjectLine(IntT KillFlag, ChrP Data)
{
LCL FILE *ioKillfile, *ioGlobal;
    ChrT killit[COMBUFSIZE];
    ChrT temp[COMBUFSIZE];
    IntT killline;

    switch (KillFlag) {
        case KF_OPEN :
            PrtStatus("Open the killfile");
            sprintf(BuildLine, "%s.%s", Root, CurGroup);
            sprintf(temp, "%s.Kil", Newsrc);
            CheckPath(BuildLine, temp);
            PrtStatus(BuildLine);
            ioKillfile = fopen(BuildLine, "r");
            CheckPath(Root, temp);
            ioGlobal = fopen(BuildLine, "r");
            killline = FALSE;
            break;

        case KF_TESTLOCAL :
            killline = FALSE;
            if (ioKillfile != NULL) {
                while (fgets(killit, COMBUFSIZE, ioKillfile) != NULL) {
                    killit[strlen(killit)-1] = '\0';
                    if (strstr(Data, killit) != NULL) {
                        killline = TRUE;
                        break;
                    }
                }
                rewind(ioKillfile);
            }
            break;

        case KF_TESTGLOBAL :
            killline = FALSE;
            if (ioGlobal != NULL) {
                while (fgets(killit, COMBUFSIZE, ioGlobal) != NULL) {
                    killit[strlen(killit)-1] = '\0';
                    if (strstr(Data, killit) != NULL) {
                        killline = TRUE;
                        break;
                    }
                }
                rewind(ioGlobal);
            }
            break;

        case KF_CLOSE :
            PrtStatus("Close the Killfiles");
            if (ioKillfile != NULL) {
                PrtStatus("Killfile Closed");
                fclose(ioKillfile);
            }
            if (ioGlobal != NULL) {
                PrtStatus("Global Killfile Closed");
                fclose(ioGlobal);
            }
            killline = FALSE;
            break;
    }

    return killline;
}

/* -SplitSubject--------------
   Input:   Width to cut from the start of the string.
   Returns: The number of files created.
*/ 

IntT SplitSubject(NOARG)
{
    FILE *ioSubject, *ioOutput;
    ChrT readSubject[COMBUFSIZE];
    ChrT temp[COMBUFSIZE];
    LngT fileLength = 0L;
    IntT NumFiles = 0;

    sprintf(temp, "%s.P00", Newsrc);
    ioOutput = fopen(temp, "w");

    sprintf(temp, "%s.Fmt", Newsrc);
    if ((ioSubject = fopen(temp, "r")) != NULL) {
        PrtStatus("Split Formatted file into separate lists...");
        while (fgets(readSubject, COMBUFSIZE, ioSubject) != NULL) {
            readSubject[strlen(readSubject)-1] = '\0';
            if ((strlen(readSubject) + fileLength) > 20000L) {
                PrtStatus("On to next block of files...");
                fclose(ioOutput);
                NumFiles++;
                sprintf(temp, "%s.P%02d", Newsrc, NumFiles);
                ioOutput = fopen(temp, "w");
                fileLength = 0L;
            }
            fileLength += strlen(readSubject);
            strcpy(temp, readSubject);
            temp[15] = '\0';
            fprintf(ioOutput, "%s%s\n", readSubject + 15, temp);
        }
        fclose(ioSubject);
    }
    fclose(ioOutput);
    if (!LogErrors) {
        sprintf(temp, "%s.Fmt", Newsrc);
        unlink(temp);
    }

    return NumFiles + 1;
}

VOID SortSubject(IntT NumFiles)
{
    IntT j;
    ChrT temp[80];
    IntT SwapErr;
    ChrT ExecErr;
    ChrP CommandShell;

    CommandShell = getenv("COMSPEC");
    for (j = 0; j < NumFiles; j++) {
        sprintf(temp, "/c Sort < %s.P%02d > %s.R%02d", Newsrc, j, Newsrc, j);
        PrtStatus(temp);
        sprintf(Message, "%s\\Metal.Swp", TempDir);
        SwapErr = swap(CommandShell, temp, &ExecErr, Message);
        if (SwapErr == SWAP_NO_SHRINK)
            PrtStatus("Unable to shrink Dos memory");
        if (SwapErr == SWAP_NO_SAVE)
            PrtStatus("Unable to Save to XMS/EMS/Disk");
        if (SwapErr == SWAP_NO_EXEC) {
            PrtStatus("Unable to Execute new Program");
            switch (ExecErr) {
                case BAD_FUNC :
                    PrtStatus("Bad DOS function number--unlikely");
                    break;

                case FILE_NOT_FOUND :
                    PrtStatus("File not found--couldn't find program_name");
                    break;

                case ACCESS_DENIED :
                    PrtStatus("Access denied--couldn't open program_name");
                    break;

                case NO_MEMORY :
                    PrtStatus("Insufficient memory to run program_name");
                    break;

                case BAD_ENVIRON : 
                    PrtStatus("Invalid environment segment--unlikely");
                    break;

                case BAD_FORMAT :
                    PrtStatus("Format invalid--unlikely");
                    break;
            }
        }
        if (SwapErr != SWAP_OK) {
            sprintf(Message, "%s %s", CommandShell, temp);
            if (system(Message) == -1)
                MessageWindow(" Unable to load the Command Processor!", HLP_COMMAND);
        }
        DisplayTime();
        if (!LogErrors) {
            sprintf(temp, "%s.P%02d", Newsrc, j);
            unlink(temp);
        }
    }
}

VOID BuildSortedList(IntT NumFiles)
{
    FILE *ioInput, *ioOutput, *ioTest;
    ChrT readFirst[COMBUFSIZE];
    ChrT readNext[COMBUFSIZE];
    ChrT temp[128];
    IntT j;

    PrtStatus("Build first main subject...");
    sprintf(temp, "%s.R00", Newsrc);
    ioInput = fopen(temp, "r");
    sprintf(temp, "%s.T00", Newsrc);
    ioOutput = fopen(temp, "w");
    while ((fgets(readFirst, COMBUFSIZE, ioInput)) != NULL)
        fputs(readFirst, ioOutput);
    fclose(ioOutput);
    fclose(ioInput);
    if (!LogErrors) {
        sprintf(temp, "%s.R00", Newsrc);
        unlink(temp);
    }
    
    if (NumFiles > 1) {  /* if there is more than one file, start build */
        for (j = 1; j < NumFiles; j++) {
            PrtStatus("More than one, on to the next file...");
            sprintf(temp, "%s.R%02d", Newsrc, j);
            if ((ioInput = fopen(temp, "r")) == NULL) {
                break;
            }

            sprintf(temp, "%s.T%02d", Newsrc, j - 1);
            if ((ioTest = fopen(temp, "r")) == NULL) {
                break;
            }

            sprintf(temp, "%s.T%02d", Newsrc, j);
            if ((ioOutput = fopen(temp, "w")) == NULL) {
                break;
            }

            fgets(readFirst, COMBUFSIZE, ioInput);
            fgets(readNext, COMBUFSIZE, ioTest);
            for (;;) {
                if (stricmp(readFirst, readNext) < 0) {
                    fputs(readFirst, ioOutput);
                    fgets(readFirst, COMBUFSIZE, ioInput);
                    if (feof(ioInput)) {
                        fputs(readNext, ioOutput);
                        while ((fgets(readNext, COMBUFSIZE, ioTest)) != NULL)
                            fputs(readNext, ioOutput);
                        break;
                    }
                }
                if (stricmp(readFirst, readNext) >= 0) {
                    fputs(readNext, ioOutput);
                    fgets(readNext, COMBUFSIZE, ioTest);
                    if (feof(ioTest)) {
                        fputs(readFirst, ioOutput);
                        while ((fgets(readFirst, COMBUFSIZE, ioInput)) != NULL)
                            fputs(readFirst, ioOutput);
                        break;
                    }
                }
            }
            fclose(ioTest);
            fclose(ioInput);
            fclose(ioOutput);
            if (!LogErrors) {
                sprintf(temp, "%s.R%02d", Newsrc, j);
                unlink(temp);
                sprintf(temp, "%s.T%02d", Newsrc, j - 1);
                unlink(temp);
            }
        }
    }
}

VOID BuildSubject(IntT NumFiles)
{
    FILE *ioSubject, *ioOutput, *ioOld;
    ChrT readSubject[COMBUFSIZE];
    ChrT temp[COMBUFSIZE];
    ChrT article[15];
    ChrT read[15];
    ChrT reply[15];
    ChrT check;

    sprintf(BuildLine, "%s.%s", Root, CurGroup);
    sprintf(temp, "%s.Lst", Newsrc);
    CheckPath(BuildLine, temp);
    ioOutput = fopen(BuildLine, "w");

    sprintf(BuildLine, "%s.%s", Root, CurGroup);
    sprintf(temp, "%s.Old", Newsrc);
    CheckPath(BuildLine, temp);
    ioOld = fopen(BuildLine, "r");
    
    sprintf(temp, "%s.T%02d", Newsrc, NumFiles - 1);
    PrtStatus("All Done, rebuild the master Subject List file...");
    if ((ioSubject = fopen(temp, "r")) != NULL) {
        while (fgets(readSubject, COMBUFSIZE, ioSubject) != NULL) {
            readSubject[strlen(readSubject)-1] = '\0';
            strcpy(temp, readSubject);
            /* "(no subject)62128    8 Don Booth            " = readSubject */
            /*  ^  strlen  ^\0                                = temp */
            /*              ^    (width + 16) bytes         ^  */
            /*              ^ = readSubject + strlen(readSubject) */

            temp[strlen(readSubject) - (15)] = '\0'; /* subject line */
            sscanf(readSubject + strlen(temp), "%s %s", article, reply);
            if (stricmp(reply, "Re:") == 0)
                strcat(reply, " ");
            else
                reply[0] = '\0';
            check = 0x20;
            if (ioOld != NULL) {
                while (fgets(read, 15, ioOld) != NULL) {
                    read[strlen(read)-1] = '\0';
                    if (strcmp(article, read) == 0) {
                        check = 0xFB;
                        break;
                    }
                }
                rewind(ioOld);
            }
            if (readSubject[strlen(readSubject) - 3] == ' ')
                readSubject[strlen(readSubject) - 4] = '\0';
            fprintf(ioOutput, "%s %c %s%s\n", article, check, reply, temp);
        }
        fclose(ioSubject);
    }
    if (ioOld != NULL)
        fclose(ioOld);
    fclose(ioOutput);
    if (!LogErrors) {
        sprintf(temp, "%s.T%02d", Newsrc, NumFiles - 1);
        unlink(temp);
    }
}

VOID UpdateOldList(BytT Flag, ChrP Article)
{
    FILE *ioOld;
LCL LngT Articles[MAXGROUPS];
LCL IntT numarticles;
    ChrT temp[25];
    LngT currentarticle;
    IntT flag = FALSE;
    IntT j;
    IntT maxreached;
    ChrP CommandShell;
    IntT SwapErr;
    ChrT ExecErr;
    ChrP endptr;

    PrtStatus("Starting UpdateOldList()");
    switch (Flag) {
        case UL_SORTLIST :
            PrtStatus("Sort List");
            sprintf(BuildLine, "%s.%s", Root, CurGroup);
            sprintf(temp, "%s.Old", Newsrc);
            CheckPath(BuildLine, temp);
            CommandShell = getenv("COMSPEC");
            sprintf(temp, "/c Sort < %s > %s.Srt", BuildLine, Newsrc);
            PrtStatus(temp + 3);
            sprintf(Message, "%s\\Metal.Swp", TempDir);
            SwapErr = swap(CommandShell, temp, &ExecErr, Message);
            if (SwapErr != SWAP_OK) {
                sprintf(Message, "%s %s", CommandShell, temp);
                if (system(Message) == -1)
                    MessageWindow(" Unable to load the Command Processor!", HLP_COMMAND);
            }
            if (unlink(BuildLine) == -1)
                PrtStatus("unlink returned an error");
            PrtStatus(BuildLine);
            sprintf(temp, "%s.Srt", Newsrc);
            rename(temp, BuildLine);
            break;

        case UL_OPEN :
            PrtStatus("Open List file and read in data");
            sprintf(BuildLine, "%s.%s", Root, CurGroup);
            sprintf(temp, "%s.Old", Newsrc);
            CheckPath(BuildLine, temp);
            PrtStatus(BuildLine);
            j = 0;
            numarticles = 0;
            if ((ioOld = fopen(BuildLine, "r")) != NULL) {
                maxreached = FALSE;
                PrtStatus("Loop and check the articles");
                while (fgets(temp, 20, ioOld) != NULL) {
                    sscanf(temp, "%ld", &Articles[j++]);
                    if (j > MAXGROUPS) {
                        maxreached = TRUE;
                        j = 0;   /* this lets us use the newest articles */
                    }
                }
                numarticles = j;
                fclose(ioOld);
                PrtStatus("close");
                if (maxreached) {
                    numarticles = MAXGROUPS;
                    MessageWindow(" You have reached the limit of old articles", HLP_MAXOLDS);
                }
            }
            break;

        case UL_TEST : 
            PrtStatus("Test data against list");
            currentarticle = strtol(Article, &endptr, 10);
            flag = FALSE;
            if (numarticles > 0) {
                PrtStatus("we have articles");
                for (j = 0; j < numarticles; j++)
                    if (Articles[j] == currentarticle) {
                        flag = TRUE;
                        PrtStatus("found it");
                        break;
                    }
                if (!flag) {
                    PrtStatus("Since didn't find the article, add it to the list");
                    if ((ioOld = fopen(BuildLine, "a+")) != NULL) {
                        fprintf(ioOld, "%s\n", Articles);
                        fclose(ioOld);
                    }
                    PrtStatus("ok, now mark the subject name field");
                    for (j = 0; j < (IntT)strlen(SubjectName[MemICur(MOD_SUBJECTS)]); j++)
                        if (SubjectName[MemICur(MOD_SUBJECTS)][j] == ' ') {
                            SubjectName[MemICur(MOD_SUBJECTS)][j+1] = 0xFB;
                            break;
                        }
                }
            }
            break;

        case UL_CLOSE :
            break;
    }
}

