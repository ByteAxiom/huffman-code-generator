#include "HuffmanTree.hpp"

#include <stdexcept>
#include <iostream>  // For debugging, remove once resolved
#include <stack>

HuffmanTree::HuffmanTree() : root(nullptr) {}

HuffmanTree::~HuffmanTree() {
    clearTree(root);
}

// Recursively deletes all nodes in the tree
void HuffmanTree::clearTree(HuffmanNode* currentNode) {
    if (currentNode != nullptr) {
        clearTree(currentNode->left);       // Clear left subtree
        clearTree(currentNode->right);      // Clear right subtree
        delete currentNode;                 // Delete current node
    }
}

// Compresses input text into a binary string using Huffman coding
std::string HuffmanTree::compress(const std::string inputText) {
    if (inputText.empty()) {
        throw std::invalid_argument("Input text for compression is empty.");
    }

    clearTree(root);    // Clear any existing tree
    root = nullptr;

    // Count character frequencies in the input text
    std::map<char, size_t> frequencyMap;
    for (char character : inputText) {
        frequencyMap[character]++;
    }

    buildTree(frequencyMap);                        // Build Huffman Tree
    huffmanCodes.clear();
    generateCodes(root, "");                        // Generate codes for each character

    // Encode the input text using generated Huffman codes
    std::string compressedText;
    for (char character : inputText) {
        if (huffmanCodes.find(character) == huffmanCodes.end()) {
            throw std::runtime_error("Huffman code not found for character.");
        }
        compressedText += huffmanCodes[character];
    }
    return compressedText;
}

// Builds the Huffman Tree from character frequencies
void HuffmanTree::buildTree(const std::map<char, size_t>& frequencyMap) {
    HeapQueue<HuffmanNode*, HuffmanNode::Compare> priorityQueue;

    for (const auto& entry : frequencyMap) {
        priorityQueue.insert(new HuffmanNode(entry.first, entry.second));   // Insert nodes with frequencies
    }

    while (priorityQueue.size() > 1) {
        HuffmanNode* leftChild = priorityQueue.min(); priorityQueue.removeMin();
        HuffmanNode* rightChild = priorityQueue.min(); priorityQueue.removeMin();

        if (!leftChild || !rightChild) 
            throw std::runtime_error("Null node encountered while building tree.");

        HuffmanNode* parentNode = new HuffmanNode('\0', leftChild->getFrequency() + rightChild->getFrequency());
        parentNode->left = leftChild;
        parentNode->right = rightChild;
        priorityQueue.insert(parentNode);            // Insert combined node back into queue
    }

    if (!priorityQueue.empty()) 
        root = priorityQueue.min();  // Set root to final node
    else throw std::runtime_error("Priority queue is empty after building tree.");
}

// Generates Huffman codes by traversing the tree
void HuffmanTree::generateCodes(HuffmanNode* currentNode, const std::string& currentCode) {
    if (currentNode == nullptr) return;

    if (currentNode->isLeaf()) 
        huffmanCodes[currentNode->getCharacter()] = currentCode;
    else {
        generateCodes(currentNode->left, currentCode + "0");     // Traverse left with "0"
        generateCodes(currentNode->right, currentCode + "1");    // Traverse right with "1"
    }
}

// Serializes the tree into a string for storage or transmission
std::string HuffmanTree::serializeTree() const {
    if (!root) 
        throw std::runtime_error("Huffman tree is empty; cannot serialize.");
    return serializeHelper(root);
}

// Helper for serializeTree: performs post-order traversal
std::string HuffmanTree::serializeHelper(HuffmanNode* currentNode) const {
    if (!currentNode) 
        return "";
    if (currentNode->isLeaf())
        return "L" + std::string(1, currentNode->getCharacter());

    return serializeHelper(currentNode->left) + serializeHelper(currentNode->right) + "B";      // Use "B" for branches
}

// Decompresses binary-encoded text using the serialized tree
std::string HuffmanTree::decompress(const std::string compressedText, const std::string serializedTree) {
    if (compressedText.empty() || serializedTree.empty()) 
        throw std::invalid_argument("Compressed text or serialized tree is empty.");

    clearTree(root);                                // Clear any existing tree
    root = nullptr;

    size_t index = 0;
    root = deserializeTree(serializedTree, index);  // Rebuild tree from serialized data

    if (root == nullptr) 
        throw std::runtime_error("Deserialization failed, root is null.");

    // Traverse the Huffman Tree based on compressed bits
    std::string decompressedText;
    HuffmanNode* currentNode = root;
    for (char bit : compressedText) {
        if (!currentNode) 
            throw std::runtime_error("Null node encountered during decompression.");

        currentNode = (bit == '0') ? currentNode->left : currentNode->right;

        if (currentNode && currentNode->isLeaf()) {
            decompressedText += currentNode->getCharacter(); 
            currentNode = root;                                   // Reset to root for next character
        }
    }
    return decompressedText;
}

// Rebuilds Huffman Tree from serialized format using stack
HuffmanNode* HuffmanTree::deserializeTree(const std::string& serializedTree, size_t& index) const {
    std::stack<HuffmanNode*> nodeStack;

    while (index < serializedTree.size()) {
        char nodeType = serializedTree[index++];

        if (nodeType == 'L') {                                      // Leaf node
            if (index >= serializedTree.size()) 
                throw std::runtime_error("Malformed serialized tree: missing leaf character.");

            char character = serializedTree[index++];
            nodeStack.push(new HuffmanNode(character, 0));          // Push leaf node onto stack
        } else if (nodeType == 'B') {                               
            if (nodeStack.size() < 2) 
                throw std::runtime_error("Malformed serialized tree: not enough nodes for branch.");
            HuffmanNode* rightChild = nodeStack.top(); nodeStack.pop();
            HuffmanNode* leftChild = nodeStack.top(); nodeStack.pop();
            HuffmanNode* parentNode = new HuffmanNode('\0', 0, nullptr, leftChild, rightChild);
            nodeStack.push(parentNode);                             // Push branch node onto stack
        } else {
            throw std::runtime_error("Unexpected character in serialized tree.");
        }
    }

    if (nodeStack.size() != 1) 
        throw std::runtime_error("Malformed serialized tree: final node stack size not 1.");
    return nodeStack.top();                                         // Root of the decoded tree
}
