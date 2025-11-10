#include <stdio.h>
#include <stdlib.h>
#include <math.h>

int main1(){
    return 0;
}

#pragma region //比较排序

#pragma region //归并排序
void mergeSort(int arr[], int L, int R, int arrLength);
void merge(int arr[], int L, int M, int R, int arrLength);
int mainOfMergeSort();

int mainOfMergeSort(){
    int arr[5] = {5,2,6,1,3};
    mergeSort(arr, 0, sizeof(arr) / sizeof(arr[0]) - 1, sizeof(arr) / sizeof(arr[0])); 

    for (int i = 0;i < sizeof(arr) / sizeof(arr[0]); i++){
        printf("%d ",arr[i]);
    }

    printf("\nOK");

    return 0;
}

void mergeSort(int arr[], int L, int R, int arrLength){
    if (L == R) return;

    int M = L + ((R - L) >> 1);

    mergeSort(arr, L, M, arrLength);
    mergeSort(arr, M + 1, R, arrLength);

    merge(arr, L, M, R, arrLength);

}

void merge(int arr[], int L, int M, int R, int arrLength){
    int i = 0;
    int pL = L;
    int pR = M + 1;
    int temp[R - L + 1];

    int arr2[arrLength];//查看arr的改变
    for (int k = 0; k < arrLength; k++){
        arr2[k] = arr[k];
    }

    while (pL <= M && pR <= R){
        temp[i++] = arr[pL] <= arr[pR] ? arr[pL++] : arr[pR++];
    }
    while (pL <= M){
        temp[i++] = arr[pL++];
    }
    while (pR <= R){
        temp[i++] = arr[pR++];
    }

    for (i = 0; i < sizeof(temp) / sizeof(temp[0]); i++){
        arr[L + i] = temp[i];
        arr2[L + i] = temp[i];//查看arr的改变
    }

}
#pragma endregion

#pragma region //快排
void exchange(int *num1,int *num2);

int mainOfFormerQuickSort(){
    int arr[] = {1,5,3,7,8,5,10,23,6,15,17,26,10,14,2,5,4,11,10,19};
    int num = 10;
    int indexOfLess = 0;
    int length = sizeof(arr) / sizeof(arr[0]);
    int indexOfBigger = length -  1;
    int i = 0;
    while (i <= indexOfBigger)
    {
        if (arr[i] < num){
            exchange(&arr[indexOfLess++],&arr[i++]);
        }
        else if (arr[i] > num){
            exchange(&arr[indexOfBigger--],&arr[i]);
        }
        else i++;
    }
    
    for (i = 0; i < length; i++)
        printf("%d ",arr[i]);

    return 0;
}

void quickSort1_0(int arr[],int left,int right);
void quickSort2_0(int arr[],int left,int right);

int mainOfQuickSort(){
    int arr[] = {1,5,3,7,8,5,10,23,6,15,17,26,10,14,2,5,4,11,10,19,15};
    int length = sizeof(arr) / sizeof(arr[0]);
    quickSort1_0(arr,0,length - 1);
    printf("quickSort1_0:\n");
    for (int i = 0; i < length; i++){
        printf("%d ",arr[i]);
    }
    int arr2[] = {1,5,3,7,8,5,10,23,6,15,17,26,10,14,2,5,4,11,10,19,15};
    int length2 = sizeof(arr2) / sizeof(arr2[0]);
    printf("\nquickSort2_0\n");
    quickSort2_0(arr2,0,length2 - 1);
    for (int i = 0; i < length2; i++){
        printf("%d ",arr2[i]);
    }
    return 0;
}

void quickSort1_0(int arr[],int left,int right){
    if (left >= right) return;
    int num = arr[right];
    int indexOfLess = left;
    int i = left;
    while (i < right){
        if (arr[i] <= num)
            exchange(&arr[indexOfLess++],&arr[i]);
        i++;
    }
    exchange(&arr[indexOfLess],&arr[right]);
    quickSort1_0(arr,left,indexOfLess - 1);
    quickSort1_0(arr,indexOfLess,right);
}

void quickSort2_0(int arr[],int left,int right){
    if (left >= right) return;
    int num = arr[right];
    int i = left;
    int indexOfLess = left;
    int indexOfBigger = right - 1;

    int testArr[20];
    for (int j = 0; j < 20; j++)
        testArr[j] = arr[j];

    while (i <= indexOfBigger){
        if (arr[i] < num){
            exchange(&arr[i++],&arr[indexOfLess++]);
            exchange(&testArr[i - 1],&testArr[indexOfLess - 1]);
        }
        else if (arr[i] > num){
            exchange(&arr[i],&arr[indexOfBigger--]);
            exchange(&testArr[i],&testArr[indexOfBigger + 1]);
        }
        else i++;
    }
    exchange(&arr[indexOfBigger + 1],&arr[right]);
    exchange(&testArr[indexOfBigger + 1],&testArr[right]);
    quickSort2_0(arr,left,indexOfLess - 1);
    quickSort2_0(arr,indexOfBigger + 1,right);
    
}

void exchange(int *num1,int *num2){
    int a = *num1;
    *num1 = *num2;
    *num2 = a;
    int test1 = *num1;
    int test2 = *num2;
}
#pragma endregion

#pragma region //堆排序,时间复杂度为O(NlongN)
/*
    第n个节点的左孩子为2n,右孩子为2n + 1
             父节点为n/2
*/
void hepify(int arr[], int index, int size);
void heapInsert(int arr[],int index);
void exchange3(int arr[],int indexOfOne,int indexOfTow);
void heapSort(int arr[],int up,int size);

int mainOfHeapSort(){
    int arr[7];
    int size = 0;
    for (int i = 0; i < sizeof(arr) / sizeof(arr[0]); i++){
        scanf("%d",&arr[i]);
        heapInsert(arr,i);
        size++;
    }

    heapSort(arr,0,size);
    
    for (int j = 0; j< size; j++){
        printf("%d ",arr[j]);
    }
    printf("\n");

    return 0;
}

//已经为大根堆的数组传入
void heapSort(int arr[],int up,int size){
    while (size >= 1){
        exchange(&arr[up],&arr[size - 1]);
        size--;
        hepify(arr,up, size);
    }
}

//向下查询是否符合大根堆
//在两个孩子中选择最大的，与自己比较，若孩子大 则与该孩子交换位置，即两个位置交换数据，然后再与新的孩子比较
//需要判断是否还有孩子，需要堆的大小
void hepify(int arr[], int index, int size){
    int indexOfMax = index * 2 + 1;
    if (indexOfMax >= size) return;//判断是否有(左)孩子

    while (indexOfMax < size){
        if (indexOfMax + 1 < size)//判断是否有右孩子
            indexOfMax = arr[indexOfMax] >= arr[indexOfMax + 1] ? indexOfMax : indexOfMax + 1;//有的话取最大的那个
        if (arr[indexOfMax] > arr[index])
            exchange(&arr[index],&arr[indexOfMax]);
        else break;
        index = indexOfMax;
        indexOfMax = index * 2 + 1;
    }

}

//向上查询是否符合大根堆
//与父节点比较谁大，自己大的话交换位置，然后再与父节点比较
//当<=父节点时停止
void heapInsert(int arr[],int index){
    int indexOfParent = (index - 1) / 2;
    while (arr[index] > arr[indexOfParent] && indexOfParent >= 0){
        exchange(&arr[index],&arr[indexOfParent]);
        index = indexOfParent;
        indexOfParent = (index - 1)>> 1;
    }
}

void exchange3(int arr[],int indexOfOne,int indexOfTow){
    arr[indexOfOne] = arr[indexOfOne] ^ arr[indexOfTow];
    arr[indexOfOne] = arr[indexOfOne] ^ arr[indexOfTow];
    arr[indexOfTow] = arr[indexOfOne] ^ arr[indexOfTow];
}
#pragma endregion

#pragma endregion

#pragma region //不比较排序

#pragma region //计数排序
//创建有数据范围长度的数组，每次使以获取数字为索引的位置加一，来获得该数字的次数
//再根据次数选择输出的次数，就拍好了序
//缺点：需要数据有范围，且范围不能太大，且数据为整数
int mainOfCountingSort(){
    int arr[] = {1,3,2,3,8,6,7,3,5,7,9,2,6,0,4,0,0,0};
    int length = sizeof(arr)/sizeof(arr[0]);
    int sortArr[10] = {};
    for (int i = 0;i < length;i++){
        sortArr[arr[i]]++;
    }
    for (int i = 0; i < 10;i++){
        for (int j = 0; j < sortArr[i];j++)
            printf("%d ",i);
    }

    return 0;
}
#pragma endregion

#pragma region //基数排序

void radixSort(int arr[],int left,int right);

//创建10个桶，每个桶装0，1，2，3……9
//首先判断个位，使每个数到达 为自己个位数字 的桶，然后从桶0到9依次排出
//再判断十位，使每个数到达 为自己十位数字 的桶，然后从桶0到9依次排出
//……
//最后排出的就是有序的
int main(){
    int arr[] = {13,53,68,11,34,87,10,76,34,82,26,19,36,8,4,12,55,34,645,1235};
    int length = sizeof(arr)/sizeof(arr[0]);

    radixSort(arr,0,length - 1);

    for (int i = 0; i < length; i++)
        printf("%d ",arr[i]);

    return 0;
}

void radixSort(int arr[],int left,int right){
    int radix = 1;
    int bucket[right - left + 1];
    int circleCunt = 4;//==max(arr)的位数
    int i,j;
    for (j = 0; j < circleCunt; j++){//依次从个位到最高位
        radix *= 10;//基数
        int count[10] = {};//计算各个位 数字的频率

        for (i = left; i <= right; i++){//计算频率
            count[arr[i] % radix * 10 / radix]++;
        }
        for (i = 1; i < 10;i++){//计算小于等于当前位数的总个数
            count[i] = count[i] + count[i - 1];
        }
    
        for (i = right; i >= left; i--){//将arr的数据放入桶中
            bucket[count[arr[i] % radix * 10 / radix]-- - 1] = arr[i];
        }
        for (i = left; i <= right; i++){//出桶，将桶中的数据导回arr中
            arr[i] = bucket[i - left];
        }
    }

}


#pragma endregion

#pragma endregion


