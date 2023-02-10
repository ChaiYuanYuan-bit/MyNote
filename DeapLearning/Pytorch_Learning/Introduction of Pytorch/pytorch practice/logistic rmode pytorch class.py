import numpy as np
import matplotlib.pyplot as plt
import torch
import torch.nn.functional as F

x_data = torch.Tensor([[1.0], [2.0], [3.0]])
y_data = torch.Tensor([[0], [0], [1]])

class LogisticRegressionMode(torch.nn.Module):
    def __init__(self):
        super(LogisticRegressionMode,self).__init__()
        self.linear = torch .nn.Linear(1,1)

    def forward(self,x):
        y_pred = F.sigmoid(self.linear(x))
        return y_pred

model = LogisticRegressionMode()

criterion = torch.nn.BCELoss(size_average=False)
optimizer = torch.optim.SGD(model.parameters(),lr=0.01)

for epoch in range(1000):
    y_pred = model(x_data)
    loss = criterion(y_pred,y_data)
    if epoch%100 == 0:
        print(epoch,loss.item())
    optimizer.zero_grad()
    loss.backward()
    optimizer.step()

print('w=',model.linear.weight.item())
print('b=',model.linear.bias.item())

x_test = torch.Tensor([[4]])
y_test = model(x_test)
print("prediction",y_test)

x = np.linspace(0,10,200)#0~10取200个点
x_t = torch.Tensor(x).view((200,1))
y_t = model(x_t)
y = y_t.data.numpy()#转化成numpy
plt.plot(x,y)
plt.plot([0,10],[0.5,0.5],c='r')#(0,0.5) (10,0.5)两点间画线
plt.xlabel("x")
plt.ylabel("y")
plt.grid()
plt.show()