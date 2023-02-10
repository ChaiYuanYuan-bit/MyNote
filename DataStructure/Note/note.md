# 数据结构
## 算法效率
### 时间复杂度与空间复杂度

推导大O阶方法：

1.用常熟1取代运行时间中的所有加法

2.在修改后的运行次数函数中，只保留最高阶

3.如果最高阶项存在且不是1，则去除与这个项目相乘的常数

1）**时间复杂度**：主要衡量算法运行快慢

```
// 计算F时间复杂度？

void Func1(int N)
{
    int count = 0;
    for(int k = 0; k<2*N; ++k)
    {
        ++count;
    }
    int M=10;
    while(M--)
    {
        ++count;
    }
}
//++count执行了2*N+10次，时间复杂度为O(N)

void Func2(int N,int M)
{
    int count = 0;
    for(int k = 0; k<2*N; ++k)
    {
        ++count;
    }
     for(int j = 0; j<2*M; ++j)
    {
        ++count;
    }
}
//++count执行了2*N+2*M次，时间复杂度为O(N+M),若M>>N，则为O(M)，反之为O(N)。

void Func3(int N,int M)
{
    int count = 0;
    for(int k = 0; k<2*N; ++k)
    {
        ++count;
    }
     for(int j = 0; j<2*M; ++j)
    {
        ++count;
    }
}
//++count执行了100次，是常数，时间复杂度为O(1)
```
当一个算法的时间复杂度随输入变化时，时间复杂度做悲观预期，看最坏的情况，如：
```
//计算时间复杂度
const char* strchr(const char* str,int character)
{
    while(*str)
    {
        if(*str==character)
            return str;
        else
            ++str;
    }
}
//假设在HELLO WORLDZ中查找字符
（最好的情况）若查找的是H,++str运行次数为1
（平均情况）若查找的是W，++str运行次数为N/2
（最差情况）若查找的是D，++str运行次数为N
所哟悲观预期下，时间复杂度为O(N)
```

2）**空间复杂度**：计算算法在运行过程中临时占用存储空间大小度量，主要是计算变量的个数，也是用大O渐进表示法。

3）**空间是可以重复利用的，时间是一去不返的**