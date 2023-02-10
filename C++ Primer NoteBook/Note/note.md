# IO类
IO对象无拷贝或者复制，且读写一个IO对象会改变其状态，所以传递和返回的IO对象的引用不能是const的。
## 条件状态
IO库定义了四个iostate类型的constexpr值：badbit、failbit、eofbit以及goodbit。
`std::badbit`用来指出流已经崩溃，表示系统级错误，如不可恢复的读写错误。**一旦badbit被置位，流就无法使用了，此时s.bad()返回true。**
`std::failbit`用来指出一个IO操作失败了，通常是**可恢复错误，如期望读取数值却读到一个字符等错误，但是流还可继续使用，此时s.fail()返回true。**
`std::eofbit`用来指出流到达了文件结束。**如果到达文件结束，则eofbit和failbit都会被置位，此时s.eof()返回true。**
`std::goodbit`的值为0，表示流未发生错误。**如果其余三个任意一个被置位，goodbit均会被置0，此时s.good()返回true。**
```
s.clear();//将流中所有条件状态复位。
s.clear(flags);//将指定状态复位,flags的类型为std::iostate
s.setstate(flags);//将指定的状态置位。
s.rdstate();//返回流s的当前条件状态
```
## iostream
`#include<iostream>`
iostream库包含两个基础类型：istream和ostream。
### istream
其中istream包含标准输入对象——`cin`,使用输入运算符`<<`。
当使用istream对象作为条件时，遇到文件结束符或遇到一个无效输入时，istream对象的状态会变为无效。处于无效状态的istream对象会使条件变为假。
```
//循环输入
while(cin>>input)
｛
    cout<<input<<endl;
｝
```
### ostream
ostream包含：`标准输出对象cout`以及`标准错误cerr、clog`,使用输出运算符`<<`。
## 文件输入输出
## fstream
`#include<fstream>`
fstream从一个给定文件读写数据。可以用IO运算符<<和>>来读写数据。
```
fstream fstrm;//创建一个未绑定的文件流
fstream fstrm(s);//创建一个fstream，并打开名为s的文件。s可以使string类型或者是指向C风格字符串的指针
fstream fstrm(s,mode);//按指定mode打开文件
fstrm.open(s);//打开名为s的文件
fstrm.close();//关闭与fstrm绑定的文件。
fstrm.is_open()返回一个bool值，指出与fstream关联的文件是否成功打开且尚未关闭
```
fstream包含ifstream和ofstream，ifstream只能读，ofstream只能写，而fstream可以读写。
文件模式mode
```
in 以读方式打开
out 以写方式打开
app 每次操作前均定位到文件末尾
ate 打开文件后立即定位到文件末尾
trunc 截断文件
binary 以二进制方式进行IO
```
· 只有当out被设定时才可以设定trunc模式
· app模式和trunc模式不可同时打开
· out模式即便没有指定截断模式，文件也会被截断。**所以追加写操作必须是out和app模式同时指定。**
```
ofstream out("file1",ofstream::out|ofstream::app);//追加写
```
## sstream
`#include<sstream>`
istringstream从string中读取数据，ostringstream向string写入数据，stringstream可以向string读写数据。
```
sstream strm(s);//strm是一个sstream对象，保存string s的一个拷贝。
strm.str();//返回strm所保存的string的拷贝
strm.str(s);//将string s拷贝到strm中，返回void
```
文件输入实例：
```
从文本中取人名和他们的电话号码：
morgan 100001 100002
drew 100003 100004
lee 100005 100006

#include<iostream>
#include<fstream>
#include<sstream>

using namespace std;

struce PersonInfo{
    string name;
    vector<string> phones;
};

int main()
{
    string line,number;
    vector<PersonInfo> people;
    ifstream input("info.txt");
    if(input)
    {
        //逐行读入数据，直至文件尾
        while(getline(input,line))
        {
            PersonInfo info;
            istringstream record(line);//将string输入流绑定到line上
            record>>info.name;//读入时每次读入一个string，遇到空格就返回。
            while(record>>number)
                info.phones.push_back(number);
            people.push_back(info);
        }
    }
    else
        cerr<<"can not open file: info.txt"<<endl;
}
```
**ostringstream可以进行格式化输出：**
```
ostringstream format;
line = "morgan"+" "+"100001"+" "+"100002";
format.str(line);
ofstream output("file.txt",fstream::app);
output<<line<<end;
```
## 管理输出缓冲
每个输出流都管理一个缓冲区，用来保存程序读写的数据。
```
导致缓冲刷新的原因：
· 程序正常结束，作为main和return操作的一部分，缓冲刷新被执行。
· 缓冲区满时，需要刷新缓冲，而后新的数据才能继续写入缓冲。
· endl显式刷新缓冲区。
· 写到cerr的内容会被立即刷新。
· cin或cerr都会导致cout的缓冲区被刷新
```
endl、flush、ends被称为操纵符的特殊值：
· endl的效果是结束当前行，并刷新缓冲区；
· flush刷新缓冲区，但不输出任何额外的字符；
· ends向缓冲区插入一个空字符，然后刷新缓冲区。
```
cout<<"hi"<<endl;//输出hi和一个换行，然后刷新缓冲区
cout<<"hi"<<flush;//输出hi，然后刷新缓冲区
cout<<"hi"<<ends;//输出hi以及一个空字符，然后刷新缓冲区
```

# 基本算数类型
算数类型分为两类：整形（包括字符和布尔型在内）和浮点型。
```
char 8位
int 16位
long 32位
float 32位，7个有效位
double 64位，16个有效位
```
· char可以看成一个单字节的int，但使用char进行运算容易出现问题，所以如果需要一个不大的整数，可以明确指定它的类型是signed char和unsigned char。
· **给一个无符号类型超出它表示范围的值时，结果是初始值对无符号类型表示数值总数取模后的余数**。例如，8比特大小的unsigned char可以表示0-255区间的值，**如果我们把-1赋值给unsigned char，则实际结果是对256取模后的余数。**-1结果为256-|-1|=255。-2则是256-|-2|=254。
· 给带符号类型一个超出其范围的值时，结果是未定义的。
· 有符号类型和无符号类型进行运算时，有符号类型会先转换为无符号类型，如：
```
unsigned u = 10;
int i =-42;
std::cout<<u+i<<std::end;//结果是int先转换为无符号整形再运算：2^32-42+10=4294967264
```
```
unsigned u1=42,u2=10;
cout<<u1-u2;//u1-u2 = 32
cout<<u2-u1;//u2-u1=-32，超出无符号表示范围，结果为2^32-32=4294967264
```
## 进制
0b 开头表示二进制
0  开头表示八进制
0x 开头表示16进制

## 对象的概念
对象是指一块能存储数据并具有某种类型的内存空间。

## 引用&
· 引用不是对象，只是为一个已经存在的对象所起的另一个名字。
· 引用类型的初始值必须是一个对象。
· 更改引用的值就是更改所绑定对象的值。
· 引用绑定一个对象后，无法再绑定另一个对象。

### 指向指针的引用
**从右向左阅读r的定义，离变量名最近的符号对变量有直接影响：**
&r说明r是一个引用类型。
*&r说明r是一个引用类型，引用的对象是一个指针。
int*&r说明r是对一个整形类型的指针的引用。
```
int i =1;
int *p = i;
int *&r = p;//r是对指针p的引用

r = &i;//相当于令指针p指向i
*r = 0;//对r解引用相当于对p解引用，将i的值赋值为0
```

### const的引用
· 非常量的引用不能绑定到对常量的引用上
```
const int i = 0 ;
int& p = i;//错误
/*
非常量引用绑定到对象上，其目的就是想通过引用来改变对象的值。
所以从这个角度出发，对常量对象的引用最好也是const的。
*/
```

## 指针*p
p是指针所指的地址，使用解引用符*则是访问所指对象。
### 空指针
空指针不指向任何对象。
```
int *p=nullptr,*p1=0,*p2=NULL;//最好使用nullptr，不使用NULL
这是因为在C++中，NULL是被定义为0的常量，当遇到函数重载时，就会出现问题。
nullptr 既不是整型类型，也不是指针类型，nullptr 的类型是 std::nullptr_t，能转换成任意的指针类型。

比如有下面两个函数时：
#include <iostream>
using namespace std;

void foo(int n) {
    cout << "foo(int n)" << endl;
}
void foo(char* s) {
    cout << "foo(char* s)" << endl;
}
int main()
{
    foo(NULL);
    return 0;
}
编译上述代码，结果如下图所示，编译器提示有两个函数都可能匹配，产生二义性。

而用nullptr，编译器则会选择 foo(char* s)的函数，因为nullptr不是整数类型。
#include <iostream>
using namespace std;

void foo(int n) {
    cout << "foo(int n)" << endl;
}
void foo(char* s) {
    cout << "foo(char* s)" << endl;
}
int main()
{
    foo(nullptr);
    return 0;
}
上述代码没有问题。
```
### void*指针
void*可用于存放任意对象的地址，但没办法访问内存空间所存的对象。

### 指向指针的指针**
通过*的个数可以区分指针的级别。
```
int ival = 1;
int *pi = &ival;
int **ppi = &pi;
/*
    pi指向ival的地址，*pi访问对象ival；
    ppi指向指针pi的地址，*ppi访问对象pi，即是ival的地址；
    **ppi相当于*(*ppi)，相当于*(pi)，访问对象ival；
*/
```
### 指针与引用
`int &*是错误的`
`指针不能指向引用，因为引用不是对象，没有实际地址，而指针所指的必须是对象。`
`int *&是正确的`
`引用可以指向指针。`
```
int a =1;
int &b =a;
int *c = &a;
int *&p = a;//p首先是一个引用，然后引用类型是一个int类型的指针
```
### 指向常量的指针
指向常量的指针不能用于改变其对象的值，所以想要存放常量对象的地址，只能使用指向常量的指针。
```
const int i =0;
int *p = &i;//错误，指针是指向int类型的
const int *p = &i;//正确，*判断p首先是一个指针，然后其所指向的对象是const int类型的。
```
### 常量指针
常量指针必须初始化，一旦初始化完成，其只能指向那一个对象，不能改变。但是其所指对象的值却可以改变；
```
int i = 0;
int* const p =&i;//首先const指明p是一个常量，其次*指明p是一个常量指针，int指明p是一个指向整形的常量指针。
const int j = 0;
const int*const p1 = &j;//p1是指向整形常量的常量指针。p1不能指向其他对象，所指的对象的值也不能改变。
```
### 顶层const与底层const
`顶层const表示对象本身是const的，而底层const是指针所指的对象或引用的对象是const的。`
```
int i = 0;
const int a = 0;//一般对象都是顶层const的
const int &b = a;//引用不是对象，所以本身不能是const的，所以一定是底层const的
const int* c = &a;//指针所指的对象是const的，所以该指针是底层const
int* const d = &i;//指针本身就是const的，所以是顶层const
const int* const e = &a;//既是顶层const的也是底层const的
```
## int *p = (int*)&n 把n的地址
## 类型别名
就是给某些类型或者复杂的类型起个别名。
### typedef
```
typedef double wages;
wages d = 3.14;
```
### using
```
using wages = double;
wages d = 3.14
```
## auto类型指示符
```
int i = 0;
auto j = i;//j是int类型的
```
## decltype类型指示符
```
int i = 0;
decltype(i) j;//j是int的
```
###  decltype和引用
**· decltype((variable))的结果永远是引用,decltype(variable)只有variable本身是引用类型，decltype才是引用。
· decltype(表达式)和decltye((表达式))的结果都一样，返回类型是表达式的值的类型
· 解引用得到的是对一个对象的引用。取地址得到的则是一个地址，即指针。**

```
int i = 0,*p = &i, &r = i;
decltype(r) b;//错误，decltype(r)返回类型是引用类型，b必须初始化
decltype(r+0) c;//正确，r+0是一个表达式，返回类型是整形，然后decltype的输入类型是整形，则返回类型也是整形
decltype(*p) d;//错误，*P是解引用操作，decltype得到的是引用类型
decltype((*p+0)) e;//正确(*p+0)的结果为0，值是int类型。
decltype(*p+0) f;//正确，*p+0的结果为0，值是int类型
decltype(&r)得到的是指针,因为&r是一个地址。
```

## 头文件保护符
```
#ifndef DataClass_H
#define DataClass_H

#endif
```

# 字符串和数组
## string字符串
直接初始化和拷贝初始化：
· 直接初始化是不使用等号直接初始化对象。如`string s,s1("hi"),s2(10,'c'),s3(s1);`
· 拷贝初始化是使用等号（=）初始化string对象，编译器把等号右边的初始值拷贝到新创建的对象中去，如`string s="hi",s1=s;`
```
拷贝初始化的实质：
string s=string(10,'c');
相当于：
string temp(10,'c');
string s = temp;
所以拷贝初始化是先以直接初始化的方式创建一个临时变量，将临时变量的值拷贝到创建的string对象中去。
```
### string上的操作
```
string s;
s.length(); 与 s.size();//返回s中字符的个数,类型为string::size_type
s.empty();//s为空返回true，反之相反
比较==,!=,<=,<,>=,>返回比较结果true或false
运算符+=

处理string中的字符
#include<cctype>

string s="abcdef";
for(auto i:s)
{
    isalnum(c);//当c是字母或数字时为真
    isalpha(c);//当c是字母为真
    iscntrl(c);//当c是控制字符为真
    isdigit(c);//当c是数字时为真
    islower(c);//当c是小写字符为真
    isupper(c);//当c是大写字符为真
    ispunct(c);//当c是标点符号为真
    isspace(c);//当c是空白为真（空格，横向制表符，纵向制表符，回车，换行，进制符）

} 
```
## C风格字符串
```
char a1[]={'c','+','+'};//列表初始化，没有空字符，数组大小为3
char a2[]={'c','+','+','\0'};//列表初始化，含有显式的空字符，数组大小为4
char a3[4]="c++";//自动添加表示字符串结束的空字符，数组大小为4
char a4[3]="c++"//错误
```
cstring提供了操作c风格字符串函数，但是切记**传入此类函数的指针必须指向以空字符作为结束符的数组！！！**
```
strlen(p) 返回p的长度，空字符不计算在内
strcmp(p1,p2) 比较p1和p2的相等性
strcat(p1,p2) 将p2追加到p1后，返回p1
strcpy(p1,p2) 将p2拷贝给p1，返回p1
```
## string与char相互转化
· 允许使用**以空字符结束的字符数组**来初始化或赋值string对象
· 在string对象的加法运算中允许使用**以空字符结束的字符数组**作为其中一个运算对象（不能两个对象都是数组）
```
//string转char[]
string str ="c++";
char ch[4];
strcpt(ch,str.c_str());//c_str返回一个C风格的字符串，是一个const char*类型的指针，指向以空字符结束的字符数组。

//char[] 转 string
char ch[]="c++";
string s(ch);
```
## char* 与 char[]
```
char* a ="hello";//a指向的是一个字符串常量的首地址，无法改变内存的值
char b[]="hello";//b指向的是字符串的首地址,可以改变其值
cout<<a;//输出hello
cout<<b;//输出hello
cout<<*a;//输出h
cout<<*(a+1);//输出e
cout<<*b;//输出h
```
## 数组
数组在使用时系统并不会检查下标是否越界，这样可以有效提高程序运行的效率。但是当向越界数组写入时，就有可能发生内存泄漏，程序崩溃的问题。
### 指针和数组
使用begin()和end()两个函数可以获得**指向数组首元素的指针**和**尾元素下一个位置的指针**。
```
char ch[]="c++";
auto size_ch = end(ch)-begin(ch);//大小为4，即ch中数组元素的个数。
strlen(ch)输出为3，是因为strlen会忽视'\0'。
```
指针的数组和指向数组的指针
```
int *p[3];//p是一个含有3个整形指针的数组
int (*p)[3];//p是一个指针，指向一个大小为3的整形数组
```
### 多维数组
多维数组的实质就是数组的数组。如：
```
int ia[3][4];//大小为3的数组，每个元素是含有4个整数的数组。
```
对于二维数组，常把第一个维度称为行，第二个维度称为列。
### 指针和多维数组
```
int ia[3][4];
ia[0]代表第一个元素，是一个指向含有4个整数的数组的指针。int*
int (&row)[4]=ia[0];//将row绑定到第一个元素上，即第一行；
int(*p)[4] = ia[1];p指向ia的第二个元素，即第二行

//遍历多维数组
for(auto &row:ia)
    for(auto &col:row)
        cout<<col;
```

使用类型别名简化多维数组指针
```
using int_array = int[4]

int ia[3][4];
for(int_array *p =ia;p!=ia+3;p++)//p是指向一个含有四个整数数组的指针
{
    for(int *q = *p;q!=*p+4;q++)//*p是解引用，引用对象是数组，所以*p也是数组的首元素地址
        cout<<*q;
}
```
# 表达式
## 递增运算符
```
++p 是先递增，后使用
p++ 先使用，后递增
*++p 相当于*(p++) 递增运算符的优先级比解引用高，这里是前置递增，相当于*(p++)指向下一个地址，再解引用
*p++ 相当于*(p++) 递增运算符的优先级比解引用高，但是这里是后置递增，所以p先解引用,再指向下一个地址
++*p 是先解引用p，然后对象递增
```
## 条件运算符
cond? exper1:exper2;//cond为true，则返回exper1；否则，返回exper2。
## sizeof运算符
sizeof有两种形式：
（1） sizeof (type) //返回一个类型所占的字节数
（2） sizeof expr //返回表达式结果类型的大小
## sizeof 与 strlen的区别
sizeof会统计\0而strlen不会
```
char a[] = "abcd";
sizeof(a);//输出5
strlen(a);//输出4
```
## sizeof与指向字符串的指针
```
在64bit系统下：
char a[]="abc";
char *b = a;
char *c = "abc"；
sizeof(a);//输出4，是字符串的长度
sizeof(b);//输出8，输出指针的长度 64/8=8
sizeof(c);//输出8，输出指针的长度 64/8=8
sizeof(*b);//输出1，解引用首地址，char的大小为1字节
```
使用sizeof获取数组元素的个数:`sizeof(ia)/sizeof(*ia)`
## 算数类型转换
**算数类型之间的隐式转换被设计得尽可能避免丢失精度，如**：
整形与浮点型运算，整形会转化为浮点型
## new与new[]
new用来创建对象，使用方法：new type
new[]用来创建数组，使用方法为:new type[size]

# try语句块和异常处理
· throw 表达式，异常检测部分使用throw表达式来表示它遇到的问题
`throw runtime_error("Error When Loading File:C:xxxxx");`
· runtime_error是标准库异常类型的易总，定义在stdexcept中`#include<stdexcept>`
· try语句块
```
try
{
    program-statements;
}
catch(exception-declaration)
{
    handler-statements;
}
如：
try
{
    ...
}
catch(runtime_error err)
{
    cout<<err.what()<<"\n Try Again? Enter y or n"<<endl;
}
```
· exception 头文件定义了最通用的异常类，它至报告异常发生，不提供任何额外信息。
```
try
{
    ...
}
catch(exception e)
{
    cout<<e.what();
}
```
# 函数
## 数组形参
```
void print(const int*)
void print(const int[])
void print(const int[10])
这几种形参都是传递数组的方式
```
数组引用实参
```
void print(int (&arr)[10])//此处必须加括号
void print(int &arr[10])//错误，没有引用的数组,只有对数组的引用
```
传递多维数组
```
void print(int(*matrix)[10])//matrix是一个指向是个整数的数组的指针
如：
void print_matrix(int (*p)[4], int rowsize)
{
    for (int row = 0; row < rowsize; row++, *p++)
    {
        for (int *col = *p; col != *p + 4; col++)
        {
            cout << *col << " ";
        }
        cout << endl;
    }
}

int matrix[3][4] = {};
print_matrix(matrix, 3);
```
## main处理命令行选项
`int mian(int argc,char *argv[]){...}`
第一个形参argc表示argv字符串数组中字符串的数量。
argv的第一个元素指向程序的名字或一个空字符串。
```
int main(int argc, char *argv[])
{
    for (int i = 0; i < argc; i++)
        cout << "Argument " << i << " is: " << argv[i] << endl;
}

cmd: .\main.exe -d -v
out: 
Argument 0 is: D:\Personal_Files\C++ Primer NoteBook\cpp\bin\main.exe
Argument 1 is: -d
Argument 2 is: -v
```
## 返回数组指针
形式为：Type(*function(parameter_list))[dimension]
`int(*func(int i))[10]{...};`返回一个指向含有是个整数的数组的指针
**使用typedef会方便很多**
```
typedef it arr[10];
arr *func(int i){...}

类型定义的语法可以归结为一句话：只要在变量定义前面加上typedef，就成了类型定义。这儿的原本应该是变量的东西，就成为了类型。
如，下面的变量定义：
int integer;     //整型变量
int *pointer;   //整型指针变量
int array [5]; //整型数组变量
int *p_array [5]; //整型指针的数组的变量
int (*array_pointer) [5];//整型数组的指针的变量
int function (int param);//函数定义，也可将函数名看作函数的变量
int *function (int param);//仍然是函数，但返回值是整型指针
int (*function) (int param);//现在就是指向函数的指针了
若要定义相应类型，即为类型来起名字，就是下面的形式：
typedef int integer_t;                      //整型类型
typedef int *pointer_t;     //整型指针类型
typedef int array_t [5]; //整型数组类型
typedef int *p_array_t [5];    //整型指针的数组的类型
typedef int (*array_pointer_t) [5]; //整型数组的指针的类型
typedef int function_t (int param);     //函数类型
typedef int *function_t (int param);    //函数类型
typedef int (*function_t) (int param); //指向函数的指针的类型
```
## 函数指针
函数指针指向的对象是函数，而非对象。函数指针指向某种函数类型，**函数的类型由它的返回类型和形参类型共同决定，与函数名无关。**
```
当把函数名作为一个值使用时，该函数自动转换成指针

bool lengthCompare(const string& s1,const string& s2);

声明一个函数指针：
bool(*pf)(const string&,const string&);//pf是指向 bool (const string&,const string&)类型的指针
pf(s1,s2);

或者可以：
auto pf = lengthCompare;
pf(s1,s2);
```
## 函数指针形参
```
等价声明：
方法一：
void useBigger(const string& s1,const string& s2, bool pf(const string&,const string&));//第三个参数是函数类型，自动转换成函数指针
方法二：
void useBigger(const string& s1,const string& s2, bool(*pf)(const string&,const string&));//显示地将形参定义成指向该函数的指针
方法三：
void useBigger(const string& s1,const string& s2, lengthCompare);//函数名自动转换成指向该函数的指针
方法四：
typedef bool Func(const string& s1,const string& s2);//Func是函数类型
或者
typedef decltype(lengthCompare) Func;
void useBigger(const string& s1,const string& s2, Func);
方法五：
typedef bool *Funcp(const string& s1,const string& s2);//Funcp是指向该函数类型的函数指针
void useBigger(const string& s1,const string& s2, Funcp);
```
## 返回函数指针
```
using F = bool(const string& s1,const string& s2,lengthCompare);
using FP =bool(*)(const string& s1,const string& s2,lengthCompare);

F* f1(const string& s1,const string& s2,lengthCompare)
{
    ....
    return lengthCompare;
}

FP f1(const string& s1,const string& s2,lengthCompare)
{
    ....
    return lengthCompare;
}
```
# 类
类的基本思想是**数据抽象和封装**。
· 数据抽象是一种依赖于接口和实现分离的编程技术。
· 封装实现了类的接口和实现的分离。封装后隐藏了类的实现细节。
## Class与Struct
**class与struct的唯一区别是默认访问权限不同**：
· 如果使用struct关键字，则定义在第一个访问说明符之前的成员是public的。
· 如果使用class关键字，则定义在第一个访问说明符之前的成员是private的。
## 静态成员函数与普通成员函数的区别
静态成员属于类本身，不属于具体类对象，在类加载时分配内存空间，程序结束时才消失。可以类名直接访问。
普通成员属于类对象，在类对象创建时(类的实例)才会分配内存，即动态加载内存，不用时消失。通过类对象去访问
## 内存对齐和类（结构体）的大小
1.CPU把内存当成一块一块的，块的大小可以使1、2、4、8、16字节，因此CPU在读取内存的时候是一块一块进行读取的，块的大小称为内存颗粒。
2.类（结构体）的元素是按照定义顺序一个一个放到内存中去的，但不是紧密排列的。
3.内存对其可以大大提升内存的访问速度，是一种用空间换时间的方法。
4.#pragma pack()指定内存对其的字节数，取值可以为1,2,4,5,16
5.在C语言中空结构体的大小不确定，会报错；而c++中空类或者空结构体的大小为1个字节。
6.在32bit系统中，内存对齐到4字节;64bit系统内存对其到8字节。
```
如在32bit系统下：
struct A
{
    int i;//4字节
    char name[20];//20字节
    int j;//4字节
    char memo[300];//300字节
};
struct B
{
    int i;//4字节
    char name[21];//21字节
    int j;//4字节
    char memo[300];//300字节
};
sizeof(A)的大小为328字节;
sizeof(B)的大小为332字节;//内存对齐将name对齐到24字节

#pragama pack(1)
sizeof(B)的大小为329字节
```
