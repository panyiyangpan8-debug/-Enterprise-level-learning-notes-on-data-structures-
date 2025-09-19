#include"stdio.h"
// 定义顺序存储的线性表结构体
typedef struct SeqList {
    int *data;      // 存储数据的动态数组
    int capacity;   // 当前数组容量
    int length;     // 当前有效元素个数
} SeqList;

// 初始化顺序表
void initList(SeqList* list, int size) {
    list->data = (int*)malloc(size * sizeof(int));  // 分配内存
    //malloc函数是一种动态分配内存的函数，从堆中分配指定大小的连续内存块，并返回指向该内存块起始位置的指针
    if (list->data == NULL) {
        printf("内存分配失败\n");
        exit(1);
    }
    list->capacity = size;
    list->length = 0;
}

// 在顺序表末尾插入元素
void append(SeqList* list, int value) {
    if (list->length >= list->capacity) {
        // 如果当前容量不足，则扩容为原来的两倍
        list->capacity *= 2;
        list->data = (int*)realloc(list->data, list->capacity * sizeof(int));
        if (list->data == NULL) {
            printf("内存重新分配失败\n");
            exit(1);
        }
    }
    list->data[list->length++] = value;
}

// 打印顺序表中的所有元素
void printList(SeqList* list) {
    for (int i = 0; i < list->length; i++) {
        printf("%d ", list->data[i]);
    }
    printf("\n");
}

// 定义链表节点结构体
typedef struct Node {
    int data;           // 数据域
    struct Node *next;  // 指针域，指向下一个节点
} Node;

// 创建新节点的函数
Node* createNode(int data) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    if (newNode == NULL) {
        printf("内存分配失败\n");
        exit(1);
    }
    newNode->data = data;
    newNode->next = NULL;
    return newNode;
}

// 在链表末尾插入节点的函数
void append(Node** head, int data) {
    Node* newNode = createNode(data);
    if (*head == NULL) {
        *head = newNode;
    } else {
        Node* temp = *head;
        while (temp->next != NULL) {
            temp = temp->next;
        }
        temp->next = newNode;
    }
}

// 打印链表的函数
void printList(Node* head) {
    Node* temp = head;
    while (temp != NULL) {
        printf("%d -> ", temp->data);
        temp = temp->next;
    }
    printf("NULL\n");
}
int main()
{
    return 0;
}