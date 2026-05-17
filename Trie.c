#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
struct Trie
{
    struct Trie* child[26];
    bool EOW;
};
struct Trie* create()
{
    struct Trie* root = (struct Trie*) malloc (sizeof(struct Trie));
    for(int i =0; i<26; i++)
    {
        root->child[i] = NULL;
    }
    root->EOW = false;
    return root;
}
struct Trie* insert(struct Trie*root, char word[])
{
    struct Trie* temp = root;
    for(int i=0; word[i] != '\0'; i++)
    {
        int index = word[i]-'a';
        if(temp->child[index] == NULL)
        {
            temp->child[index] = create();
        }
        temp = temp->child[index];
    }
    temp->EOW = true;
    return root;
}
void search(struct Trie*root, char word[])
{
    struct Trie* temp = root;
    
    for(int i=0; word[i] != '\0'; i++)
        {
            int index = word[i]-'a';
            if(temp->child[index] == NULL)
            {
                printf("not exist");
                return;
            }
            temp = temp->child[index];
        }
    if(temp->EOW == false)
    {
        printf("not exist");
    }
    else if(temp->EOW == true)
    {
        printf("found");
    }
}
void prefix(struct Trie*root, char prefix[])
{
   struct Trie* temp = root;
    
    for(int i=0; prefix[i] != '\0'; i++)
        {
            int index = prefix[i]-'a';
            if(temp->child[index] == NULL)
            {
                printf("not exist");
                return;
            }
            temp = temp->child[index];
        }
        printf("prefix exists");
}
int main()
{
    struct Trie* root = create();
    insert(root, "cat");
    insert(root, "car");
    insert(root, "cap");
    insert(root, "dog");
    insert(root, "kitchen");
    search(root, "car");
    prefix(root, "kit");
    
    return 0;
}