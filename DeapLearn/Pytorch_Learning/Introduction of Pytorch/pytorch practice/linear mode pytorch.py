import torch
import matplotlib.pyplot as plt
import numpy as np

x_data = [1.0, 2.0, 3.0]
y_data = [2.0, 4.0, 6.0]

w = torch.Tensor([1.0])
w.requires_grad = True

learning_rate = 0.01


def forward(x):
    return x * w


def cost(x, y):
    y_pred = forward(x)
    return (y_pred - y) ** 2


print("predict (before  training)", 4, forward(4))
cost_list = []
epoch_list = []

for epoch in range(100):
    l = 0
    for x, y in zip(x_data, y_data):
        l = cost(x, y)
        l.backward()
        print('\tgrad:', x, y, w.grad.item())
        w.data = w.data - learning_rate * w.grad.data
        w.grad.data.zero_()
        cost_list.append(l.item())
        epoch_list.append(epoch)
    if epoch % 10 == 0:
        print("process:", epoch, l.item())
print("predict (after  training)", 4, forward(4))
plt.plot(cost_list, epoch_list)
plt.xlabel("epoch")
plt.ylabel("cost")
plt.show()
