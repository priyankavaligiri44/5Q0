#   EXPERIMENT-1A
## UNIX COMMANDS
### Date commands

![output](date.png)



![output](cal.png)


![output](cal_year.png)


![output](whoami.png)

![output](tty.png)

![output](bc.png)

![output](pwd.png)

![output](a1.png)


![output](a2.png)


![output](a3.png)


![output](ls.png)

![output](chmod.png)


LS
Source Code :
File name : My_ls.c
#include <stdio.h>
#include <dirent.h>
#include <string.h>
int main(int argc, char *argv[]) {
 const char *path = (argc > 1) ? argv[1] : ".";
 DIR *dir = opendir(path);
 
 if (!dir) {
 perror("ls");
 return 1;
 }
 struct dirent *entry;
 while ((entry = readdir(dir)) != NULL) {
 // Skip hidden files (starting with '.') unless -a is implemented
 if (entry->d_name[0] != '.') {
 printf("%s ", entry->d_name);
 }
 }
 printf("\n");
 closedir(dir);
 return 0;
} 

![output](week1/exp1/1b-1.png)
# Cp
```bash
#include <stdio.h>

int main()
{
    FILE *fp1, *fp2;
    char ch;

    fp1 = fopen("source.txt", "r");
    fp2 = fopen("destination.txt", "w");

    if (fp1 == NULL || fp2 == NULL)
    {
        printf("File opening failed");
        return 1;
    }

    while ((ch = fgetc(fp1)) != EOF)
    {
        fputc(ch, fp2);
    }

    printf("File copied successfully");

    fclose(fp1);
    fclose(fp2);

    return 0;
}
```
![output](1b-2.png)
## grep
```bash
#include <stdio.h>
#include <string.h>

int main()
{
    FILE *fp;
    char filename[50], word[50], line[200];

    printf("Enter file name: ");
    scanf("%s", filename);

    printf("Enter word to search: ");
    scanf("%s", word);

    fp = fopen(filename, "r");

    if (fp == NULL)
    {
        printf("File not found");
        return 1;
    }

    printf("Matching lines are:\n");

    while (fgets(line, sizeof(line), fp))
    {
        if (strstr(line, word) != NULL)
        {
            printf("%s", line);
        }
    }

    fclose(fp);

    return 0;
}
```
![output](1b-3.png)