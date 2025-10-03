# Huffman File Compressor (Zipper / Unzipper)

This project implements a **lossless file compression and decompression utility** using **Huffman coding** in C.  
It includes two programs:

- `zipper.c` → Compresses files into `.huf` format  
- `unzipper.c` → Decompresses `.huf` files back to their original form  

---

## 📦 Build

# Compile both programs
gcc zipper.c -o zipper
gcc unzipper.c -o unzipper

# Compress a file
./zipper input.txt compressed.huf

# Decompress the file
./unzipper compressed.huf output.txt
