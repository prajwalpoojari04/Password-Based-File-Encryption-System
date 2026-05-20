#include <stdio.h>
#include <string.h>
#include <openssl/sha.h>

#include "../include/hash.h"

void sha256(const char *input, char outputBuffer[65])
{
    unsigned char hash[SHA256_DIGEST_LENGTH];

    SHA256((unsigned char *)input,
           strlen(input),
           hash);

    for(int i = 0; i < SHA256_DIGEST_LENGTH; i++)
    {
        sprintf(outputBuffer + (i * 2),
                "%02x",
                hash[i]);
    }

    outputBuffer[64] = 0;
}