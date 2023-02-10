#include<iostream>
#include<assert.h>
#include<algorithm>

//排序算法

//冒泡排序
void BubbleSort(int* a,int n) //a数组，n数组长度
{

    assert(a);
    for(size_t end=n;end>0;--end)
    {
        int exchange=0;
        for(size_t i=0;i<end;++i)
        {
            if(a[i-1]>a[i])
            {
                  std::swap(a[i-1],a[i]);
                  exchange=1;
            }
        }
        //若第一轮比较没有发生交换，则说明原本数组就是有序的，就没必要继续执行
        if(exchange==0)
            break;
    }
    //最坏情况交换发生的次数为 1+2+3+···+(N-1)=N*(N-1)/2,时间复杂度为O(N^2)
    //空间复杂度为O(1)
}

//查找算法
//二分查找
int BinarySearch(int *a,int n,int x)
{
    assert(a);
    int begin = 0;
    int end = n;
    while(begin<end)
    {
        int mid = begin+((end-begin)>>1); //这样写可以规避数值越界，且用右移比除以快。否则先计算begin+end可能会出现数值越界。
        if(a[mid]<x)
            begin = mid+1;
        else if(a[mid]>x)
            end = mid;
        else    
            return mid;
        return -1;
    }
    //最多次数为Log2N,时间复杂度为（Log2N）
    //空间复杂度为O(1)
}

//递归算法（求时间复杂度是计算递归的次数）
// 阶乘
long long Fac(size_t N)
{
    if(N==0)
        return 1;
    return Fac(N-1)*N;
    //Fac(N)=N*(N-1)*(N-2)*···*2*1，时间复杂度为O(N)
    //空间复杂度为O(N)
}

//斐波那契额数列
/*
斐波那契数列（Fibonacci sequence），又称黄金分割数列，
因数学家莱昂纳多·斐波那契（Leonardo Fibonacci）以兔子繁殖为例子而引入，
故又称为“兔子数列”，指的是这样一个数列：1、1、2、3、5、8、13、21、34、……
在数学上，斐波那契数列以如下被以递推的方法定义：
    F(0)=0，F(1)=1, F(n)=F(n - 1)+F(n - 2)（n ≥ 2，n ∈ N*）
*/
long long Fib(size_t N)
{
    if(N<3)
        return 1;
    else
        return Fib(N-1)+Fib(N-2);
    //Fib(N)=2^0+2^1+···+2^(N-1)-X，时间复杂度为O(2^N)
    /*空间复杂度为O(N)：因为计算Fib(N-1)+Fib(N-2)时先计算Fib(N-1)，
    同理计算Fib(N-1)=Fib(N-2)+Fib(N-3)时先计算Fib(N-2)，以此类推，所以先开辟了1~N的空间，总共N个，然后
    重复利用这些空间计算后面的。所以空间开销为N
    */
}


int main()
{
    int x=0;
    for(int i=0;i<=5;i++)
    {
        x^=i;
         std::cout<<x<<std::endl;
    }
    int a[6]={0,1,4,2,3,};
    for(int i=0;i<5;i++)
    {
        x^=a[i];
    }
    std::cout<<x<<std::endl;
    return 1;
}