/****************************************************************************************************************/
/*   Program Name: Huffman Tree Compressor and Decompressor                                                     */
/*                                                                                                              */
/*   Program Description: This program implements a Huffman Tree-based compressor and decompressor for text.    */
/*                        It generates Huffman codes based on character frequencies, encodes the Huffman        */
/*                        Tree for storage or transmission. It also supports decompression by reconstructing    */
/*                        the tree from a encoded format.                                                       */
/*                                                                                                              */
/*   Author:  Ethan Hayes  (freyestorres@usf.edu)                                                               */
/*            Nurdaulet Berkutov    (Berkutov@usf.edu)                                                          */
/****************************************************************************************************************/

#ifndef HUFFMANTREE_H
#define HUFFMANTREE_H

#include "HuffmanBase.hpp"
#include "HeapQueue.hpp"
#include <map>
#include <string>
#include <memory>

class HuffmanTree : public HuffmanTreeBase {
public:
    HuffmanTree();   // Constructor
    ~HuffmanTree();  // Destructor
    
    std::string compress(const std::string inputStr) ;       // Compresses input string
    std::string serializeTree() const ;                      // encodes tree structure
    std::string decompress(const std::string inputCode, const std::string serializedTree) ;     // Decompresses using serialized tree

private:
    HuffmanNode *root;                           // Root of the Huffman Tree
    std::map<char, std::string> huffmanCodes;    // Stores Huffman codes for characters

    void buildTree(const std::map<char, size_t>& frequencies);       // Builds tree from character frequencies
    void generateCodes(HuffmanNode* node, const std::string& code);  // Generates codes by traversing tree
    void clearTree(HuffmanNode* node);                               // Deletes all nodes in the tree
    
    std::string serializeHelper(HuffmanNode* node) const;            // Helper to serialize tree
    HuffmanNode* deserializeTree(const std::string& serializedTree, size_t& index) const; // Rebuilds tree from serialized format
};

#endif // HUFFMANTREE_H
