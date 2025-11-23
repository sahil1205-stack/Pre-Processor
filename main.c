/******************************************************************************

my Preprocessor.

*******************************************************************************/
#include<stdio.h>
#include<string.h>
#include<stdlib.h>

void comment_removal();
void headerFile_inclusion(FILE *);
void macro_replacement(char *);


int main(int argc, char **argv)
{
  
    char outputFile[20];
    macro_replacement(argv[1]); 
    comment_removal();    
    
    // output file name : filename.i;
    strcpy(outputFile, argv[1]);
    strcat(outputFile, ".i\0");
	
    // Indicate that output file is generated.		
    printf("%s", outputFile);


    // provide output file to store final content. 
    FILE *final = fopen(outputFile, "w");
    headerFile_inclusion(final); 
    fclose(final);

    remove("source.macro");
    remove("source.cleaned");

    return 0;

}

//------------------------------------------------------------------------------------------------------------------------------------------------------------

void headerFile_inclusion(FILE *of) {
    FILE *fp = fopen("source.clean", "r");
    if (fp == 0) {
        printf("Could not open source.macro");
        return;
    }

    char s[100];
    
    while (fgets(s, 100, fp)) {
        if (strstr(s, "#include")) {
            char headerFile[50] = "";
            int predefined = (s[8] == '<'); // if preDef headerfile is there then flag = 1;
            int i, j = 0;


	    // #include" or #include< = 9 character.
            for (i = 9; s[i] != '>' && s[i] != '"'; i++) {
                headerFile[j++] = s[i];
            }
            headerFile[j] = '\0';

            FILE *hf = NULL;
            
            
            
            // if Predefined == 1 : find predefined headerfile into system path.
            if (predefined) 
            {
                char path[100] = "/usr/include/";
                strcat(path, headerFile);
                hf = fopen(path, "r");
            } 
            else 
            {
                hf = fopen(headerFile, "r");
            }
            
	    
	    // Copying headerfile content into output file. 	
            if(hf) 
            {
                char line[100];
                while (fgets(line, sizeof(line), hf)) {
                    fputs(line, of);
                }
                fclose(hf);
            } 
        } 
        else 
        {
            fputs(s, of);  // write normal lines
        }
    }

    fclose(fp);
}


//--------------------------------------------------------------------------------------------------------------------------------------

void macro_replacement(char *p) {
    FILE *fp = fopen(p, "r");
    FILE *of = fopen("source.macro", "w");

    int i, lines = 0;
    char s[100];

    // total numbers of macros present in file
    while (fgets(s, 100, fp)) {
        if (strstr(s, "#define")) lines++;
        if (strstr(s, "main")) break;
    }

    char **macroNames = malloc(sizeof(char *) * lines);
    char **macroBodies = malloc(sizeof(char *) * lines);

    for (i = 0; i < lines; i++) {
        macroNames[i] = malloc(sizeof(char) * 50);
        macroBodies[i] = malloc(sizeof(char) * 50);
    }

    // Store all the macross in 2d array.
    rewind(fp);
    int index = 0;

    while (fgets(s, 100, fp)) {
        if (strstr(s, "#define")) {
            char name[50], body[50];
            sscanf(s, "#define %s %s", name, body);
            strcpy(macroNames[index], name);
            strcpy(macroBodies[index], body);
            index++;
        }
    }

    // replacements of macrosss
    rewind(fp);
    
    while (fgets(s, sizeof(s), fp)) {
        if (strstr(s, "#define")) continue;

        for (i = 0; i < lines; i++) {
            char *pos = strstr(s, macroNames[i]);
            if (pos) {
                char temp[200] = "";
                
                //Adding macrobody in place of macroname.
                
                int prefixLen = pos - s;                   // line contetnt before position.
          
                strncat(temp, s, prefixLen);               // store before line content into temp
                strcat(temp, macroBodies[i]);              // add macrobody to before line content.
                strcat(temp, pos + strlen(macroNames[i])); // then add after line content to temp to complete line.
                strcpy(s, temp);                           // store complete line into s.
            }
        }
        
        
        fputs(s, of);
    }

    fclose(fp);
    fclose(of);
}


//-------------------------------------------------------------------------------------------------------------------------------------

void comment_removal() {
    FILE *fp = fopen("source.macro", "r");
    FILE *of = fopen("source.clean", "w");

    if (fp == NULL) {
        printf("File error");
        return;
    }

    char s[200];
    int flag = 0;

    while (fgets(s, sizeof(s), fp)) {
    
   	// flag = 1: inside multiline comment. don't store into file. 
        if (flag) {

            if (strstr(s, "*/")) {
                flag = 0;
            }
            continue; 
        }

	// Single line comment: if "//" found put '\0'
        char *single = strstr(s, "//");
        if (single){ 
        	*single = '\n';
		*(single + 1) = '\0';
	}


	// Multi_line Comment
        char *start = strstr(s, "/*");
        if (start) {
            *start = '\0';
            flag = 1;
        }

        fputs(s, of);
    }

    fclose(fp);
    fclose(of);
}




