#include "huffman.hpp"
#include <iostream>
#include <fstream>
#include <unordered_map>
#include <queue>
#include <iomanip>

using namespace std;

struct Node {
    char ch;
    int freq;
    Node* left;
    Node* right;

    Node(char c, int f, Node* l = nullptr, Node* r = nullptr)
        : ch(c), freq(f), left(l), right(r) {}
};

struct Compare {
    bool operator()(Node* l, Node* r) {
        // if frequencies are tied, sort by the character's ASCII value!
        if (l->freq == r->freq) {
            return l->ch > r->ch; 
        }
        // otherwise, just sort by frequency
        return l->freq > r->freq;
    }
};

void generateCodes(Node* root, string str, unordered_map<char, string>& huffmanCodes){
    if(!root) return;
    if(!root->left && !root->right){
        huffmanCodes[root->ch] = str;
        return;
    }
    generateCodes(root->left, str + "0", huffmanCodes);
    generateCodes(root->right, str + "1", huffmanCodes);
}

void printStats(long long inSize, long long outSize) {
    cout << "\n--- compression stats ---" << '\n';
    cout << "Original size: " << inSize << " bytes" << '\n';
    cout << "Compressed size: " << outSize << " bytes" << '\n';
    
    if (outSize > inSize) {
        cout << "Result: Expanded by " << (outSize - inSize) << " bytes (header overhead)" << '\n';
    } else {
        cout << "Result: Saved " << (inSize - outSize) << " bytes" << '\n';
        double ratio = 100.0 * (1.0 - (double)outSize / inSize);
        cout << "Ratio: " << fixed << setprecision(2) << ratio << "% compression" << '\n';
    }
}

void freeTree(Node* root) {
    if (!root) return;
    
    freeTree(root->left);
    freeTree(root->right);
    delete root;
}

void compressFile(string inputFile, string outputFile) {
    ifstream in(inputFile, ios::binary);

    if(!in.is_open()){
        cout << "error: couldn't open input file: " << inputFile << '\n'; 
        return;
    }

    unordered_map<char, int> freqMap;
    long long totalChars = 0;
    char ch;

    while(in.get(ch)){
        freqMap[ch] += 1;
        totalChars += 1;
    }

    in.clear(); in.seekg(0);

    if(totalChars == 0){
        cout << "File is empty!" << '\n';
        return;
    }

    priority_queue<Node*, vector<Node*>, Compare> pq;

    for(const auto& pair : freqMap){
        pq.push(new Node(pair.first, pair.second));
    }

    if (pq.size() == 1) {
        Node* child = pq.top(); pq.pop();
        pq.push(new Node('\0', child->freq, child, nullptr));
    }

    while(pq.size() > 1){
        Node* left = pq.top(); pq.pop();
        Node* right = pq.top(); pq.pop();
        int sum = left->freq + right->freq;
        pq.push(new Node('\0', sum, left, right));
    }

    Node* root = pq.top();

    unordered_map<char, string> huffmanCodes;
    generateCodes(root, "", huffmanCodes);

    ofstream out(outputFile, ios::binary);

    // writing the header
    out.write(reinterpret_cast<char*>(&totalChars), sizeof(totalChars));

    int mapSize = freqMap.size();
    out.write(reinterpret_cast<char*>(&mapSize), sizeof(mapSize));

    for(const auto& pair : freqMap){
        out.write(&pair.first, sizeof(char));
        out.write(reinterpret_cast<const char*>(&pair.second), sizeof(int));
    }

    // writing the data
    char buffer = 0;
    int bitCount = 0;

    while(in.get(ch)){
        string code = huffmanCodes[ch];
        for(char bit : code){
            if(bit == '1'){ // only set the bit if it's 1, otherwise don't (buffer is 0)
                buffer = buffer | (1 << (7 - bitCount));
            }

            bitCount += 1;

            if(bitCount == 8){
                out.put(buffer);
                buffer = 0;
                bitCount = 0;
            }
        }
    }

    if(bitCount > 0){
        out.put(buffer);
    }

    cout << "\nCompression successful! Output: " << outputFile << '\n';

    long long compressedSize = out.tellp();

    printStats(totalChars, compressedSize);

    in.close();
    out.close();
    freeTree(root);
}

void decompressFile(string inputFile, string outputFile) {
    ifstream in(inputFile, ios::binary);
    if(!in.is_open()){
        cout << "error: couldn't open compressed file: " << inputFile << '\n'; 
        return;
    }

    // read header
    long long totalChars;
    in.read(reinterpret_cast<char*>(&totalChars), sizeof(totalChars));

    int mapSize;
    in.read(reinterpret_cast<char*>(&mapSize), sizeof(mapSize));

    unordered_map<char, int> freqMap;
    for(int i = 0; i < mapSize; i++){
        char c;
        int f;
        in.read(&c, sizeof(char));
        in.read(reinterpret_cast<char*>(&f), sizeof(int));
        freqMap[c] = f;
    }

    priority_queue<Node*, vector<Node*>, Compare> pq;

    for(const auto& pair : freqMap){
        pq.push(new Node(pair.first, pair.second));
    }

    if (pq.size() == 1) {
        Node* child = pq.top(); pq.pop();
        pq.push(new Node('\0', child->freq, child, nullptr));
    }

    while(pq.size() > 1){
        Node* left = pq.top(); pq.pop();
        Node* right = pq.top(); pq.pop();
        int sum = left->freq + right->freq;
        pq.push(new Node('\0', sum, left, right));
    }

    Node* root = pq.top();

    ofstream out(outputFile, ios::binary);
    Node* curr = root;
    char byte;
    long long count = 0;

    while(in.get(byte) && count < totalChars){
        for(int i = 7; i >= 0; i--){
            int bit = (byte >> i) & 1;

            if(bit == 0)
                curr = curr->left;
            else
                curr = curr->right;

            if(!curr->left && !curr->right){
                out.put(curr->ch);
                count += 1;
                curr = root;

                if(count == totalChars)
                    break;
            }
        }
    }

    cout << "\nDecompression successful! Output: " << outputFile << '\n';

    in.close();
    out.close();
    freeTree(root);
}