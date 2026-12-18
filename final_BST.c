#include <stdio.h>
#include <stdlib.h>

struct node
{
    int data;
    struct node *left;
    struct node *right;
};

//Global variable for the root of the BST
struct node *root = NULL;

//Function to create a new node
struct node *createnode(int x)
{
    printf("Createnode function called\n");
    struct node *newnode;
    newnode = (struct node *)malloc(sizeof(struct node));
    newnode->data = x;
    newnode->left = NULL;
    newnode->right = NULL;
    return newnode;
}

//Function to traverse the BST in inorder, preorder, or postorder
void traverse(struct node *root)
{
    if (root == NULL)
    {
        return;
    }
    traverse(root->left);//inorder traversal
    printf("%d ", root->data);
    traverse(root->right);

    /*
    traverse(root->left);//postorder traversal
    printf("%d ", root->data);
    traverse(root->right);
    */

    /*
    traverse(root->left);//inorder traversal
    printf("%d ", root->data);
    traverse(root->right);
    */
}

//Function to insert a new node into the BST
struct node *insertBST(struct node *root, int value)
{
    if (root == NULL)
    {
        return createnode(value);
    }
    if (root->data < value)
        root->right = insertBST(root->right, value);
    else if (root->data > value)
        root->left = insertBST(root->left, value);

    return root;
}

//Function to find the maximum value node in the BST
struct node *findMax(struct node *root)
{
    while (root->right != NULL)
    {
        root = root->right;
    }
    return root;
}

//Function to delete a node from the BST
struct node *deleteBST(struct node *root, int value)
{
    if (root == NULL)
    {
        return root;
    }
    if (root->data < value)
    {
        root->right = deleteBST(root->right, value);
    }
    else if (root->data > value)
    {
        root->left = deleteBST(root->left, value);
    }
    else
    {
        if(root->left ==NULL && root->right == NULL)
        {
            struct node *temp = root->right;
            free(root);
            return temp;
        }
        else if(root->left == NULL)
        {
            struct node *temp = root->right;
            free(root);
            return temp;
        }
        else if(root->right == NULL)
        {
            struct node *temp = root->left;
            free(root);
            return temp;
        }
        else
        {
            struct node *temp = findMax(root->left);
            root->data = temp->data;
            root->left = deleteBST(root->left, temp->data);
        }
    }
    return root;
}

//Function to search an element in the BST
void searchBST(struct node *root, int value)
{
    if(root == NULL)
    {
        printf("Element does not exist\n");
        return;
    }

    if(root->data == value)
    {
        printf("Element exists in the BST\n");
    }
    else if(root->data < value)
    {
        searchBST(root->right, value);
    }
    else
    {
        searchBST(root->left, value);
    }
}

//Function to find the minimum value node in the BST
struct node *findMin(struct node *root)
{
    if(root == NULL)
    {
        return NULL;
    }

    while(root->left != NULL)
    {
        root = root->left;
    }

    return root;
}

//Function to count the leaf nodes in the BST or any subtree
int countLeaf(struct node *root)
{
    if(root == NULL)
    {
        return 0;
    }

    if(root->left == NULL && root->right == NULL)
    {
        return 1;
    }

    return countLeaf(root->left) + countLeaf(root->right);

    /*How to call it in main()
For the entire tree:
printf("Total leaf nodes: %d\n", countLeaf(root));


For any subtree:
printf("Leaf nodes in left subtree: %d\n", countLeaf(root->left));*/
}

//Function to find the height of the BST or any subtree
int findHeight(struct node *root)
{
    if(root == NULL)
    {
        return -1;
    }

    int leftHeight = findHeight(root->left);
    int rightHeight = findHeight(root->right);

    if(leftHeight > rightHeight)
    {
        return leftHeight + 1;
    }
    else
    {
        return rightHeight + 1;
    }

    /*How to call it in main()
For the entire tree:
printf("Height of the tree: %d\n", findHeight(root));


For the left subtree:
printf("Height of left subtree: %d\n", findHeight(root->left));


For the right subtree:
printf("Height of right subtree: %d\n", findHeight(root->right));*/
}
int main()
{
    root = insertBST(root, 10);
    insertBST(root, 2);
    insertBST(root, 5);
    insertBST(root, 15);
    insertBST(root, 13);
    insertBST(root, 1);
    insertBST(root, 20);
    insertBST(root, 7);
    printf("Inorder traversal of the binary search tree:\n");
    traverse(root);
    deleteBST(root, 10);
    printf("\nInorder traversal after deleting 10:\n");
    traverse(root);
    printf("\n");



    return 0;
}
