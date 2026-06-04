# Bitcoin Mining Simulator (C / OpenSSL EVP)

### Overview
This project simulates simplified Bitcoin mining by searching for an ASCII string whose SHA-256 hash contains a configurable number of leading zero bits.

It demonstrates brute-force search and cryptographic hashing using the OpenSSL EVP interface.

___

### Features
- SHA-256 hashing via OpenSSL EVP API
- Proof-of-work style difficulty control (`n` leading zero bits)
- ASCII keyspace (0-9, A-Z, a-z)
- Incremental brute-force search algorithm
- Bit-level hash verification
___

### Build
`gcc miner.c -o miner -lcrypto`

___

### Usage
`./miner <n>`

Example:
`./miner 8`

Output:
`abcXYZ1`
`0653c7e9...`

___

# Concepts Demonstrated
- Cryptographic hashing (SHA-256)
- Proof-of-work systems
- OpenSSL EVP interface
- Bit manipulation
- Brute-force search algorithms
