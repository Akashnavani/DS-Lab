//A department enters student marks ranging from 1 to 100. Create a binary search tree based on the student marks. Print the marks in sorted order. Find the highest and lowest marks obtained. Search whether a particular mark is available or not.

#include<stdio.h>
#include<stdlib.h>
#include<stdbool.h>

struct node {
    int data;
    struct node* right;
    struct node* left;
};

bool empty(struct node* root) {
    return (root == NULL);
}

struct node* insert(struct node* root, int item) {
    struct node* newnode = (struct node*)malloc(sizeof(struct node));
    newnode->data = item;
    newnode->left = newnode->right = NULL;
    if(empty(root)) {
        return newnode;        
    }
    else if(item > root->data) {
        root->right = insert(root->right, item);
    }
    else if(item < root->data) {
        root->left = insert(root->left, item);
    }
    return root;
}

void inorder(struct node* root) {
    if(!empty(root)) {
        inorder(root->left);
        printf(" %d", root->data);
        inorder(root->right);
    }
}

int max(struct node* root) {
    if(!empty(root)) {
        if(root->right != NULL) {
            max(root->right);     
        }
        else 
            return root->data;
    }
}

int min(struct node* root) {
    if(!empty(root)) {
        if(root->left != NULL) {
            min(root->left);
        }
        else
            return root->data;
    }
}

bool search(struct node* root, int ele) {
    if(empty(root)) {
        return false;
    }
    else if(ele < root->data) {
        return search(root->left, ele);
    }
    else if(ele > root->data) {
        return search(root->right, ele);
    }
    else {
        return true;
    }
}

struct node* delete(struct node* root, int item) {
    if(empty(root)) {
        return root;
    }
    else if(item < root->data) {
        root->left = delete(root->left, item);
        return root;
    }
    else if(item > root->data) {
        root->right = delete(root->right, item);
        return root;
    }
    else if((root->left == NULL) && (root->right == NULL)) {
        free(root);
        return NULL;
    }
    else if(root->left == NULL) {
        struct node* temp = root->right;
        free(root);
        return temp;
    }
    else if(root->right == NULL){
        struct node* temp = root->left;
        free(root);
        return temp;
    }
    else {
        int minimum = min(root->right);
        root->data = minimum;
        root->right = delete(root->right, minimum);
        return root;
    }
}

void liberate(struct node* root) {
    if(root!=NULL) {
        liberate(root->right);
        liberate(root->left);
        free(root);
    }
}

int main(void) {
    struct node* root = NULL;
    printf("1. Insert marks\n2. Delete marks\n3. Print marks in order\n4. Find maximum marks\n5. Find minimum marks\n6. Search marks\n7. Exit\n");
    while(true) {
        int choice, item;
        printf("Enter your choice: ");
        scanf("%d", &choice);
        switch(choice) {
            case 1:
                printf("Enter the marks to be inserted: ");
                scanf("%d", &item);
                root = insert(root, item);
                break;
            case 2: 
                printf("Enter the marks to be deleted: ");
                scanf("%d", &item);
                root = delete(root, item);
                break;
            case 3:
                inorder(root);
                printf("\n");
                break;
            case 4:
                printf("%d\n", max(root));
                break;
            case 5:
                printf("%d\n", min(root));
                break;
            case 6:
                printf("Enter the marks to be searched: ");
                scanf("%d", &item);
                if(search(root, item)) {
                    printf("Item is found!\n");
                }
                else {
                    printf("Item is not found!\n");
                }
                break;
            case 7: 
                liberate(root);
                printf("Exiting...\n");
                exit(0);
            default:
                printf("Invalid choice! Please try again.\n");
        }
    }
}