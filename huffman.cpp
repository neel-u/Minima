#include "huffman.hpp"
#include <iostream>
#include <fstream>
#include <unordered_map>

using namespace std;

struct Node {
    char ch;
    int freq;
    Node* left;
    Node* right;

    Node(char c, int f, Node* l = nullptr, Node* r = nullptr)
        : ch(c), freq(f), left(l), right(r) {}
};

void compressFile(string inputFile, string outputFile) {
    ifstream in(inputFile, ios::binary);

    if(!in.is_open()){
        cout << "error: can't open input file: " << inputFile << '\n'; 
        return;
    }

    unordered_map<char, int> freqMap;
    char ch;

    while(in.get(ch)){
        freqMap[ch] += 1;
    }

    cout << "Frequency Analysis" << endl;
    for (auto pair : freqMap) {
        char c = pair.first;
        int count = pair.second;

        cout << "Char: ";

        switch (c) {
            case '\n': cout << "\\n"; break; // print the text "\n"
            case '\t': cout << "\\t"; break; // print the text "\t"
            case '\r': cout << "\\r"; break; // print the text "\r"
            case ' ':  cout << "' '"; break; // put quotes around space
            default:   cout << c;            // print normal characters
        }

        cout << " | Count: " << count << endl;
    }

    in.clear(); in.seekg(0); in.close();
}

void decompressFile(string inputFile, string outputFile) {

}