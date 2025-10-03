#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct MinHeapNode {
    unsigned char data;
    unsigned freq;
    struct MinHeapNode *left, *right;
} MinHeapNode;

MinHeapNode* newNode(unsigned char data) {
    MinHeapNode* temp = (MinHeapNode*)malloc(sizeof(MinHeapNode));
    temp->left = temp->right = NULL;
    temp->data = data;
    temp->freq = 0;
    return temp;
}

MinHeapNode* readTreeFromFile(FILE* fp) {
    int bit = fgetc(fp);
    
    if (bit == EOF) {
        return NULL;
    }
    
    if (bit == 1) {
        unsigned char data = fgetc(fp);
        return newNode(data);
    } else {
        MinHeapNode* node = newNode('$');
        node->left = readTreeFromFile(fp);
        node->right = readTreeFromFile(fp);
        return node;
    }
}

void decompressFile(const char* inputFile, const char* outputFile) {
    FILE* fin = fopen(inputFile, "rb");
    if (!fin) {
        printf("Error: Cannot open compressed file\n");
        return;
    }

    long fileSize;
    if (fread(&fileSize, sizeof(long), 1, fin) != 1) {
        printf("Error: Cannot read file size\n");
        fclose(fin);
        return;
    }

    MinHeapNode* root = readTreeFromFile(fin);
    if (!root) {
        printf("Error: Cannot read Huffman tree\n");
        fclose(fin);
        return;
    }

    FILE* fout = fopen(outputFile, "wb");
    if (!fout) {
        printf("Error: Cannot create output file\n");
        fclose(fin);
        return;
    }

    MinHeapNode* current = root;
    long decodedCount = 0;
    unsigned char byte;

    while (fread(&byte, 1, 1, fin) && decodedCount < fileSize) {
        for (int i = 7; i >= 0 && decodedCount < fileSize; i--) {
            int bit = (byte >> i) & 1;
            
            if (bit == 0)
                current = current->left;
            else
                current = current->right;

            if (!current->left && !current->right) {
                fwrite(&current->data, 1, 1, fout);
                decodedCount++;
                current = root;
            }
        }
    }

    fclose(fin);
    fclose(fout);
    printf("File decompressed successfully: %s\n", outputFile);
}

void freeTree(MinHeapNode* root) {
    if (!root) return;
    freeTree(root->left);
    freeTree(root->right);
    free(root);
}

int main(int argc, char* argv[]) {
    if (argc != 3) {
        printf("Usage: %s <compressed_file> <output_file>\n", argv[0]);
        return 1;
    }

    decompressFile(argv[1], argv[2]);
    return 0;
}
