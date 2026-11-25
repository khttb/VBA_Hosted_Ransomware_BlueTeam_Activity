#include <stdio.h>
#include <dirent.h> // Part of POSIX. Allows Opening, reading, and closing directories.
#include <direct.h> //Allows to find path from root.

int main(void)
{
    DIR *directory; // Directory stream variable, allows directory manipulation.
    struct dirent *entry; //entry would be a pointer to a struct that displays directory information.

    directory = opendir("."); //Accesses Directory.

        //Checks if the directory was opened.
    if (directory == NULL)
    {
        printf("Error: No Access.");
        return 1;
    }

    //read each directory entry.
    while ((entry = readdir(directory)) != NULL) // Assignment set as an argument so entry is specified, and exits loop when there is no further files.
    {
        printf("%s\n", entry->d_name);
    }

    //Closing directory.
    if (closedir(directory) == -1)
    {
        printf("Error: Can't Close.");
        return 1;
    }
    return 0;
}

/*
=============================================
Version printing directory paths
=============================================
int main(void)
{
    DIR *directory;             // Directory stream variable, allows directory manipulation.
    struct dirent *entry;       // Pointer to a struct that stores information about each directory entry.

    char currentPath[1024];     // Character array that stores the absolute path of the current directory.

    // Retrieves the absolute path of the current working directory.
    if (_getcwd(currentPath, sizeof(currentPath)) == NULL)
    {
        printf("Error: Cannot Retrieve Directory Path.\n");
        return 1;
    }

    directory = opendir(".");   // Opens the current directory (".").

    // Checks if the directory was successfully opened.
    if (directory == NULL)
    {
        printf("Error: No Access.\n");
        return 1;
    }

    // Reads each directory entry until there are no more files or directories.
    while ((entry = readdir(directory)) != NULL)
    {
        // Skips the current directory (.) and parent directory (..).
        if (strcmp(entry->d_name, ".") == 0 ||
            strcmp(entry->d_name, "..") == 0)
        {
            continue;
        }

        // Combines the absolute directory path with the filename to display its full path.
        printf("%s\\%s\n", currentPath, entry->d_name);
    }

    // Closes the directory stream after reading all entries.
    if (closedir(directory) == -1)
    {
        printf("Error: Can't Close.\n");
        return 1;
    }

    return 0;
}

*/