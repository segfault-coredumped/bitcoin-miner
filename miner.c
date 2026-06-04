/*
Bitcoin Miner (SHA-256 Proof-of-Work Simulator)

Finds an ASCII string (letters + digits) whose SHA-256 hash
begins with N leading zero bits.

Implements:
- OpenSSL EVP SHA-256 hashing
- Brute-force search over ASCII keyspace
- Bit-level hash validation
*/

#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
// OpenSSL Libraries
#include <openssl/evp.h>

/* Notes
    - "Takes a positive integer n as a command line argument and outputs a datum whose SHA2-256 hash output 
       begins with n or more 0 bits....assume n will be a multiple of 4"
       - Example n = 4 --> 4 bits of leading 0's = (0x0hash)
                 n = 8 --> 8 bits of leading 0's = (0x00hash)

    - "Restrict your input to ASCII character sequences of no more than 60 characters, where all the characters are
       are letters and digits"
       - message to be hashed should be length 60 + null terminator = 61
       - message can be any sequence of ascii numbers and letters including capital letters

    - "Solution must use EVP interface for hashing as described in the OpenSSL Wiki"
        - Look up man pages and function docs
    
    - "Search the internet for "reading C command line arguments"....use atoi or strtol to convert
       the string in argv[1] to integer...assume program is run with a positive multiple of 4"
       - how it should work: ./miner 4 -> puts 4 into n from command line
    
    - Increment characters from right to left until hash is found for ascii sequence of text
        - 0–9 -> A–Z -> a–z: loop over
    
    - If hash is not found for provided sequence, generate until one is found
        - check assignment notes for generating a sequence of ASCII strings
*/

// print memory as a sequence of hex values
void pbuf(void *buf, uint32_t len)
{
    uint8_t *p = (uint8_t *)buf;
    for (uint32_t i = 0; i < len; i++)
        printf("%02x", p[i]);
    printf("\n");
}


// check if hash as atleast n leading zero bits
int check_leading_zero_bits(uint8_t *hash, int n) {
    // calculate number of bytes that must be zero - 8 bits per byte
    uint32_t bytesize = 8;
    uint32_t num_bytes = n / bytesize;
    // get the remaining bits if any
    uint32_t leftover_bits = n % bytesize;
    
    // check that the first num_bytes number of hash are 0
    for (uint32_t i = 0; i < num_bytes; i++) {
        if(hash[i] != 0) {
            return 0;
        }
    }
    
    
    // ensure that the remaining hi bits in the next byte are 0
    if (leftover_bits > 0) {
        // right shift leftover bits and check if any are 1
        if ((hash[num_bytes] >> (bytesize - leftover_bits)) != 0) {
            // return 0 if any of the bits are non zero
            return 0;
        }
    }
    // return 1 if hash checks out
    return 1;
}

int main(int argc, char *argv[]) {

    // make sure argument is given in command line to prevent null execution
    if (argc < 2) {
        printf("Error - integer argument not provided: %s <n>\n", argv[0]);
        return 1;
    }
    uint32_t n = strtol(argv[1], NULL, 10); // read input from command line

    uint8_t hash[32]; // store hash result
    uint32_t len; // hash length

    // string to hash and modify (restrict input to no more than 60 (61 to include null terminator))
    uint8_t message[61] = "abc"; // starting point for the search (can be anything)
    uint32_t message_len = strlen((char *)message); // get length of string without null terminator

    // create message digest context and reuse in loop
    EVP_MD_CTX *mdctx;
    if ((mdctx = EVP_MD_CTX_new()) == NULL) {
        printf("Error creating message digest context mdctx\n");
        return 1;
    }

    // Loop until valid hash is found
    while (1) {

        // hashing proccess
        // initialize context using sha256
        if (1 != EVP_DigestInit_ex(mdctx, EVP_sha256(), NULL)) {
            printf("Error initializing digest context\n");
            return 1;
        }

        // provide message to digest for calculation
        if (1 != EVP_DigestUpdate(mdctx, message, message_len)) {
            printf("Error providing message to digest for calculation\n");
            return 1;
        }

        // calculate digest to assign hash and len
        if (1 != EVP_DigestFinal_ex(mdctx, hash, &len)) {
            printf("Error calculating hash and hash length of message\n");
            return 1;
        }

        // if hash satisfies number of 0 leading bits - stop
        if (check_leading_zero_bits(hash,n)) {
            printf("%s\n", message);
            pbuf(hash, len); // print memory as a sequence of hex values
            break;
        }

        // otherwise modify string until hash satisfies the required number of leading 0 bits
        int i = message_len-1; // start incrementing from right most value

        // move left through the string
        while(i >= 0) {
            // handle 0-9 incrementing
            if (message[i] >= '0' && message[i] < '9') {
                message[i]++;
                break;
            }
            // handle changing from 9 -> A
            else if (message[i] == '9') {
                message[i] = 'A';
                break;
            }
            // handle A-Z incrementing
            else if (message[i] >= 'A' && message[i] < 'Z') {
                message[i]++;
                break;
            }
            // handle changing from Z -> a
            else if (message[i] == 'Z') {
                message[i] = 'a';
                break;
            }
            // handle a-z incrementing
            else if (message[i] >= 'a' && message[i] < 'z') {
                message[i]++;
                break;
            }
            // if z overflows, wrap back to 0 and carry increment to next character
            else if (message[i] == 'z') {
                message[i] = '0';
                // move left 1 string value
                i--;
            }
        }
        // If all string characters overflow, increment string length to keep searching
        if (i < 0) {
            // make sure we do not exceed max string length (60)
            if (message_len < 60) {
                // start a lowest character
                message[message_len] = '0';
                // grow string length
                message_len++;
                // reapply null terminator
                message[message_len] = '\0';
            }
            // if string grows to 60 and still no hash is found, stop
            else {
                printf("Max message length reached: No hash found\n");
                return 1;
            }
        }
    }
    EVP_MD_CTX_free(mdctx); // clean up context when finished
}

