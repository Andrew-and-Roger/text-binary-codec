# Text Binary Codec (C++)

Development and Implementation of a Software Component for a Computer Technology of Cryptographic Protection of File Structures in Storage and Transmission Channels.

Laboratory work on coding theory (IATE NRNU MEPhI).

The program reads a text file, converts it to binary, splits it into fixed-length segments, builds a dictionary mapping segments to shorter binary codes, encodes the text, writes it to a binary file, reads it back, and decodes it to the original text.

## How it works

1. Read text from file and convert each character to 8-bit binary.
2. Split the binary string into segments of length `n`.
3. Generate a dictionary of codes of length `m`, shuffle the segments, and assign codes.
4. Encode the text by replacing each segment with its code.
5. Pad the encoded bit string to a multiple of 8 bits and write bytes to `encoded.bin`.
6. Read `encoded.bin`, reconstruct the bit string, remove padding, reverse the dictionary, and decode back to the original text.
7. Write the result to `decoded.txt`.

## Example

Input `lab1.txt`:
