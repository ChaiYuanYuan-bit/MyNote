import torch

x_data = torch.Tensor([[1.0], [2.0], [3.0]])
y_data = torch.Tensor([[2.0], [4.0], [6.0]])


##继承nn.module
class LinearMode(torch.nn.Module):
    def __init__(self):
        super(LinearMode, self).__init__()
        self.linear = torch.nn.Linear(1, 1)

    def forward(self, x):
        y_pred = self.linear(x)
        return y_pred


model = LinearMode()

criterion = torch.nn.MSELoss(size_average=False)#利用均方误差函数求损失
optimizer = torch.optim.SGD(model.parameters(), lr=0.01)

for epoch in range(1000):
    y_pred = model(x_data)
    loss = criterion(y_pred, y_data)
    if epoch % 10 == 0:
        print(epoch,loss.item())
    optimizer.zero_grad() #先对优化器进行清零
    loss.backward()
    optimizer.step()

print('w=',model.linear.weight.item()) #.data返回的时一个tensor； .item返回的是一个数值
print('b=',model.linear.bias.item())

x_test = torch.Tensor([[4.0]])
y_test = model(x_test)

print('y_pred=',y_test)
