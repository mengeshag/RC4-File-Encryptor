#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define KEY "mysecretkey"

/*
 * RC4 Key-Scheduling Algorithm (KSA)
 */
void rc4_init(unsigned char *S, const unsigned char *key, int key_length)
{
    int i, j = 0;
    unsigned char temp;

    for (i = 0; i < 256; i++)
        S[i] = i;

    for (i = 0; i < 256; i++)
    {
        j = (j + S[i] + key[i % key_length]) % 256;

        temp = S[i];
        S[i] = S[j];
        S[j] = temp;
    }
}

/*
 * RC4 Pseudo-Random Generation Algorithm (PRGA)
 */
void rc4_crypt(unsigned char *data, long data_length,
               unsigned char *S)
{
    long i;
    int x = 0, y = 0;
    unsigned char temp;
    unsigned char key_stream;

    for (i = 0; i < data_length; i++)
    {
        x = (x + 1) % 256;
        y = (y + S[x]) % 256;

        temp = S[x];
        S[x] = S[y];
        S[y] = temp;

        key_stream = S[(S[x] + S[y]) % 256];

        data[i] ^= key_stream;
    }
}

int main(void)
{
    FILE *file;
    unsigned char *buffer;
    unsigned char S[256];

    long file_size;
    size_t bytes_read;

    const unsigned char key[] = KEY;
    int key_length = strlen(KEY);

    /*
     * 1. Open file.txt in binary read/write mode.
     */
    file = fopen("file.txt", "rb+");

    if (file == NULL)
    {
        perror("Error opening file.txt");
        return 1;
    }

    /*
     * Find the size of the file.
     */
    fseek(file, 0, SEEK_END);
    file_size = ftell(file);
    rewind(file);

    if (file_size < 0)
    {
        printf("Could not determine file size.\n");
        fclose(file);
        return 1;
    }

    /*
     * 2. Allocate a memory buffer.
     */
    buffer = malloc(file_size);

    if (buffer == NULL && file_size > 0)
    {
        printf("Memory allocation failed.\n");
        fclose(file);
        return 1;
    }

    /*
     * Read the entire file into the memory buffer.
     */
    bytes_read = fread(buffer, 1, file_size, file);

    if (bytes_read != (size_t)file_size)
    {
        printf("Error reading file.\n");
        free(buffer);
        fclose(file);
        return 1;
    }

    /*
     * 3. Encrypt the buffer using RC4.
     */
    rc4_init(S, key, key_length);
    rc4_crypt(buffer, file_size, S);

    /*
     * 4. Write encrypted bytes back to file.txt.
     */
    rewind(file);

    if (file_size > 0)
    {
        size_t bytes_written = fwrite(buffer, 1, file_size, file);

        if (bytes_written != (size_t)file_size)
        {
            printf("Error writing encrypted data.\n");
            free(buffer);
            fclose(file);
            return 1;
        }
    }

    fflush(file);

    /*
     * Clean up.
     */
    free(buffer);
    fclose(file);

    printf("Encryption completed successfully.\n");

    return 0;
}
