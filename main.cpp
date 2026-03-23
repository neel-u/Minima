#include <iostream>
#include "huffman.hpp"

using namespace std;

int main(){
    compressFile("sample.txt", "out.bin");
    return 0;
}