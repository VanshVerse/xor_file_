#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define KEY 4
#define PASS "1234"

void xorData(unsigned char data[], int size)
{
    int i;
    for (i = 0; i < size; i++)
    {
        data[i] = data[i] ^ KEY;
    }
}

void encryptDecrypt(char inputFile[], char outputFile[])
{
    FILE *in, *out;
    unsigned char data;
    
    in = fopen(inputFile, "rb");
    out = fopen(outputFile, "wb");

    if (in == NULL || out == NULL)
    {
        printf("File open nahi hui.\n");
        return;
    }

    while (fread(&data, 1, 1, in) == 1)
    {
        data = data ^ KEY;
        fwrite(&data, 1, 1, out);
    }

    fclose(in);
    fclose(out);
}

int main(int argc, char *argv[])
{
    char mode[20];
    char password[20];

    if (argc != 4)
    {
        printf("Use this format:\n");
        printf("code file name with .\ ___ .exe  encrypt input.txt output.txt\n");
        printf("code file name with .\ ___ .exe  decrypt input.txt output.txt\n");
        return 0;
    }

    strcpy(mode, argv[1]);

    printf("Enter password: ");
    scanf("%s", password);

    if (strcmp(password, PASS) != 0)
    {
        printf("Wrong password! Access denied.\n");
        return 0;
    }

    if (strcmp(mode, "encrypt") == 0)
    {
        encryptDecrypt(argv[2], argv[3]);
        printf("File encrypted successfully.\n");
    }
    else if (strcmp(mode, "decrypt") == 0)
    {
        encryptDecrypt(argv[2], argv[3]);
        printf("File decrypted successfully.\n");
    }
    else
    {
        printf("Wrong option. Use encrypt or decrypt.\n");
    }

    return 0;
}
