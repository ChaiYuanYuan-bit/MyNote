import torch
import numpy as np
# 标量（scalar）是只有大小的量，没有方向，如1,2,3
# 向量（vector）是有大小和方向的量，如（1,2）
# 矩阵（matrix）是向量组合而成的，如[1,2;3,4]
# 张量（tensor）是按照任意维度排列的一堆数字的推广。如矩阵是三维张量下的一个切面
print(f"############################################################\n")
data = [[1, 2], [3, 4]]  # list
x_data = torch.tensor(data)  # from list to tensor

np_array = np.array(data)
x_np = torch.from_numpy(np_array)  # transfer numpy to tensor

x_ones = torch.ones_like(x_data)  # retains the properties of x_data
print(f"Ones Tensor: \n {x_ones} \n")

x_rand = torch.rand_like(x_data, dtype=torch.float)  # overrides the datatype of x_data
print(f"Random Tensor: \n {x_rand} \n")
############################################################
print(f"############################################################\n")
print(f"shape is a tuple(元组) of tensor dimensions\n")
shape = (2, 3,)  # shape is a tuple(元组) of tensor dimensions
rand_tensor = torch.rand(shape)
ones_tensor = torch.ones(shape)
zeros_tensor = torch.zeros(shape)

print(f"Random Tensor: \n {rand_tensor} \n")
print(f"Ones Tensor: \n {ones_tensor} \n")
print(f"Zeros Tensor: \n {zeros_tensor}")
#############################################################
print(f"############################################################\n")
print(f"# Tensor attributes describe their shape, datatype,and the device on which they are stored. Store tensor on cpu\n")
# Tensor attributes describe their shape, datatype,
# and the device on which they are stored.
# store tensor on cpu
tensor = torch.rand(3, 4)

print(f"Shape of tensor: {tensor.shape}")
print(f"Datatype of tensor: {tensor.dtype}")
print(f"Device tensor is stored on: {tensor.device}")
#############################################################
print(f"############################################################\n")
print(f"We move our tensor to the GPU if available,\n"
      f"用方法to()可以将Tensor在CPU和GPU（需要硬件支持）之间相互移动。\n")
# We move our tensor to the GPU if available
if torch.cuda.is_available():
    device = torch.device("cuda")  # GPU
    gpu_tensor1 = torch.ones_like(tensor, device=device)  # 直接创建一个在GPU上的Tensor
    gpu_tensor2 = tensor.to(device)  # 等价于 .to("cuda")
    z = gpu_tensor1 + gpu_tensor2
    print(z)
    print(z.to("cpu", torch.double))  # to()还可以同时更改数据类型
    # GPU和CPU上的tensor不可以直接进行运行，需要转换
    cpu_tensor = torch.rand(tensor.shape)
    try:
        print(cpu_tensor+gpu_tensor1) ##报错
    except:
        print("GPU和CPU上的tensor不可以直接进行计算\n")
        cpu2gpu = cpu_tensor.to(device)
        print(cpu2gpu + gpu_tensor1)
#############################################################
print(f"############################################################\n")
print(f"use torch.cat to concatenate a sequence of tensors along a given dimension\n")
# Standard numpy-like indexing and slicing:
tensor = torch.ones(4, 4)
tensor[:, 1] = 0
print(tensor)
#  use torch.cat to concatenate a sequence of tensors along a given dimension
t1 = torch.cat([tensor, tensor, tensor], dim=1)  # dim=1表示横向拼接
print(t1)
#############################################################
print(f"############################################################\n")
print(f"矩阵运算\n")
# 矩阵运算
# 点乘
print(f"tensor.mul(tensor) \n {tensor.mul(tensor)} \n")
# Alternative syntax:
print(f"tensor * tensor \n {tensor * tensor}")
# 矩阵乘法
# This computes the matrix multiplication between two tensors
print(f"tensor.matmul(tensor.T) \n {tensor.matmul(tensor.T)} \n")
# Alternative syntax:
print(f"tensor @ tensor.T \n {tensor @ tensor.T}")
# 矩阵元素加
print(tensor, "\n")
tensor.add_(5)
print(tensor)
#############################################################
print(f"############################################################\n")
print(f"Bridge with NumPy\n")
# Bridge with NumPy
# 我们很容易用numpy()和from_numpy()将Tensor和NumPy中的数组相互转换。
# 但是需要注意的一点是： 这两个函数所产生的的Tensor和NumPy中的数组共享相同的内存（所以他们之间的转换很快），改变其中一个时另一个也会改变！！！
# tensor to numpy
t = torch.ones(5)
print(f"t: {t}")
n = t.numpy()
print(f"n: {n}")
t.add_(1)
print(f"t: {t}")
# numpy to tensor
n = np.ones(5)
t = torch.from_numpy(n)
np.add(n, 1, out=n) # out 参数可以使用原来的y的内存，从而不必开辟新的内存
print(f"t: {t}")
print(f"n: {n}")
# 还有一个常用的将NumPy中的array转换成Tensor的方法就是torch.tensor(),
# 需要注意的是，此方法总是会进行数据拷贝（就会消耗更多的时间和空间），
# 所以返回的Tensor和原来的数据不再共享内存。
a = torch.ones(5)
b = a.numpy()
print(a, b)

a += 1
print(a, b)
b += 1
print(a, b)
print("内存是否相同：",id(a)==id(b))
#############################################################
print(f"############################################################\n")
print(f"用view()/reshape()来改变Tensor的形状：\n")
# 用view()来改变Tensor的形状：
# 注意view()返回的新Tensor与源Tensor虽然可能有不同的size，
# 但是是共享data的，也即更改其中的一个，另外一个也会跟着改变。
# (顾名思义，view仅仅是改变了对这个张量的观察角度，内部数据并未改变)
x = torch.ones(3, 5)
y = x.view(15)
z = x.view(-1, 5)  # -1所指的维度可以根据其他维度的值推出来
print(x.size(), y.size(), z.size())
# Pytorch还提供了一个reshape()可以改变形状，
# 但是此函数并不能保证返回的是其拷贝，所以不推荐使用。推荐先用clone创造一个副本然后再使用view
x_cp = x.clone().view(15)
x -= 1
print(x)
print(x_cp)

#############################################################
print(f"############################################################\n")
print(f"用item()将一个标量Tensor转换成一个Python number\n")
# 另外一个常用的函数就是item(), 它可以将一个标量Tensor转换成一个Python number
# 注意，只能是一个
x = torch.randn(1)
print(x)
print(x.item())

#############################################################
print(f"############################################################\n")
print(f"tensor的内存消耗\n")
# 索引操作是不会开辟新内存的，而像y = x + y这样的运算是会新开内存的，然后将y指向新内存
x = torch.tensor([1, 2])
y = torch.tensor([3, 4])
id_before = id(y)
y = y + x
print(id(y) == id_before) # False
# 如果想指定结果到原来的y的内存，我们可以使用前面介绍的索引来进行替换操作
x = torch.tensor([1, 2])
y = torch.tensor([3, 4])
id_before = id(y)
y[:] = y + x
print(id(y) == id_before) # True
# 我们还可以使用运算符全名函数中的out参数或者自加运算符+=(也即add_())达到上述效果
# 例如torch.add(x, y, out=y)和y += x(y.add_(x))
x = torch.tensor([1, 2])
y = torch.tensor([3, 4])
id_before = id(y)
torch.add(x, y, out=y) # y += x, y.add_(x)
print(id(y) == id_before) # True

