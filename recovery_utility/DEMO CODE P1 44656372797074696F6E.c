
#include <stdio.h>
#include <fcntl.h>   // Provides file mode definitions such as _O_BINARY.
#include <io.h>      // Provides _setmode() for changing standard input and output modes.

/*
=============================================================
Last Update: 26/11/2026
=============================================================
Log:-
1) Added <fcntl.h> and <io.h> to support Windows binary stream handling.

2) Implemented _setmode() to switch standard input and output to binary mode.

3) Introduced _O_BINARY to prevent Windows from modifying binary data during input and output operations.

4) Extended encryption testing to binary file formats, including JPG, PNG, and PDF.

5) Verified binary file recovery using fc /b.
*/


// Bitmask Determining Method (character pointer as argument)
int get_bitmask(char* key)
{
    // Sum of all the characters becomes the hash.
    int hash = 0;

    while(*key)
        hash += (*key++);

    return hash;
}

// Encryption Method (Takes the character & Arbitrary key)
int encrypt(int c, char* key)
{
    // This method is bit-flipping, with a hash depending on the provided key determining which bit to flip.
    int bitmask = get_bitmask(key);

    return c ^ bitmask;
}

int main(int argc, char* argv[])
{
    int c;

    // Checks whether the user provided a required command-line argument.
    if (argc < 2)
    {
        fprintf(stderr, "Usage: %s <key>\n", argv[0]);
        return 1;
    }

    // Changes standard input and output to binary mode to prevent Windows from modifying binary data.
    _setmode(_fileno(stdin), _O_BINARY);
    _setmode(_fileno(stdout), _O_BINARY);

    // Reads the file bytes until the end of file (EOF).
    while ((c = getchar()) != EOF)

        // Takes each character and encrypts it, key being the first command-line argument.
        putchar(encrypt(c, argv[1]));

    return 0;
}
