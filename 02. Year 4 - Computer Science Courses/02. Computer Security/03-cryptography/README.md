# Chapter 3: Cryptography and Encryption Techniques

> Slides 53-111

## Overview

Cryptography converts ordinary plaintext into unintelligible ciphertext and back, so that only the intended recipient can read it. It protects data from theft and alteration and can also be used for authentication.

## 1. Basic Terms

| Term | Meaning |
|------|---------|
| Plaintext | The original, readable data |
| Encryption (encipherment) | Transforming plaintext into unreadable ciphertext using an algorithm (cipher) |
| Ciphertext | The encrypted text |
| Decryption | Turning ciphertext back into plaintext |
| Key | A string of numbers or characters the algorithm uses to select one relationship between plaintext and ciphertext |
| Cryptanalysis | Studying ciphers to defeat or weaken them, for example decrypting without knowing the key |

### Five ingredients of conventional (symmetric) encryption

1. Plaintext
2. Encryption algorithm
3. Secret key
4. Ciphertext
5. Decryption algorithm

## 2. Classical Ciphers

Types listed in the slides: substitution, transposition, permutation, private-key, and public-key ciphers.

### Substitution cipher: Caesar cipher

Each letter is replaced by another letter a fixed number of places away.

- Encrypt: `C = (P + k) mod 26`
- Decrypt: `P = (C - k) mod 26`
- Caesar's original key is `k = 3`.

**Example:** `pay more money` with k = 3 gives `SDB PRUH PRQHB`.

**Exercise (slide 61):** plaintext `CRYPTOGRAPHYISFUN`, shift 11.
**Answer:** `NCJAEZRCLASJTDQFY`

### Transposition cipher

Letters keep their identity but change position, for example by writing the text in rows and reading it by columns.

**Exercise (slide 58):** plaintext `meet me near the clock tower at twelve midnight tonite`, 5 columns.

| m | e | e | t | m |
|---|---|---|---|---|
| e | n | e | a | r |
| t | h | e | c | l |
| o | c | k | t | o |
| w | e | r | a | t |
| t | w | e | l | v |
| e | m | i | d | n |
| i | g | h | t | t |
| o | n | i | t | e |

Reading column by column gives: `metowteio enhcewmgn eeekreihi tactaldtt mrlotvnte`

## 3. Symmetric-Key Cryptography

The **same key** encrypts and decrypts. It was the only type of encryption before public-key cryptography appeared. It can be a **stream cipher** (one unit at a time) or a **block cipher** (a block at a time).

### DES (Data Encryption Standard)

- Block cipher: **64-bit blocks**, **56-bit key** (the 64-bit key loses every 8th bit).
- Based on substitution (confusion) and transposition (diffusion), repeated over **16 rounds**.
- Steps: initial permutation, key transformation, expansion permutation, S-box substitution, final permutation. Decryption runs the same process with the subkeys in reverse order.
- **Triple DES (3DES)** applies DES three times (encrypt, decrypt, encrypt) with up to three keys.
- Found vulnerable to powerful attacks, so its use has declined. It is still worth learning because it is the foundation for modern standards.

### AES (Advanced Encryption Standard)

- Also known as **Rijndael**; the official US recommended standard.
- Block cipher with **128-bit blocks** and key sizes of **128, 192, or 256 bits** (AES-128, AES-192, AES-256).
- Uses a substitution-permutation network (not a Feistel network like DES) and works on a 4 x 4 byte matrix called the **state**.
- Key size sets the number of rounds. Each round has four steps:

| Step | What it does |
|------|--------------|
| SubBytes | Substitutes each byte using a lookup table |
| ShiftRows | Cyclically shifts row bytes (row 1 by 0, row 2 by 1, row 3 by 2, row 4 by 3) |
| MixColumns | Mixes the four bytes of each column; with ShiftRows provides diffusion |
| AddRoundKey | XORs the state with the round subkey |

- The final round skips MixColumns.

> **Modern note:** DES is obsolete today, and AES is the standard for symmetric encryption.

## 4. Public-Key (Asymmetric) Cryptography

- Uses **two keys:** a **public key** (known to anyone, used to encrypt and verify signatures) and a **private key** (known only to its owner, used to decrypt and sign).
- It is asymmetric because those who encrypt or verify cannot decrypt or sign.
- Developed to solve two problems: **key distribution** and **digital signatures**.
- Publicly invented by Diffie and Hellman (Stanford, 1976).
- Three applications: encryption/decryption (secrecy), digital signatures (authentication), key exchange (session keys).
- It **complements** private-key cryptography rather than replacing it, and it is slower because it uses very large numbers.

| | Symmetric | Asymmetric |
|---|-----------|-----------|
| Keys | One shared key | Public + private key pair |
| Speed | Fast | Slower |
| Key distribution | Hard (must share secretly) | Easier (public key can be shared openly) |
| Signatures | Cannot protect against a sender denying or forging | Supports digital signatures |

## 5. RSA

Created by Rivest, Shamir, and Adleman (MIT, 1977). Its security rests on the difficulty of **factoring large numbers**.

### Key setup

1. Choose two large random primes `p` and `q`.
2. Compute `N = p * q`.
3. Compute `phi(N) = (p-1)(q-1)`.
4. Choose `e` with `gcd(e, phi(N)) = 1`.
5. Compute `d` such that `d * e = 1 mod phi(N)`.
6. Public key `KU = {e, N}`; private key `KR = {d, p, q}`.

### Use

- Encrypt: `C = M^e mod N` (with `0 <= M < N`)
- Decrypt: `M = C^d mod N`

### Worked example (from the slides)

- p = 17, q = 11, so N = 187 and phi(N) = 16 x 10 = 160
- e = 7, d = 23 (since 23 x 7 = 161 = 1 mod 160)
- Public key `{7, 187}`, private key `{23, 17, 11}`
- Message M = 88: `C = 88^7 mod 187 = 11`, and `M = 11^23 mod 187 = 88`

### Why it works

By Euler's theorem, `a^phi(N) mod N = 1` when `gcd(a, N) = 1`. Since `e * d = 1 + k * phi(N)`, we get `(M^e)^d = M mod N`.

> **Modern note:** the slides mention 1024-bit numbers. Today 2048 bits or more is the common minimum.

### Practice questions from the slides

1. Find the decryption key using the Euclidean and extended Euclidean algorithms.
2. Calculate `d` from `d * e = 1 mod phi(n)`.

## Key Terms

`plaintext` `ciphertext` `cipher` `key` `cryptanalysis` `Caesar cipher` `transposition` `symmetric` `asymmetric` `DES` `3DES` `AES` `S-box` `RSA` `public key` `private key` `digital signature`

## Review Questions

1. Define encryption, decryption, plaintext, and ciphertext.
2. Encrypt `HELLO WORLD` with a Caesar shift of 5.
3. What are the five ingredients of conventional encryption?
4. Describe DES: block size, key size, and number of rounds. Why has it declined?
5. List the four AES round steps. Which step is skipped in the final round?
6. Why does public-key cryptography help with key distribution and digital signatures?
7. Compute the RSA keys for p = 5, q = 11, e = 3, then encrypt M = 9.
8. Why is RSA considered secure, and why is it slower than symmetric encryption?