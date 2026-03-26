#include <iostream>
#include "huffman.hpp"
#include <limits>
#include <string>

using namespace std;

void printMenu(){

    cout << "\033[2J\033[1;1H"; // it clears the screen, moves the cursor to 1,1


    cout << "\n---------------------------------------\n";
    cout << "|       Huffman file compressor       |\n";
    cout << "---------------------------------------\n";
    cout << " 1. Shrink a file (Compress)\n";
    cout << " 2. Restore a file (Decompress)\n";
    cout << " 3. exit\n";
    cout << "---------------------------------------\n";
    cout << "choose (1-3): ";
}

bool pause() {
    cout << "\nPress Enter to return to menu (or type 'q' to quit): ";
    string input;
    getline(cin, input);

    if (input.empty()) {
        return true; 
    }

    if (input == "q" || input == "Q") {
        return false;
    }

    return true;
}

int main(){
    int choice;
    string inputFile, outputFile;

    while(true){
        printMenu();

        if (!(cin >> choice)) {
            cin.clear(); 
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "\nInvalid input. Please enter a number.\n";
            if (!pause()) break;
            continue;
        }

        if (choice == 3) {
            cout << "\nExiting program. Goodbye!\n\n";
            break;
        }

        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        if (choice == 1) {
            cout << "\n------------- compression -------------\n";
            cout << "Input filename (e.g., script.txt): ";
            getline(cin, inputFile);
            
            cout << "Output filename (e.g., compressed.huf): ";
            getline(cin, outputFile);
            
            cout << "\nCompressing...\n";
            compressFile(inputFile, outputFile);

            if (!pause()) break;
            
        } else if (choice == 2) {
            cout << "\n------------ decompression ------------\n";
            cout << "Compressed input filename (e.g., compressed.huf): ";
            getline(cin, inputFile);
            
            cout << "Restored output filename (e.g., restored.txt): ";
            getline(cin, outputFile);
            
            cout << "\nDecompressing...\n";
            decompressFile(inputFile, outputFile);
            
            if (!pause()) break;
            
        } else {
            cout << "\nplease 1 or 2 or 3\n";
            
            if (!pause()) break;
        }
    }

    return 0;
}