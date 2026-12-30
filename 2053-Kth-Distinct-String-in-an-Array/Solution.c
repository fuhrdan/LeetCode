// This is my slow hash table solution
/*
char* kthDistinct(char** arr, int arrSize, int k) {

    int hashTable[10001] = {0};
    if(arrSize==2)
    {
        if(strcmp(arr[0],arr[1])==0) return "";
    }
    int count = 1;
    int this = 0;
    for(int i = 0; i < arrSize; i++)
    {
        for(int j = 0; j < arrSize; j++)
        {
            if((strcmp(arr[i],arr[j])==0)&&(i != j))
            {
//                printf("Match\n");
                this = 1;
            }
            else
            {
//                printf("No Match arr[%d] = %s and arr[%d] == %s\n",i,arr[i],j,arr[j]);
            }
        }
        if(this == 0)
        {
//            printf("Added arr[%d] = %s to retChar[%d]\n",i,arr[i],count);
            hashTable[count++] = i;
        }
        this = 0;
    }
//    printf("%d <= %d\n",k,count);
    if((k) <= count)
    {
//        printf("Returning retchar[%d] = %s",k,arr[hashTable[k]]);
        return arr[hashTable[k]];
    }
    else
    {
        return "";
    }
}
*/
// This is ChatGPT optimized solution (after I asked them to use hash tables for speed)
#define MAX_STR_LEN 100
#define HASH_SIZE 10007

typedef struct Node {
    char *str;
    int count;
    struct Node *next;
} Node;

unsigned int hash(const char *str) {
    unsigned int hash = 0;
    while (*str) {
        hash = (hash * 31) + *str++;
    }
    return hash % HASH_SIZE;
}

void insert(Node **hashTable, const char *str) {
    unsigned int index = hash(str);
    Node *node = hashTable[index];
    while (node) {
        if (strcmp(node->str, str) == 0) {
            node->count++;
            return;
        }
        node = node->next;
    }
    Node *newNode = (Node *)malloc(sizeof(Node));
    newNode->str = strdup(str);
    newNode->count = 1;
    newNode->next = hashTable[index];
    hashTable[index] = newNode;
}

int getCount(Node **hashTable, const char *str) {
    unsigned int index = hash(str);
    Node *node = hashTable[index];
    while (node) {
        if (strcmp(node->str, str) == 0) {
            return node->count;
        }
        node = node->next;
    }
    return 0;
}

char* kthDistinct(char **arr, int arrSize, int k) {
    Node *hashTable[HASH_SIZE] = {0};
    
    for (int i = 0; i < arrSize; i++) {
        insert(hashTable, arr[i]);
    }

    int distinctCount = 0;
    for (int i = 0; i < arrSize; i++) {
        if (getCount(hashTable, arr[i]) == 1) {
            distinctCount++;
            if (distinctCount == k) {
                for (int j = 0; j < HASH_SIZE; j++) {
                    Node *node = hashTable[j];
                    while (node) {
                        Node *temp = node;
                        node = node->next;
                        free(temp->str);
                        free(temp);
                    }
                }
                return arr[i];
            }
        }
    }
    
    for (int j = 0; j < HASH_SIZE; j++) {
        Node *node = hashTable[j];
        while (node) {
            Node *temp = node;
            node = node->next;
            free(temp->str);
            free(temp);
        }
    }
    return "";
}