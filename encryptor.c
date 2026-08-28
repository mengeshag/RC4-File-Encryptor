#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define KEY "mysecretkey"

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

    file = fopen("file.txt", "rb+");

    if (file == NULL)
    {
        perror("Error opening file.txt");
        return 1;
    }


    fseek(file, 0, SEEK_END);
    file_size = ftell(file);
    rewind(file);

    if (file_size < 0)
    {
        printf("Could not determine file size.\n");
        fclose(file);
        return 1;
    }

  
    buffer = malloc(file_size);

    if (buffer == NULL && file_size > 0)
    {
        printf("Memory allocation failed.\n");
        fclose(file);
        return 1;
    }

    bytes_read = fread(buffer, 1, file_size, file);

    if (bytes_read != (size_t)file_size)
    {
        printf("Error reading file.\n");
        free(buffer);
        fclose(file);
        return 1;
    }

    
    rc4_init(S, key, key_length);
    rc4_crypt(buffer, file_size, S);

  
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

    free(buffer);
    fclose(file);

    printf("Encryption completed successfully.\n");

    return 0;
}
