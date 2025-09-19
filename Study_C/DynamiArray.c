#include "stdio.h"
#include "stdlib.h"
//本文件需要理解清楚index是下标，和数组一样，从0开始，array->size是当前元素
typedef int element_Array;  //取别名，int效果跟element_Array一样
typedef struct 
{
    element_Array *data;   //指向存放元素的内存区域
    size_t size;       //sizeof和strlen两个获取的值都是size_t类型，size_t为无符号整数
    //size_t会根据当前系统调整，size变量是已经存在的元素数量
    size_t capacity;     //最大容量
}DynamicArray;
//在此更了解数组，数组也是在定义的时候向内存请求一定大小容量的地址，这段地址从0开始以此向后排版
/** 
 * @brief 初始化动态数组    @brief是说明的意思
 * @param DynamicArray *array 要进行初始化的动态数组
 * @param size_t initCapacity 要初始化的长度（初始容量）
 * return 
**/
void initDynamicArray(DynamicArray *array,size_t initCapacity)
{
    //分配内存空间(stdlib文件的malloc函数) sizeof (element_Array)是得到一个element_Array的大小，
    array -> data = (element_Array*)malloc(sizeof (element_Array) * initCapacity);
    //data等于malloc根据大小分配的内存的首地址，data++就是下一个地址    
    //此时数组类型和element_Array的类型有关系
    array ->capacity = initCapacity;
    array ->size = 0;
}
/**
 * @brief 释放动态内数组
 * @param DynamicArray *array 动态数组
 * @param size_t newCapacity 新的内存大小
 **/
void resizeDynamicArray(DynamicArray *array,size_t newCapacity)
{
    //重新分配内存大小
    array ->data =(element_Array *) realloc(array->data,sizeof(element_Array) * newCapacity);
    array->capacity = newCapacity;
}
/**
 * @brief 调整动态数组内存大小
 * @param DynamicArray *array 动态数组
 */
void DestroyDynamicArray(DynamicArray *array)
{
    //释放内存
    free(array->data);
    //重置成员的值
    array->data = NULL;
    array->size = 0;
    array->capacity = 0;

}
/**
 * @brief 获取动态数组长度（元素个数）
 * @param const DynamicArray *array const关键字使得该元素无法被修改
 */
size_t GetLength_Array(const DynamicArray *array)
{
    return array->size;
}
/**
 * @brief 在指定位置插入新元素
 * @param DynamicArray *array 动态数组
 * @param size_t index 插入的位置,这里是插入第几个，不是从0开始的
 * @param element_Array element 新元素的值
 */
void insertAt_Array(DynamicArray *array,size_t index,element_Array element)
{
    //传入下标不合理，直接退出
    if(index > array->size)
    {
        return;
    }
    //内存容量不够，扩展内存
    if(array->size == array -> capacity)
    {
        //这里已经把外部的array通过地址传入函数范围内，此时再通过值传递即可改变到最外层array
        resizeDynamicArray(array,array->capacity * 2);
    }
    //循环遍历，从插入位置开始，将前面元素的值丢给后面元素的值
    for(size_t i = array->size;i > index;i--)
    {
        array->data[i] = array->data[i-1];
    }
    //添加新元素
    array->data[index] = element;
    array->size++;
}
/**
 * @brief 在最后插入新元素
 * @param DynamicArray *array 动态数组
 * @param element_Array element 新元素的值
 */
void insertEnd_Array(DynamicArray *array,element_Array element)
{
    insertAt_Array(array,array->size,element);
}
void PrintArray(DynamicArray *array)
{
    for(size_t i = 0;i < array->size;i++)
    {
        printf("%d\t",array->data[i]);
    }
}
void DeletaAt_Array(DynamicArray *array,size_t index)
{
    //整体思路：把后一个元素和前一个元素交换位置，最后丢掉最后一个元素
    if(index >= array->size)
    {
        printf("无效操作(数组删除)");
    }
    //删除时的临时缓存区
    element_Array CacheArea = array->data[index];
    for(size_t i = index;i < array->size-1;i++)
    {
        array->data[i] = array->data[i+1];
    }
    array->data[array->size-1] = CacheArea;
    array->size--;
}
int main()
{
    DynamicArray da;//定义动态数组
    initDynamicArray(&da,2);//初始化数组
    //插入测试
    insertEnd_Array(&da,1);
    insertEnd_Array(&da,2);
    insertEnd_Array(&da,3);
    insertAt_Array(&da,1,20);
    PrintArray(&da);
    printf("%d\n",GetLength_Array(&da));
    //删除测试
    DeletaAt_Array(&da,1);
    PrintArray(&da);
    printf("%d\n",GetLength_Array(&da));
    printf("Cache = %d",da.data[da.size]);
    DestroyDynamicArray(&da);//销毁数组
    return 0;
}
/*
*指针加强理解
void initDynamicArray(DynamicArray *array,size_t initCapacity)函数传递有两种，值传递和地址传递，这种是地址传递
需要用->，例如array ->size,这里修改的值就是外面的数组的值
void initDynamicArray(DynamicArray array,size_t initCapacity)为值传递，把外面的数组的值拷贝到里面的这个数组array里面了
这里用array.size来修改，但是修改的值只用于内部数组array，外面的数组值并不发生变化
根据这两种写法不同，外面调用时，是否需要取地址符也需要判断
*/