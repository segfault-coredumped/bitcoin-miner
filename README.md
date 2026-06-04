# Bitcoin Mining Simulator (C / OpenSSL EVP)

## Overview
This project simulates a simplified proof-of-work system by searching for an ASCII string whose SHA-256 hash contains a configurable number of leading zero bits.

It demonstrates brute-force search and cryptographic hashing using the OpenSSL EVP interface.

## Features
- SHA-256 hashing using OpenSSL EVP API
- Proof-of-work difficulty control (n leading zero bits)
- ASCII keyspace (0-9, A-Z, a-z)
- Incremental brute-force search algorithm
- Bit-level hash verification

## Build
```bash
gcc miner.c -o miner -lcrypto
```

## Usage
```bash
./miner <n>
```

Example:
```bash
./miner 8
```

Example Output:
```
abcXYZ1
0653c7e9...
```

## Concepts Used
- Cryptographic hashing (SHA-256)
- Proof-of-work systems
- OpenSSL EVP interface
- Bit manipulation
- Brute-force search algorithms
