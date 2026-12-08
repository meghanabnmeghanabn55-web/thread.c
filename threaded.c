#include <stdio.h>
#include <stdlib.h>

struct node
{
    int data;
    struct node *left, *right;
    int lthread, rthread;
};

typedef struct node *NODE;

NODE createNode(int data)
{
    NODE temp = malloc(sizeof(struct node));
    temp->data = data;
    temp->left = NULL;
    temp->right = NULL;
    temp->lthread = 1;
    temp->rthread = 1;
    return temp;
}

NODE insert(NODE root, int data)
{
    NODE ptr = root, parent = NULL;

    while (ptr != NULL)
    {
        if (data == ptr->data)
            return root;

        parent = ptr;

        if (data < ptr->data)
        {
            if (ptr->lthread == 0)
                ptr = ptr->left;
            else
                break;
        }
        else
        {
            if (ptr->rthread == 0)
                ptr = ptr->right;
            else
                break;
        }
    }

    NODE temp = createNode(data);

    if (parent == NULL)
        root = temp;

    else if (data < parent->data)
    {
        temp->left = parent->left;
        temp->right = parent;

        parent->lthread = 0;
        parent->left = temp;

        if (temp->left != NULL &&
            temp->left->rthread == 1)
            temp->left->right = temp;
    }
    else
    {
        temp->right = parent->right;
        temp->left = parent;

        parent->rthread = 0;
        parent->right = temp;

        if (temp->right != NULL &&
            temp->right->lthread == 1)
            temp->right->left = temp;
    }

    return root;
}

void search(NODE root, int key)
{
    NODE ptr = root;

    while (ptr != NULL)
    {
        if (key == ptr->data)
        {
            printf("Element found\n");
            return;
        }

        if (key < ptr->data)
        {
            if (ptr->lthread == 1)
                break;
            ptr = ptr->left;
        }
        else
        {
            if (ptr->rthread == 1)
                break;
            ptr = ptr->right;
        }
    }

    printf("Element not found\n");
}

void inorder(NODE root)
{
    NODE ptr = root;

    if (ptr == NULL)
        return;

    while (ptr->lthread == 0)
        ptr = ptr->left;

    while (ptr != NULL)
    {
        printf("%d ", ptr->data);

        if (ptr->rthread == 1)
            ptr = ptr->right;
        else
        {
            ptr = ptr->right;

            while (ptr->lthread == 0)
                ptr = ptr->left;
        }
    }
}

int main()
{
    NODE root = NULL;
    int n, i, data, key;

    printf("Enter number of nodes: ");
    scanf("%d", &n);

    printf("Enter node values:\n");

    for (i = 0; i < n; i++)
    {
        scanf("%d", &data);
        root = insert(root, data);
    }

    printf("\nInorder Traversal: ");
    inorder(root);

    printf("\nEnter element to search: ");
    scanf("%d", &key);

    search(root, key);

    return 0;
}
