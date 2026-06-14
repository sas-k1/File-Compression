#include "huffman.hpp"
#include <iostream>
#include <vector>
#include <queue>
#include <fstream>
#include <filesystem>

std::vector<int> calculateFrequencies( std::string& s) {
    std::vector<int> freq(256,0);
    for (const char c : s) freq[(unsigned char)c]++;
    return freq;
}

Node* buildtree(std::vector<int>& frequencies) {
    std::priority_queue<Node*, std::vector<Node*> , compare> q;
    for (int c=0;c<256;c++) {
        if (frequencies[c]>0) {
            q.push(new Node(c,frequencies[c]));
        }
    }
    Node* root=nullptr;
    while(!q.empty()) {
        Node* a=q.top();
        q.pop();
        if (q.empty()) {
            root=a;
        }
        else {
            Node* b=q.top();
            q.pop();
            Node* merged=new Node(std::min(a->data,b->data),a->frequency+b->frequency);
            if (a->frequency<b->frequency || (a->frequency==b->frequency && a->data<b->data)) {
                merged->left=a;
                merged->right=b;
            }
            else {
                merged->left=b;
                merged->right=a;
            }
            q.push(merged);
        }
    }
    return root;
}

void dfs(Node* root, std::string& currentPath, std::vector<std::string>& encoding) {
    if (root==nullptr) return;
    if (root->left==nullptr && root->right==nullptr) {
        encoding[root->data]=currentPath;
    }
    else {
        currentPath.push_back('0');
        if (root->left!=nullptr) dfs(root->left,currentPath,encoding);
        currentPath.back()='1';
        if (root->right!=nullptr) dfs(root->right,currentPath,encoding);
        currentPath.pop_back();
    }
    
}

std::vector<std::string> encode(Node* root) {
    std::vector<std::string> encoding(256,"");
    std::string currentPath="";
    dfs(root,currentPath,encoding);
    return encoding;
}

void compressFile(const std::string& inputFileName, const std::string& outputFileName) {
    std::ifstream inFile(inputFileName, std::ios::binary);
    if (!inFile.is_open()) {
        std::cerr << "Error opening input file."<<std::endl;
        return;
    }

    std::string text{std::istreambuf_iterator<char>(inFile),std::istreambuf_iterator<char>()};
    inFile.close();

    std::vector<int> freq=calculateFrequencies(text);
    Node* root=buildtree(freq);
    std::vector<std::string> codes=encode(root);

    std::ofstream outFile(outputFileName,std::ios::binary);
    
    int uniqueCount=0;
    for (int i=0;i<256;i++) {
        if (freq[i]>0) uniqueCount++;
    }

    outFile.write(reinterpret_cast<char*>(&uniqueCount),sizeof(uniqueCount));
    
    int totalCharCount=0;
    for (int i=0;i<256;i++) {
        if (freq[i]>0) {
            unsigned char c=(unsigned char)i;
            outFile.write(reinterpret_cast<char*>(&c),sizeof(c));
            outFile.write(reinterpret_cast<char*>(&freq[i]),sizeof(freq[i]));
        }
        totalCharCount+=freq[i];
    }
    outFile.write(reinterpret_cast<char*>(&totalCharCount),sizeof(totalCharCount));

    int bitcount=0;
    unsigned char curr=0;
    for (unsigned char letter : text) {
        for (char c : codes[(int)letter]) {
            curr=((curr<<1)|(c=='1'));
            bitcount++;
            if (bitcount==8) {
                bitcount=0;
                outFile.write(reinterpret_cast<char*>(&curr),sizeof(curr));
                bitcount=0;
                curr=0;
            }
        }
    }
    if (bitcount>0) {
        curr=curr<<(8-bitcount);
        outFile.write(reinterpret_cast<char*>(&curr),sizeof(curr));
    }
    outFile.close();

    unsigned long long originalSize=std::filesystem::file_size(inputFileName);
    unsigned long long compressedSize=std::filesystem::file_size(outputFileName);
    std::cout<<"   Original size = "<<originalSize<<" bytes\n";
    std::cout<<" Compressed size = "<<compressedSize<<" bytes\n";
    std::cout<<" Compression = "<<100-int(100*double(compressedSize)/double(originalSize))<<"%"<<std::endl;

}

void decompressFile(const std::string& inputFilename, const std::string& outputFilename) {
    std::ifstream inFile(inputFilename,std::ios::binary);

    if (!inFile.is_open()) {
        std::cerr<<"Error opening the file."<<std::endl;
    }
    int uniqueCount;
    inFile.read(reinterpret_cast<char*>(&uniqueCount),sizeof(uniqueCount));
    std::vector<int> freq(256,0);
    for (int i=0;i<uniqueCount;i++) {
        unsigned char c;
        int f;
        inFile.read(reinterpret_cast<char*>(&c),sizeof(c));
        inFile.read(reinterpret_cast<char*>(&f),sizeof(f));
        freq[c]=f;
    }
    int totalCount=0;
    inFile.read(reinterpret_cast<char*>(&totalCount),sizeof(totalCount));

    Node* root=buildtree(freq);
    if (root==nullptr) return;

    Node* currNode=root;
    int charsDecoded=0;
    unsigned char byte=0;
    std::ofstream outFile(outputFilename);
    while(inFile.read(reinterpret_cast<char*>(&byte),sizeof(byte))) {
        for (int i=7;i>=0;i--) {
            int bit=((byte>>i)&1);
            if (bit==0) currNode=currNode->left;
            else currNode=currNode->right;

            if (currNode->left==nullptr && currNode->right==nullptr) {
                outFile.put(currNode->data);
                currNode=root;
                charsDecoded++;
            }
            if (charsDecoded==totalCount) break;

        }
        if (charsDecoded==totalCount) break;
        
    }
    inFile.close();
    outFile.close();

}