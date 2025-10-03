#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

#define MAX_TREE_HT 256

typedef struct MinHeapNode {
    unsigned char data;
    unsigned freq;
    struct MinHeapNode *left, *right;
} MinHeapNode;

typedef struct MinHeap {
    unsigned size;
    unsigned capacity;
    MinHeapNode** array;
} MinHeap;

typedef struct HuffmanCode {
    unsigned char symbol;
    char code[MAX_TREE_HT];
} HuffmanCode;

MinHeapNode* newNode(unsigned char data, unsigned freq) {
    MinHeapNode* temp = (MinHeapNode*)malloc(sizeof(MinHeapNode));
    temp->left = temp->right = NULL;
    temp->data = data;
    temp->freq = freq;
    return temp;
}

MinHeap* createMinHeap(unsigned capacity) {
    MinHeap* minHeap = (MinHeap*)malloc(sizeof(MinHeap));
    minHeap->size = 0;
    minHeap->capacity = capacity;
    minHeap->array = (MinHeapNode**)malloc(minHeap->capacity * sizeof(MinHeapNode*));
    return minHeap;
}

void swapMinHeapNode(MinHeapNode** a, MinHeapNode** b) {
    MinHeapNode* t = *a;
    *a = *b;
    *b = t;
}

void minHeapify(MinHeap* minHeap, int idx) {
    int smallest = idx;
    int left = 2 * idx + 1;
    int right = 2 * idx + 2;

    if (left < minHeap->size && minHeap->array[left]->freq < minHeap->array[smallest]->freq)
        smallest = left;

    if (right < minHeap->size && minHeap->array[right]->freq < minHeap->array[smallest]->freq)
        smallest = right;

    if (smallest != idx) {
        swapMinHeapNode(&minHeap->array[smallest], &minHeap->array[idx]);
        minHeapify(minHeap, smallest);
    }
}

MinHeapNode* extractMin(MinHeap* minHeap) {
    MinHeapNode* temp = minHeap->array[0];
    minHeap->array[0] = minHeap->array[minHeap->size - 1];
    --minHeap->size;
    minHeapify(minHeap, 0);
    return temp;
}

void insertMinHeap(MinHeap* minHeap, MinHeapNode* minHeapNode) {
    ++minHeap->size;
    int i = minHeap->size - 1;

    while (i && minHeapNode->freq < minHeap->array[(i - 1) / 2]->freq) {
        minHeap->array[i] = minHeap->array[(i - 1) / 2];
        i = (i - 1) / 2;
    }
    minHeap->array[i] = minHeapNode;
}

void buildMinHeap(MinHeap* minHeap) {
    int n = minHeap->size - 1;
    for (int i = (n - 1) / 2; i >= 0; --i)
        minHeapify(minHeap, i);
}

MinHeap* createAndBuildMinHeap(unsigned char data[], int freq[], int size) {
    MinHeap* minHeap = createMinHeap(size);
    for (int i = 0; i < size; ++i)
        minHeap->array[i] = newNode(data[i], freq[i]);
    minHeap->size = size;
    buildMinHeap(minHeap);
    return minHeap;
}

MinHeapNode* buildHuffmanTree(unsigned char data[], int freq[], int size) {
    MinHeapNode *left, *right, *top;
    MinHeap* minHeap = createAndBuildMinHeap(data, freq, size);

    while (minHeap->size != 1) {
        left = extractMin(minHeap);
        right = extractMin(minHeap);
        top = newNode('$', left->freq + right->freq);
        top->left = left;
        top->right = right;
        insertMinHeap(minHeap, top);
    }
    return extractMin(minHeap);
}

void storeCodes(MinHeapNode* root, char* code, int top, HuffmanCode* codes, int* codeCount) {
    if (root->left) {
        code[top] = '0';
        storeCodes(root->left, code, top + 1, codes, codeCount);
    }
    if (root->right) {
        code[top] = '1';
        storeCodes(root->right, code, top + 1, codes, codeCount);
    }
    if (!root->left && !root->right) {
        code[top] = '\0';
        codes[*codeCount].symbol = root->data;
        strcpy(codes[*codeCount].code, code);
        (*codeCount)++;
    }
}

void writeTreeToFile(FILE* fp, MinHeapNode* root) {
    if (!root) return;
    
    if (!root->left && !root->right) {
        fputc(1, fp);
        fputc(root->data, fp);
    } else {
        fputc(0, fp);
        writeTreeToFile(fp, root->left);
        writeTreeToFile(fp, root->right);
    }
}

void compressFile(const char* inputFile, const char* outputFile) {
    FILE* fin = fopen(inputFile, "rb");
    if (!fin) {
        printf("Error: Cannot open input file\n");
        return;
    }

    int freq[256] = {0};
    unsigned char ch;
    long fileSize = 0;

    while (fread(&ch, 1, 1, fin)) {
        freq[ch]++;
        fileSize++;
    }

    if (fileSize == 0) {
        printf("Error: Input file is empty\n");
        fclose(fin);
        return;
    }

    unsigned char data[256];
    int freqArr[256];
    int size = 0;

    for (int i = 0; i < 256; i++) {
        if (freq[i] > 0) {
            data[size] = (unsigned char)i;
            freqArr[size] = freq[i];
            size++;
        }
    }

    MinHeapNode* root = buildHuffmanTree(data, freqArr, size);

    HuffmanCode codes[256];
    char code[MAX_TREE_HT];
    int codeCount = 0;
    storeCodes(root, code, 0, codes, &codeCount);

    FILE* fout = fopen(outputFile, "wb");
    if (!fout) {
        printf("Error: Cannot create output file\n");
        fclose(fin);
        return;
    }

    fwrite(&fileSize, sizeof(long), 1, fout);
    writeTreeToFile(fout, root);

    rewind(fin);
    unsigned char buffer = 0;
    int bitCount = 0;

    while (fread(&ch, 1, 1, fin)) {
        char* huffCode = NULL;
        for (int i = 0; i < codeCount; i++) {
            if (codes[i].symbol == ch) {
                huffCode = codes[i].code;
                break;
            }
        }

        for (int i = 0; huffCode[i] != '\0'; i++) {
            if (huffCode[i] == '1')
                buffer |= (1 << (7 - bitCount));
            bitCount++;

            if (bitCount == 8) {
                fwrite(&buffer, 1, 1, fout);
                buffer = 0;
                bitCount = 0;
            }
        }
    }

    if (bitCount > 0) {
        fwrite(&buffer, 1, 1, fout);
    }

    fclose(fin);
    fclose(fout);
    printf("File compressed successfully: %s\n", outputFile);
}

int main(int argc, char* argv[]) {
    if (argc != 3) {
        printf("Usage: %s <input_file> <output_file>\n", argv[0]);
        return 1;
    }

    compressFile(argv[1], argv[2]);
    return 0;
}
