#include "stdio.h"
#include "stdlib.h"
typedef int element_t;
// 定义栈结构体
typedef struct
{
    element_t *data; // 存储栈的元素，指向一块连续存储的内存空间
    size_t capacity; // 容量
    size_t size;     // 已添加元素个数
} Stack;
/**
 * @brief 初始化栈
 * @param Stack *stack 栈
 * @param size_t initCapacity 栈容量
 */
void initStack(Stack *stack, size_t initCapacity)
{
    // malloc是按字节大小进行分配，这里给data从栈分配了一个具体大小的地址
    stack->data = (element_t *)malloc(sizeof(element_t) * initCapacity); // 得到的地址例如数组一样排放，和数组一样使用
    // 初始化成员
    stack->capacity = initCapacity;
    stack->size = 0;
}
/**
 * @brief 释放栈的内存
 * @param Stack *stack 栈
 */
void destroyStack(Stack *stack)
{
    // free里面的参数是一段地址
    free(stack->data);
    stack->capacity = 0;
    stack->size = 0;
}
/**
 * @brief 得到栈大小
 * @param stack
 * @return size_t
 */
size_t getSize(const Stack *stack)
{
    return stack->size;
    // 这里有一个注释插件，输入/**+回车就可以自动识别函数生成注释
}
/**
 * @brief 遍历栈
 *
 * @param stack
 */
void printStack(Stack *stack)
{
    for (size_t i = 0; i < stack->size; i++)
    {
        printf("%d ", stack->data[i]);
    }
}
/**
 * @brief 入栈
 * 
 * @param stack 栈
 * @param element 入栈数据
 */
void pushStack(Stack *stack, element_t element)
{
    // 内存已满，需要扩展
    if (stack->size == stack->capacity)
    {   
        stack->capacity *=2;
        //这个重新分配内存的函数会把之前内存复制过来新内存
        stack->data = realloc(stack->data,sizeof(element_t) * stack->capacity);
    }
    //在最后一个位置添加新元素
    stack->data[stack->size] = element;
    stack->size++;
}
void popStack(Stack *stack,element_t *deleted_element)
{
    //空栈退出
    if(stack->size == 0)
    {
        return;
    }
    //删除最后一个元素
    *deleted_element = stack->data[stack->size-1];
    stack->size--;
    //*deleted_element表述传入值
    //deleted_element表示传入地址
}
int main()
{
    Stack stack;           // 初始化栈
    initStack(&stack, 3); // 初始化栈
    pushStack(&stack,1);
    pushStack(&stack,2);
    pushStack(&stack,3);
    pushStack(&stack,4);
    pushStack(&stack,5);
    element_t num;
    popStack(&stack,&num);
    printf("元素%d出栈\n",num);
    popStack(&stack,&num);
    printf("元素%d出栈\n",num);
    printf("栈内元素的数量：%zu\n",getSize(&stack)); //%zu用于输出size_t类型
    printStack(&stack);
    destroyStack(&stack);  // 摧毁栈
}