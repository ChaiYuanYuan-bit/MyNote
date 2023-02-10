#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <stdlib.h>
#include <netdb.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <arpa/inet.h>

int main(int argc, char *argv[])
{
    if (argc != 2)
    {
        printf("Using: ./server port\nExample:./server 5005 \n\n");
        return -1;
    }

    //第一步：创建服务端的socket
    int listenfd;
    if ((listenfd = socket(AF_INET, SOCK_STREAM, 0)) == -1)
    {
        perror("socket");
        return -1;
    }
    //设置SO_REUSEADDR选项
    //int opt = 1;
    //unsigned int len = sizeof(opt);
    //setsockopt(listenfd, SOL_SOCKET, SO_REUSEADDR, &opt, len);
    //第二步：把服务端用于通信的地址和端口绑定到socket上
    struct sockaddr_in serveraddr;
    memset(&serveraddr, 0, sizeof(serveraddr));
    serveraddr.sin_family = AF_INET;
    serveraddr.sin_addr.s_addr = htonl(INADDR_ANY);
    serveraddr.sin_port = htonl(atoi(argv[1]));
    if (bind(listenfd, (struct sockaddr *)&serveraddr, sizeof(serveraddr)) != 0)
    {
        perror("bind");
        close(listenfd);
        return -1;
    }

    //第三步：把socket设置为监听模式
    if (listen(listenfd, 3) != 0)
    {
        perror("listen");
        close(listenfd);
        return -1;
    }

    //第四步：接受客户端的连接
    int clientfd;
    int socklen = sizeof(struct sockaddr_in);
    struct sockaddr_in clientaddr;
    clientfd = accept(listenfd, (struct sockaddr *)&clientaddr, (socklen_t *)&socklen);
    printf("Client(%s)connected\n", inet_ntoa(clientaddr.sin_addr));

    //第五步：与客户端通信，接收客户端发来的报文后恢复ok
    char buffer[1024];
    while (1)
    {
        int iret;
        memset(buffer, 0, sizeof(buffer));
        if ((iret = recv(clientfd, buffer, sizeof(buffer), 0)) <= 0)
        {
            printf("iret=%d\n", iret);
            break;
        }
        printf("Receive: &%s\n", buffer);
        strcpy(buffer, "ok");
        if ((iret = send(clientfd, buffer, strlen(buffer), 0)) <= 0)
        {
            perror("send");
            break;
        }
        printf("Send: %s\n", buffer);
    }
    //关闭socket，释放资源
    close(listenfd);
    close(clientfd);
}