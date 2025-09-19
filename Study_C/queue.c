#include "stdio.h"
#include "stdlib.h"
typedef int element_queue;
typedef struct
{
    element_queue *data; // 指向存储数据的内存单元
    size_t capacity;     // 队列容量
    size_t size;         // 队列大小
    size_t front;        // 队首，永远指向删除元素
    size_t rear;         // 队尾，永远指向添加元素
} Queue;
/**
 * @brief 初始化队列
 * @param queue 队列
 * @param initcapacity 初始容量
 */
void initQueue(Queue *queue, size_t initcapacity)
{
    // malloc原型是void* malloc，它可以指向任何类型指针，所以这里需要强制转换为指向element类型指针
    queue->data = (element_queue *)malloc(sizeof(element_queue) * initcapacity);
    queue->capacity = initcapacity;
    queue->size = 0;
    queue->front = 0;
    queue->rear = 0;
}
/**
 * @brief 销毁队列
 *
 * @param queue
 */
void destoryQueue(Queue *queue)
{
    free(queue->data);
    queue->data = NULL;
    queue->capacity = 0;
    queue->size = 0;
    queue->front = 0;
    queue->rear = 0;
}
/**
 * @brief 得到队列元素个数
 *
 * @param queue
 * @return size_t
 */
size_t getSize(Queue *queue)
{
    return queue->size;
}
/**
 * @brief 入队
 *
 * @param queue 队列
 * @param element 即将添加至对尾的元素
 */
void enqueue(Queue *queue, element_queue element)
{
    // 队列满，则退出
    if (queue->capacity == queue->size)
    {
        return;
    }
    queue->data[queue->rear] = element;
    queue->size++;
    queue->rear = (queue->rear + 1)% queue->capacity;//防止越界,并且后移队尾
}
/**
 * @brief 队列退出元素
 * 
 * @param queue 
 * @param deleted_element 
 */
void dequeue(Queue *queue,element_queue *deleted_element)
{
    //空队列则退出
    if(queue->size == 0)
    {
        return;
    }
    *deleted_element = queue->data[queue->front];
    //队首后移
    queue->size--;
    queue->front = (queue->front + 1)% queue->capacity;//防止越界,并且后移队首
}
/**
 * @brief 打印队列
 * 
 * @param queue 
 */
void printqueue(Queue *queue)
{
    for(size_t i = 0;i < queue->size;i++)
    {
        size_t index = (queue->front+i) % queue->capacity;//计算要获取元素的下标
        printf("%d\n",queue->data[index]);
    }
}
int main()
{
    Queue mq;
    element_queue delete;
    initQueue(&mq, 6);
    enqueue(&mq, 1);
    enqueue(&mq, 2);
    enqueue(&mq, 3);
    enqueue(&mq, 4);
    enqueue(&mq, 5);
    enqueue(&mq, 6);
    enqueue(&mq, 7); //入队失败
    dequeue(&mq,&delete); //出队
    printf("出队数据:%zu\n",delete);
    printf("当前队列元素个数为：%zu\n", getSize(&mq));
    enqueue(&mq, 8); //再次入队
    printf("再次入队，队列元素个数为：%zu\n", getSize(&mq));
    printqueue(&mq);
    destoryQueue(&mq);
    return 0;
}
//结构体在Queue mq;定义的这个地方，采用mq.size即可完成值改变，如果经历了一次地址传递，需要通过->指针符号进行对值改变
//同样，由地址传递的普通数据需要通过*num进行对值修改