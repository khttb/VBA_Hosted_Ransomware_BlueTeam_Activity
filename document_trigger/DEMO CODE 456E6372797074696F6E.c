#include <stdio.h>

// Bitmask Determining Method (character pointer as argument)
int get_bitmask(char* key)
{
    //Sum of all the characters becomes the hash
    int hash = 0;
    while(*key)
        hash+=(*key++);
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

    if (argc < 2) {
        fprintf(stderr, "Usage: %s <key>\n", argv[0]);
        return 1;
    }
        // Reads the file bits until the end of file (hence EOF = End Of File)
    while ((c = getchar()) != EOF)
            //Takes each character and encrypts it, key being the first cml argument.
        putchar(encrypt(c, argv[1]));

    return 0;
}