#define __SORTGROUPS__

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <TcxlDef.H>

#include "..\Back\Swap.h"
#include "Main.H"

VOID FormatGroup(NOARG)
{
    FILE *ioOutput;
    IntT j;

    CheckPath(TempDir, "Group.Mnu");
    ioOutput = fopen(BuildLine, "w");

    PrtStatus("Build Reformatted Group List...");
    for (j = 0; j < MemItms(MOD_NEWSRC); j++) {
        fprintf(ioOutput, "%s%c %04d\n", GrpNam(j) + 2, GrpSubd(j) ? ':' : '!', j);
    }
    fclose(ioOutput);
}

IntT KillGroupLine(IntT KillFlag, ChrP Data)
{
LCL FILE *ioGlobal;
    ChrT killit[COMBUFSIZE];
    ChrT temp[COMBUFSIZE];
    IntT killline;

    switch (KillFlag) {
        case KF_OPEN :
            PrtStatus("Open the killfile");
            sprintf(temp, "%s.GKl", Newsrc);
            CheckPath(Root, temp);
            ioGlobal = fopen(BuildLine, "r");
            killline = FALSE;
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
                if (!killline) {
                    PrtStatus(killit);
                    PrtStatus(Data);
                }
                rewind(ioGlobal);
            }
            break;

        case KF_CLOSE :
            PrtStatus("Close the Killfiles");
            if (ioGlobal != NULL) {
                PrtStatus("Global Killfile Closed");
                fclose(ioGlobal);
            }
            killline = FALSE;
            break;
    }

    return killline;
}

/* -SplitGroup--------------
   Input:   Width to cut from the start of the string.
   Returns: The number of files created.
*/ 

IntT SplitGroup(NOARG)
{
    FILE *ioGroup, *ioOutput;
    ChrT readGroup[COMBUFSIZE];
    ChrT temp[COMBUFSIZE];
    LngT fileLength = 0L;
    IntT NumFiles = 0;

    ioOutput = fopen("Group.Sp0", "w");

    CheckPath(TempDir, "Group.Mnu");
    if ((ioGroup = fopen(BuildLine, "r")) != NULL) {
        PrtStatus("Split Formatted file into separate lists...");
        while (fgets(readGroup, COMBUFSIZE, ioGroup) != NULL) {
            if ((strlen(readGroup) + fileLength) > 40000L) {
                PrtStatus("On to next block of files...");
                fclose(ioOutput);
                NumFiles++;
                sprintf(temp, "Group.Sp%d", NumFiles);
                ioOutput = fopen(temp, "w");
                fileLength = 0L;
            }
            fileLength += strlen(readGroup);
            fprintf(ioOutput, "%s", readGroup);
        }
        fclose(ioGroup);
    }
    fclose(ioOutput);
    if (!LogErrors) {
        CheckPath(TempDir, "Group.Mnu");
        unlink(BuildLine);
    }

    return NumFiles + 1;
}

VOID SortGroup(IntT NumFiles)
{
    IntT j;
    ChrT temp[80];
    IntT SwapErr;
    ChrT ExecErr;
    ChrP CommandShell;

    CommandShell = getenv("COMSPEC");
    for (j = 0; j < NumFiles; j++) {
        sprintf(temp, "/c Sort < Group.Sp%d > Group.Sr%d", j, j);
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
        if (!LogErrors) {
            sprintf(temp, "Group.Sp%d", j);
            unlink(temp);
        }
    }
}

VOID BuildSortedGroupList(IntT NumFiles)
{
    FILE *ioInput, *ioOutput, *ioTest;
    ChrT readFirst[COMBUFSIZE];
    ChrT readNext[COMBUFSIZE];
    ChrT temp[128];
    IntT j;

    PrtStatus("Build first main group...");
    ioInput = fopen("Group.Sr0", "r");
    ioOutput = fopen("Group.Ts0", "w");
    while ((fgets(readFirst, COMBUFSIZE, ioInput)) != NULL)
        fputs(readFirst, ioOutput);
    fclose(ioOutput);
    fclose(ioInput);
    if (!LogErrors)
        unlink("Group.Sr0");
    
    if (NumFiles > 1) {  /* if there is more than one file, start build */
        for (j = 1; j < NumFiles; j++) {
            PrtStatus("More than one, on to the next file...");
            sprintf(temp, "Group.Sr%d", j);
            if ((ioInput = fopen(temp, "r")) == NULL) {
                break;
            }

            sprintf(temp, "Group.Ts%d", j - 1);
            if ((ioTest = fopen(temp, "r")) == NULL) {
                break;
            }

            sprintf(temp, "Group.Ts%d", j);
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
                sprintf(temp, "Group.Sr%d", j);
                unlink(temp);
                sprintf(temp, "Group.Ts%d", j - 1);
                unlink(temp);
            }
        }
    }
}

VOID BuildNewGroup(IntT NumFiles)
{
    FILE *ioGroup, *ioOutput;
    ChrT readGroup[COMBUFSIZE];
    ChrT temp[COMBUFSIZE];

    CheckPath(TempDir, "Group.Mnu");
    ioOutput = fopen(BuildLine, "w");
    sprintf(temp, "Group.Ts%d", NumFiles - 1);
    PrtStatus("All Done, rebuild the master Group List file...");
    if ((ioGroup = fopen(temp, "r")) != NULL) {
        while (fgets(readGroup, COMBUFSIZE, ioGroup) != NULL) {
            fprintf(ioOutput, "%s", readGroup);
        }
        fclose(ioGroup);
    }
    fclose(ioOutput);
    if (!LogErrors) {
        sprintf(temp, "Group.Ts%d", NumFiles - 1);
        unlink(temp);
    }
}

