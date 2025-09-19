#include "stdio.h"
#include "stdlib.h"
typedef int element_List;
typedef struct Node
{
    element_List data; // 节点该节点数据
    struct Node *next; // 下一个节点位置
} Node;                // 节点结构体
typedef struct
{
    Node *head;  // 第一个节点地址
    size_t size; // 节点个数
} Linkedlist;
/***
 * @brief 初始化链表
 * @param Linkedlist *List 链表
 */
void InitLinkedList(Linkedlist *List)
{
    List->head = NULL;
    List->size = 0;
}
/**
 * @brief 返回指定位置的上一个节点
 * @param LinkedList *list
 * @param size_t index
 * @return Node * 指定位置的上一个节点
 */
Node *getPrevNode(Linkedlist *list, size_t index)
{ // shift + alt + f对齐代码
    // ctrl + shift + [或者]实现收缩代码
    Node *prev_node = list->head; // 创建节点保存数据，默认为第一个节点
    for (size_t i = 1; i < index; i++)
    {
        prev_node = prev_node->next; // 依次获得下一个节点地址值
    }
    // 循环结束 prev_node为指定位置的上一个节点
    return prev_node;
}
/**
 * @brief 得到链表长度
 */
size_t GetLength_List(Linkedlist *List)
{
    return List->size;
}
/**
 * @brief 在指定位置插入元素
 * @param Linkedlist *list 链表
 * @param size_t index 位置
 * @param element_List element 新节点数据值
 */
void InsertAt_List(Linkedlist *list, size_t index, element_List element)
{
    // 下标在合理范围内
    if (index > list->size)
    {
        printf("节点不在合理范围内");
        return;
    }
    // 创建新节点，分配内存空间存放节点,该节点得到随机地址
    Node *new_node = malloc(sizeof(Node));
    new_node->data = element;
    new_node->next = NULL;
    // 如果插入链表头部;
    if (index == 0)
    {
        new_node->next = list->head;
        list->head = new_node;
    }
    else
    {
        // 插入其他位置
        Node *prev_node = getPrevNode(list, index); // 去除第一个节点
        new_node->next = prev_node->next;
        prev_node->next = new_node;
    }
    // 链表自增
    list->size++;
}
void InsertEnd_List(Linkedlist *list, element_List element) // 在最后添加新元素
{
    InsertAt_List(list, list->size, element);
}
/**
 * @brief 释放内存
 * @param Linkedlist *list 链表本身
 */
void destroyLinkedkist(Linkedlist *list)
{
    // 获取当前节点
    Node *current_node = list->head;
    while (current_node != NULL)
    {
        Node *next_node = current_node->next;
        free(current_node); // free() 并不会立即清空内存内容，但它标记这块内存为可被系统回收
        current_node = next_node;
    }
    list->head = NULL;
    list->size = 0;
}
/**
 * @brief 删除指定位置的节点，并且把删除的节点的数据值保存到第三个参数中
 * @param Linkedlist *list 链表
 * @param size_t index 删除位置（索引）
 * @param element_List *delete_element 用于存储被删除的节点的数据值
 */
void deleteAt_list(Linkedlist *list, size_t index, element_List *delete_element)
{
    // 判断索引是否合理
    if (index > list->size - 1)
    {
        return;
    }
    Node *delete_node; // 保存将要删除的节点
    if (index == 0)
    { // 删除节点是第一个
        delete_node = list->head;
        list->head = delete_node->next;
    }
    else
    {
        // 删除节点不是第一个
        // 获取要删除节点的上一个节点
        Node *prev_node = getPrevNode(list, index);
        delete_node = prev_node->next;
        prev_node->next = delete_node->next;
    }
    *delete_element = delete_node->data;
    list->size--;
    free(delete_node);
}
/**
 * @brief 删除末尾元素
 * @param Linkedlist *list链表
 * @param element_List *deleted_element 用于存储被删除的元素
 */
void delectEnd(Linkedlist *list, element_List *deleted_element)
{
    deleteAt_list(list, list->size - 1, deleted_element);
}
/**
 * @brief 获取指定位置的节点的数据值
 * @param const Linkedlist *link 链表 const表示该链表无法改动
 * @param size_t index指定的位置，从0开始
 */
element_List getElementAt(Linkedlist *link, size_t index)
{
    if (index == 0)
    {
        return link->head->data;
    }
    if (index > link->size - 1)
    {
        return 0;
    }
    Node *perv_node = getPrevNode(link, index);
    return perv_node->next->data;
}
/**
 * @brief 修改指定位置的节点的数据值
 * @param Linkedlist *link 链表
 * @param size_t index 位置
 * @param element_List new_value 新的值
 */
void modifyAt(Linkedlist *link, size_t index, element_List new_value)
{
    if (index == 0)
    {
        link->head->data = new_value;
    }
    else
    {
        Node *perv_node = getPrevNode(link, index);
        perv_node->next->data = new_value;
    }
}
int main()
{
    Linkedlist link; // 定义
    InitLinkedList(&link);
    InsertEnd_List(&link, 100);
    InsertEnd_List(&link, 200);
    InsertEnd_List(&link, 300);
    InsertEnd_List(&link, 400);
    InsertEnd_List(&link, 500);
    InsertAt_List(&link, 0, 50);
    InsertAt_List(&link, 3, 250);
    element_List num;
    delectEnd(&link, &num);
    printf("第一次被删除的数据的值：%d\n", num);
    deleteAt_list(&link, 0, &num);
    printf("第二次被删除的数据的值：%d\n", num);
    printf("链表长度：%d\n", GetLength_List(&link));
    // 修改第二个元素
    modifyAt(&link, 1, 555);
    // 遍历链表
    size_t len = GetLength_List(&link);
    for (size_t i = 0; i < len; i++)
    {
        printf("节点值：%d\n", getElementAt(&link, i));
    }
    destroyLinkedkist(&link);
}