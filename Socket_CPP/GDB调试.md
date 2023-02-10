## **GDB安装**
CentOS系统中，用root用户登录服务器，执行以下命令安装或升级。
```
    yum -y install gdb  
```

## **GDB调试**

&emsp;&emsp;**用gcc编译源程序的时候，编译后的可执行文件不会包含源程序代码，如果您打算编译后的程序可以被调试，编译的时候要加-g的参数**，例如：`gcc -g -o book113 book113.c`

&emsp;&emsp;在命令提示符下输入gdb book113就可以调试book113程序了。`gdb book113`

## **GDB基本调试命令**
|命令|缩写|命令说明|
|-------|-------|-----------------|
|set args||设置主程序的参数。例如：./book119 /oracle/c/book1.c /tmp/book1.c设置参数的方法是：gdb book119(gdb) set args /oracle/c/book1.c /tmp/book1.c|
|break|b|设置断点，b 20 表示在第20行设置断点，可以设置多个断点|
|run|r|开始运行程序, 程序运行到断点的位置会停下来，如果没有遇到断点，程序一直运行下去。|
|next|n|执行当前行语句，如果该语句为函数调用，不会进入函数内部执行。|
|step|s|执行当前行语句，如果该语句为函数调用，则进入函数执行其中的第一条语句。注意了，如果函数是库函数或第三方提供的函数，用s也是进不去的，因为没有源代码，如果是您自定义的函数，只要有源码就可以进去。|
|print|p|显示变量值，例如：p name表示显示变量name的值。|
|continue|c|继续程序的运行，直到遇到下一个断点。|
|set var name=value||设置变量的值，假设程序有两个变量：int ii; char name[21];set var ii=10 把ii的值设置为10；set var name="西施" 把name的值设置为"西施"，注意，不是strcpy。|
|quit|q|退出gdb调试|