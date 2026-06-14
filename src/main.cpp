#include "huffman.hpp"
#include <iostream>



int main(int argc, char* argv[]) {
    if (argc!=4) {
        std::cout<<"Usage : "<<std::endl;
        std::cout<<" compression : ./huffman -c <input_file> <output_file ( compressed ) > "<<std::endl;
        std::cout<<" compression : ./huffman -d <input_file> <output_file ( decompressed ) > "<<std::endl;
        return -1;
    }
    std::string mode=argv[1];
    std::string inputFile=argv[2];
    std::string outputFile=argv[3];

    if (mode=="-c") {
        std::cout<<"compressing : "<<inputFile << " into "<<outputFile<<std::endl;
        compressFile(inputFile,outputFile);
        std::cout<<"compression completed"<<std::endl;
    }
    else if (mode=="-d") {
        std::cout<<"decompressing : "<<inputFile << " into "<<outputFile<<std::endl;
        decompressFile(inputFile,outputFile);
        std::cout<<"decompression completed"<<std::endl;
    }
    else {
        std::cerr<< "Error : invailid mode"<<std::endl;
        return -1;
    }
    return 0;
}