//Chapter1-Week2
// numpy is the fundamental package for scientific computing with Python.
// h5py is a common package to interact with a dataset that is stored on an H5 file.
// matplotlib is a famous library to plot graphs in Python.
// PIL and scipy are used here to test your model with your own picture at the end.
import numpy as np
//numpy 常用操作：
    np.exp() //指数函数，可以用作矩阵运算
    math.exp()//不能用于矩阵运算
    np.array()
            /*
                    np.array([[1],[2],[3]]) 创建一个三行一列的矩阵
                    np.array([[1,2,3]])创建一个一行三列的矩阵
                    np.array([[1,2,3],[4,5,6],[7,8,9]])创建一个三行三列的矩阵
                    x=np.array([[[1,2,3],
                                [4,5,6],
                                [7,8,9]],
                            [[10,11,12],
                                [13,14,15],
                                [16,17,18]]])
                    print(x.shape)
                        (2,3,3)//2层，3行，3列
                */
    np.ones()
    np.zeros(shape, dtype=float, order='C')
    np.shape()//返回值为（channels,rows,colums）或者（rows,colum）
    x=x.reshape(-1,1)//-1 的意思是，确定列数后，行数由 总数 / 列数 确定，如果 a 有 n 个元素，列为 3，则行数 = n / 3
    x=x.reshape(1,-1)//-1 的意思是，确定行数后，列数由 总数 / 行数 确定，如果 a 有 n 个元素，行为 3，则列数 = n / 3
    np.dot()//矩阵乘法，若是两1维矩阵，则作内积
    np.outer(a,b)//用求两一维矩阵的外积，如果a，b是高维数组，函数会自动将其flatten成1维

            /*  np.outer([1,2,3],[4,5,6])
                np.outer([[1],[2],[3]],[4,5,6])
                上面两句运行结果都是
                    array([[ 4,  5,  6],
                        [ 8, 10, 12],
                        [12, 15, 18]])
            */
    np.sum()//axis=0,将列相加，压缩为行；axis=1，将行相加，压缩为列；keepdims=True 使用brodacting
    np.multiply()//用来做矩阵点乘,与a*b的结果相同
    a**2//矩阵元素的平方
    np.linalg.norm(x,ord=2,axis=1,keepdims=True)// ord=2是返回元素的平方和再开平方，axis=1是指按照每一行运算，axis=0则是按照每一列运算，
                                                //keepdims=True 是使用python的brodcast机制
    np.random.rand(m,n)//本函数可以返回一个或一组服从**“0~1”均匀分布**的随机样本值
    np.random.randn(m,n)//是从标准正态分布中返回一个或多个样本值，均值为零，方差为1
    np.random.randint(m,n)//返回m*n整数矩阵
    np.zeros((m,n))//返回m*n的零矩阵
    np.squeeze()//将shape中为1的维度去掉
//Chapter1-Week3
    copy.copy() //浅拷贝
    copy.deepcopy()//深拷贝
            /*举个例子
            >>> import copy
            >>> origin = [1, 2, [3, 4]]
            #origin 里边有三个元素：1， 2，[3, 4]
            >>> cop1 = copy.copy(origin)
            >>> cop2 = copy.deepcopy(origin)
            >>> cop1 == cop2
            True
            >>> cop1 is cop2
            False 
            #cop1 和 cop2 看上去相同，但已不再是同一个object
            >>> origin[2][0] = "hey!" 
            >>> origin
            [1, 2, ['hey!', 4]]
            >>> cop1
            [1, 2, ['hey!', 4]]
            >>> cop2
            [1, 2, [3, 4]]
            #把origin内的子list [3, 4] 改掉了一个元素，观察 cop1 和 cop2
            */
//Chapter2-Week1            
    .astype(int)可以将(matrix<threshold)得到的true，false值转化为0,1
    np.linalg.norm()//可以求向量的模长,linalg是线性代数算法库
    np.random.permutation(m)//返回一个0~m-1的随机排列
        如：
            permutation = list(np.random.permutation(m))
            shuffled_X = X[:, permutation]
            shuffled_Y = Y[:, permutation].reshape((1, m))
        可以将X和对应的Y打乱，重新排序
    math.floor(n)//返回一个小于等于的最大整数
    

