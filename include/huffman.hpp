#include <vector>
#include <string>
struct Node {
    unsigned char data;
    int frequency;
    Node* left;
    Node* right;

    Node() : data(0), frequency(0), left(nullptr), right(nullptr) {}
    Node(char c) {
        this->data=c;
        frequency=1;
        left=nullptr;
        right=nullptr;
    }
    Node(char c,int freq) {
        this->data=c;
        frequency=freq;
        left=nullptr;
        right=nullptr;
    }
};

struct compare {
    bool operator()(Node* a, Node* b) {
        if (a->frequency!=b->frequency) return a->frequency>b->frequency;
        else return a->data<b->data;
    }
};

std::vector<int> calculateFrequencies(std::string& s); 
Node* buildtree(std::vector<int>& frequencies);
void dfs(Node* root, std::string& currentPath, std::vector<std::string>& encoding);
std::vector<std::string> encode(Node*);
void compressFile(const std::string& inputFileName, const std::string& outputFileName);
void decompressFile(const std::string& inputFilename, const std::string& outputFilename);