#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct Node {
    int data;
    struct Node *left;
    struct Node *right;
} Node;

Node* createNode(int value) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    if (!newNode) {
        return NULL;
    }
    newNode->data = value;
    newNode->left = NULL;
    newNode->right = NULL;
    return newNode;
}

Node* insert(Node* root, int value) {
    if (root == NULL) {
        return createNode(value);
    }
    if (value >= root->data) {
        root->left = insert(root->left, value);
    } else {
        root->right = insert(root->right, value);
    }
    return root;
}

int replace(Node* root) {
    if (root == NULL) {
        return 0;
    }

    int oldVal = root->data;
    int leftSum = replace(root->left);
    int rightSum = replace(root->right);

    root->data = leftSum + rightSum;

    return oldVal + root->data;
}

void writeInOrderToFile(Node* root, FILE* fp) {
    if (root == NULL) return;
    writeInOrderToFile(root->left, fp);
    fprintf(fp, "%d ", root->data);
    writeInOrderToFile(root->right, fp);
}

void freeTree(Node* root) {
    if (root == NULL) return;
    freeTree(root->left);
    freeTree(root->right);
    free(root);
}

int main() {
    int n = 10;
    Node* root = NULL;

    srand((unsigned int)time(NULL));

    for (int i = 0; i < n; i++) {
        int val = 11 + rand() % 79; // raspon <10, 90>, tj. [11, 89]
        root = insert(root, val);
    }

    FILE* fp = fopen("inorder.txt", "w");
    if (!fp) {
        perror("Greska pri otvaranju datoteke");
        freeTree(root);
        return 1;
    }

    fprintf(fp, "Nakon insert (a): ");
    writeInOrderToFile(root, fp);
    fprintf(fp, "\n");

    replace(root);

    fprintf(fp, "Nakon replace (b): ");
    writeInOrderToFile(root, fp);
    fprintf(fp, "\n");

    fclose(fp);
    freeTree(root);
    return 0;
}