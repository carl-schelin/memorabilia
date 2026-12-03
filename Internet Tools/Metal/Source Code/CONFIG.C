#define __CONFIG__

#include <malloc.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys\types.h>
#include <sys\stat.h>
#include <TcxlDef.H>

#include "Main.H"

#define CONFIGLINES 300

ChrP ConfigArray[CONFIGLINES + 1];
ChrP ConfigPtr;
IntT ConfigSize = 0;

/* - - - GetConfig - - - - - - - - - - - - - - - - - - - - - - - - - -
 * 
 * Passes Header and Variable to GetConfig
 *
 * Loops through the ConfigArray looking for Header
 *
 * When it finds Header, continues the loop until Variable is found or 
 *   blank or end of data is found.
 *
 * If it finds Header and Variable, passes what's to the right of 
 *   Variable + 1 back to the calling function.
 *
 * If there is an error, GetConfig returns NULL.
 *
 */


ChrP GetConfig(ChrP Header, ChrP Variable)
{
    IntT j;
    
    for (j = 0; j < ConfigSize; j++)
        if (strnicmp(Header, ConfigArray[j], strlen(Header)) == 0) {
            j++;
            for (; j < ConfigSize; j++) {
                if (ConfigArray[j][0] == '[')
                    return NULL;
                if (strnicmp(Variable, ConfigArray[j], strlen(Variable)) == 0)
                    if (ConfigArray[j][strlen(Variable)] == '=')
                        return ConfigArray[j] + strlen(Variable) + 1;
            }
        }
    return NULL;
}

IntT LoadConfig(ChrP ConfigFile)
{
    FILE *in;
    ChrP newstring;
    ChrT string[160];
    IntT length = 0, j = 0, filesize = 0;

    if ((in = fopen(ConfigFile, "r")) == NULL) {
        sprintf(Message, " Error opening %s.", ConfigFile);
        MessageWindow(Message, HLP_CFGBAD);
        return FALSE;
    }
    while (!feof(in)) {
        fgets(string, 160, in);
        if (string[0] != '\n' && string[0] != ';')
            filesize += strlen(string);
        j++;
    }
    if (j > CONFIGLINES) {
        sprintf(Message, " %s contains %d too many lines (%d max)", ConfigFile, j - CONFIGLINES, CONFIGLINES);
        MessageWindow(Message, HLP_CFGLARGE);
        return FALSE;
    }
    rewind(in);
    
    if ((ConfigPtr = (ChrP)malloc((size_t)filesize)) == NULL) {
        sprintf(Message, " Unable to allocate memory to load %s", ConfigFile);
        MessageWindow(Message, HLP_CFGMEM);
        fclose(in);
        return FALSE;
    }
    newstring = (ChrP)malloc(sizeof(string));
    while ((newstring = fgets(string, 160, in)) != NULL) {
        if (string[0] != '\n' && string[0] != ';') {
            newstring[strlen(newstring) - 1] = '\0';
            strcpy(ConfigPtr + length, newstring);
            ConfigArray[ConfigSize] = ConfigPtr + length;
            length += strlen(ConfigArray[ConfigSize++]) + 1;
        }
    }
    ConfigArray[ConfigSize] = '\0';
    free(newstring);
    return TRUE;
}

VOID ClearConfig(NOARG)
{
    IntT j;

    for (j = 0; j < ConfigSize; j++)
        free(ConfigArray[j]);
    free(ConfigArray);
}

