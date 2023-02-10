options = optimset('GradObj','on','Display','on','MaxIter',100);%optimset就是创建一个用于优化函数的结构体，其中有各种参数，如这里允许用梯度下降，最大迭代次数为100，可见
initialTheta = zeros(2,1);
[optTheta, functionVal, exitFlag,output]= fminunc(@CostFunction, initialTheta, options)%寻找minimum local value