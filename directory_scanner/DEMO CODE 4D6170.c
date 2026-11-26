#include <stdio.h>
#include <dirent.h>    // Part of POSIX. Allows Opening, reading, and closing directories.
#include <string.h>   // Provides string comparison functions such as strcmp().
#include <sys/stat.h> // Provides stat(), which retrieves information about files and directories.


/*
=============================================================
Last Update: 26/11/2026
=============================================================
Log:-

1) scanDirectory() – Instead of placing all the logic inside main(), we created a separate function that accepts a directory path.

2) stat() and S_ISDIR() – These determine whether an entry is a file or a directory.

3) Recursive function call – scanDirectory(fullPath) makes the program enter discovered directories and scan their contents.
*/


// Recursive Function (Takes a directory path as an argument).
void scanDirectory(const char *path)
{
    DIR *directory; // Directory stream variable, allows directory manipulation.
    struct dirent *entry; // entry is a pointer to a struct that displays directory information.

    char fullPath[4096]; // Character array that stores the complete path of each file or directory.

    directory = opendir(path); // Accesses the directory specified by the provided path.

    // Checks if the directory was opened.
    if (directory == NULL)
    {
        printf("Error: No Access to %s\n", path);
        return;
    }

    // Read each directory entry.
    while ((entry = readdir(directory)) != NULL) // Assignment set as an argument so entry is specified, and exits loop when there are no further files.
    {
        // Skips the current directory (.) and parent directory (..).
        if (strcmp(entry->d_name, ".") == 0 ||
            strcmp(entry->d_name, "..") == 0)
        {
            continue;
        }

        // Combines the current directory path with the name of the directory entry.
        snprintf(fullPath, sizeof(fullPath), "%s\\%s", path, entry->d_name);

        struct stat fileInfo; // Structure variable that stores information about the current file or directory.

        // Retrieves information about the current directory entry.
        if (stat(fullPath, &fileInfo) == 0)
        {
            // Checks whether the current entry is a directory.
            if (S_ISDIR(fileInfo.st_mode))
            {
                printf("[DIRECTORY] %s\n", fullPath);

                // Calls the function again to access and scan the discovered subdirectory.
                scanDirectory(fullPath);
            }
            else
            {
                // Displays the full path of the file.
                printf("[FILE] %s\n", fullPath);
            }
        }
    }

    // Closing directory.
    if (closedir(directory) == -1)
    {
        printf("Error: Can't Close Directory.\n");
    }
}

int main(void)
{
    // Starts scanning from the current working directory.
    scanDirectory(".");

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