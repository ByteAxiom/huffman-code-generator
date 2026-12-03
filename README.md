# Huffman Code Generator

A C++ course project implementing Huffman compression, tree serialization, and decompression with a custom heap queue.

## Project context

This is a cleaned-up archival version of a college group project, presented as a portfolio artifact rather than active production software. Original contributor credits remain in the source and course materials.
(Spring 2025)

## Run the tests

```bash
g++ -std=c++17 -Wall -Wextra -pedantic HuffmanBase.cpp HuffmanTree.cpp PP3Test.cpp -o huffman-tests
./huffman-tests
```

The Catch2-based tests cover compression, tree serialization, and decompression for several supplied text strings.
