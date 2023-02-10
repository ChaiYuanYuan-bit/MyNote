# Linux多线程基础知识

&emsp;&emsp;头文件`#include<pthread.h>`

多进程的数据空间是独立的，同一进程中的多个线程数据空间是共享的，线程消耗的资源比进程要少。
## **创建线程**
```
    //创建线程函数
    int pthread_create(pthread_t *thread,
                    const pthread_attr_t *attr,
                    void *(*start_routine) (void *),
                    void *arg);
```

各个参数的含义是：
*   pthread_t *thread：传递一个 pthread_t 类型的指针变量，也可以直接传递某个 pthread_t 类型变量的地址。pthread_t 是一种用于表示线程的数据类型，每一个 pthread_t 类型的变量都可以表示一个线程。

*   const pthread_attr_t *attr：用于手动设置新建线程的属性，例如线程的调用策略、线程所能使用的栈内存的大小等。大部分场景中，我们都不需要手动修改线程的属性，将 attr 参数赋值为 NULL，pthread_create() 函数会采用系统默认的属性值创建线程。
pthread_attr_t 类型以结构体的形式定义在<pthread.h>头文件中，此类型的变量专门表示线程的属性。

*   void *(*start_routine) (void *)：以函数指针的方式指明新建线程需要执行的函数，该函数的参数最多有 1 个（可以省略不写），形参和返回值的类型都必须为 void* 类型。void* 类型又称空指针类型，表明指针所指数据的类型是未知的。使用此类型指针时，我们通常需要先对其进行强制类型转换，然后才能正常访问指针指向的数据。
如果该函数有返回值，则线程执行完函数后，函数的返回值可以由 pthread_join() 函数接收。有关 phtread_join() 函数的用法，我们会在《获取线程函数返回值》一节给大家做详细讲解。

*   void *arg：指定传递给 start_routine 函数的实参，当不需要传递任何数据时，将 arg 赋值为 NULL 即可。

&emsp;&emsp;如果成功创建线程，pthread_create() 函数返回数字 0，反之返回非零值。各个非零值都对应着不同的宏，指明创建失败的原因，常见的宏有以下几种：
· EAGAIN：系统资源不足，无法提供创建线程所需的资源。
· EINVAL：传递给 pthread_create() 函数的 attr 参数无效。
· EPERM：传递给 pthread_create() 函数的 attr 参数中，某些属性的设置为非法操作，程序没有相关的设置权限。

## **等待线程退出**
```
    //等待线程退出
    int pthread_join(pthread_t thread, void ** retval);
```

各个参数的含义是：

&emsp;&emsp;thread 参数用于指定接收哪个线程的返回值；retval 参数表示接收到的返回值，如果 thread 线程没有返回值，又或者我们不需要接收 thread 线程的返回值，可以将 retval 参数置为 NULL。

&emsp;&emsp;pthread_join() 函数会一直阻塞调用它的线程，直至目标线程执行结束（接收到目标线程的返回值），阻塞状态才会解除。如果 pthread_join() 函数成功等到了目标线程执行结束（成功获取到目标线程的返回值），返回值为数字 0；反之如果执行失败，函数会根据失败原因返回相应的非零值，每个非零值都对应着不同的宏，例如：

*   EDEADLK：检测到线程发生了死锁。

*   EINVAL：分为两种情况，要么目标线程本身不允许其它线程获取它的返回值，要么事先就已经有线程调用 pthread_join() 函数获取到了目标线程的返回值。

*   ESRCH：找不到指定的 thread 线程。
  
## **查看线程**
在ps命令中加-xH参数也可以显示线程，加grep可以过滤内容。
```
    ps -xH
    ps -xH|grep book261
```
## **关闭线程**
```
    //子线程的终止
    void pthread_exit(void *retval);
```
参数的含义是：
retval 是 void* 类型的指针，可以指向任何类型的数据，它指向的数据将作为线程退出时的返回值。如果线程不需要返回任何数据，将 retval 参数置为 NULL 即可，如:
```
    pthread_exit(0);
```

## **线程参数传参&emsp;`void* arg`**

线程传参会遇到强制类型转换，如
```
    int mun = 0;

    传递num时需要将int类型强制转换为int*类型从而给void*赋值，又因为int是4字节，而32位系统下指针的长度是8字节，需要将int先强制转换为long，然后再转换为int*，即：

    (int*)(long)num

    线程函数接收参数是使用void* arg，使用时需要强制转换为int类型

    printf("传递的参数为：%d",(int)(long)arg);

```
## **线程资源的回收**

&emsp;&emsp;线程有joinable和unjoinable两种状态，若线程是joinable状态，当子线程的主函数终止时（自己退出或调用pthread_exit退出）不会释放线程所占用的内存资源，这种线程被称为“僵尸线程”

&emsp;&emsp;创建线程时默认属性连接的时joinable，即非分离的。

&emsp;&emsp;线程回收有四种方法：

*   创建线程后，在创建线程的程序中调用pthread_join等待线程退出，一般会不采取这种方法，因为pthread_join方法会阻塞。
`pthread_join(pthid,NULL);`

*   **线程分离**：创建线程前，调用pthread_attr_setdatachstate将线程设为detached，当该线程退出时，系统自动回收线程资源。
```
    pthread_attr_t attr;
    pthread_attr_init(&attr);
    pthread_attr_setdetachstate(&attr,PTHREAD_CREATE_DETACHED);  // 设置线程的属性。
```

*   创建线程后，在创建线程的程序中调用pthread_detach将新创建的线程设置为detached状态。&emsp;`pthread_detach(pthid);`

*   在线程主函数中调用pthread_detach改变自己的状态。&emsp;`pthread_detach(pthread_self());`
### **线程分离的好处**
一个可分离的线程是不可以被其他线程回收资源或者杀死的，他的存储器资源在他终止的时候可以由系统自动释放。 为了在使用线程的时候，避免线程的资源得不到正确的释放，从而导致了内存泄漏的问题。所以要确保进程为可分离的的状态，否则要进行线程等待已回收他的资源。

## **线程返回的状态**
`pthread_join(pthread_t thread, void ** retval);`中的retval是一个二级指针，通常需要对所传参数进行强制转换，如：
```
    int retval;
    pthread_join(pthread_t thread,(void**)&retval);
```
## **线程取消**
*   子线程在运行的过程中，在主进程或其它线程中调用`int pthread_cancel(pthread_t thread)`向指定线程发送`Cancel`信号，如果函数成功发送`Cancel`信号，返回数字0，否则返回非零值。**注意，该函数仅仅是向目标线程发送Cancel信号，而不是结束该线程！！！**
  
*   子线程结束执行相当于自己执行`pthread_exit(PTREAD_CANCELED)`语句，并且返回`PTHREAD_CANCELED`宏，等于-1。
  
*   子线程被取消后，在主进程中调用pthread_join得到线程的返回值PTHREAD_CANCELED，即-1.
  
*   子线程可以调用`int pthread_setcancelstate(int state,   int *oldstate) `设置对pthread_cancel请求的响应方式。`state`有两种值：`PTHREAD_CANCEL_ENABLE(缺省)`和`PTHREAD_CANCEL_DISABLE`。`old_state`如果不为`NULL`，则存入原来的`Cancel`状态以便恢复，`old_state`为空则不保存原来`Cancel`状态。
```
    int iOldState;
    //关闭取消命令，并保存原来的Cancel状态
    (VOID)pthread_setcancelstate(PTHREAD_CANCEL_DISABLE, &iOldState);
    //执行其他步骤
    ···
    ···
    ···
    //回复原来的Cancel状态
    (VOID)pthread_setcancelstate(iOldState, NULL);
```
*   子线程可以调用`int pthread_setcanceltype(int type, int *oldtype)`设置线程的取消方式，type可以取`PTHREAD_CANCEL_ASYNCHRONOUS`和`PTHREAD_CANCEL_DEFFERED`,仅当Cancel状态为Enable时有效。
```
    PTHREAD_CANCEL_DEFFERED //表示收到信号后继续运行至下一个取消点再退出

    PTHREAD_CANCEL_ASYNCHRONOUS //表示收到信号后立即退出
```
*   取消点：pthread_setcanceltype在`PTHREAD_CANCEL_DEFERRED`延迟取消模式下会在下一个取消点才会取消线程。取消点有很多，如printf，fprintf，i++等。还可以使用测试取消点函数`pthread_testcancel();`

## **线程清理**
子线程退出时可能还需要执行善后的工作，如释放资源和锁、回滚事务等。
善后的代码不合适写在线程主函数中，一般放在清理函数中。
```
    void pthread_cleanup_push(void(*routine)(void*),void*arg);//第一个参数是传一个返回值为void,形参为void*的函数，第二个参数arg是用于传给清零函数的参数

    void pthread_cleanuo_pop(int execute);
```
*   清理函数必须成对的书写在同一语句块中。

*   当线程被取消时，所有注册的清理函数以被推送到堆栈的顺序相反的顺序执行。

*   当线程通过调用`pthread_exit()`终止时，所有清理处理程序都将按照前一点所述执行。（**如果线程通过return终止，则不调用清理函数**）

*   当线程使用**非零的excute参数**调用pthread_cleanup_pop时，将弹出并执行最上面的清理函数。

## **多线程信号**

*   从外部向进程发送信号时，信号到达进程不会中断子线程。`如向父进程（主线程）发送信号，父进程会软中断，但是子线程不会中断。`

*   在多线程程序中，捕获信号的代码放在哪都一样，一般放在进程的主函数中。

*   在多线程程序中，**在某一个线程中调用`signal`或者`sigaction`等函数会改变所有线程中的信号处理函数**。

*   主进程向子线程发送信号用pthread_kill函数。`int pthread_kill(pthread thread,int sig);`。如果子线程没有设置信号处理函数，主进程则会直接退出。

*   在多线程代码中，可以使用`sigwait`、`sigwaitinfo`、`sigtimedwait`。

*   每个子线程可以调用`pthread_sigmask`来设置阻塞不同的信号。
*   线程内不要使用return，想退出线程可以使用pthread_exit()函数
*   线程可以**共享全局变量**，当然也可以共享TcpServer的m_clientfd成员变量，但是，创建线程的时候，为什么要把客户端的socket用参数传给线程主函数，而不是直接获取TcpServer.m_clientfd的值，因为主进程调用pthread_create创建线程后，立即返回循环重新Accept，创建线程需要时间，如果在这段时间内有新的客户端连接上来，TcpServer.m_clientfd的值会发生改变。
  
## **多线程写日志**
*   线程不多时，可以生成每个线程各自的日志
*   线程很多时，可以考虑互斥锁