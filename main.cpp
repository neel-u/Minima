#include <iostream>
#include "huffman.hpp"

using namespace std;

int main(){
    compressFile("sample.txt", "out.bin");
    decompressFile("out.bin", "restored.txt");
    return 0;
}