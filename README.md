# RC4 File Encryptor and Decryptor

This project encrypts and decrypts `file.txt` using the RC4 algorithm.

## Compile

```bash
gcc encryptor.c -o encryptor
gcc decryptor.c -o decryptor
```

## Run

Encrypt the file:

```bash
./encryptor
```

Decrypt the file:

```bash
./decryptor
```

The same RC4 key must be used for encryption and decryption.
