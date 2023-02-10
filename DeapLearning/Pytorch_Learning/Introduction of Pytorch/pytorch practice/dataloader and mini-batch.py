import torch
import numpy as np
from torch.utils.data import Dataset
from torch.utils.data import DataLoader
import  matplotlib.pyplot as plt
from visdom import Visdom


class DiabetesDataset(Dataset):
    def __init__(self, file_path):
        xy = np.loadtxt(file_path, delimiter=',', dtype=np.float32)
        self.len = xy.shape[0]
        self.x_data = torch.from_numpy(xy[:,:-1])
        self.y_data = torch.from_numpy(xy[:,[-1]])
        self.features = self.x_data.shape[1]

    def __getitem__(self, index):
        return self.x_data[index], self.y_data[index]

    def __len__(self):
        return self.len


dataset = DiabetesDataset('datasets/diabetes.csv.gz')
train_loader = DataLoader(dataset=dataset,
                          batch_size=32,
                          shuffle=False,
                          num_workers=2)


class Class_Model(torch.nn.Module):
    def __init__(self, features):
        super(Class_Model, self).__init__()
        self.linear1 = torch.nn.Linear(8, 6)
        self.linear2 = torch.nn.Linear(6, 4)
        self.linear3 = torch.nn.Linear(4, 1)
        self.activate1 = torch.nn.ReLU()
        self.activate2 = torch.nn.Sigmoid()

    def forward(self, x):
        x = self.activate1(self.linear1(x))
        x = self.activate1(self.linear2(x))
        x = self.activate2(self.linear3(x))
        return x


model = Class_Model(dataset.features)

criterion = torch.nn.BCELoss(reduction='mean')
optimizer = torch.optim.SGD(model.parameters(), lr=0.01)


loss_list = []
epoch_list = []
plt.ion()
plt.rcParams['figure.figsize'] = (10, 10)        # 图像显示大小
plt.rcParams['font.sans-serif']=['SimHei']   #防止中文标签乱码，还有通过导入字体文件的方法
plt.rcParams['axes.unicode_minus'] = False
plt.rcParams['lines.linewidth'] = 0.5   #设置曲线线条宽度
# 在windows下，利用spawn创建多进程，所以直接使用train_loader会报错，需要用if这样的语句进行封装
# 而在linux下需要用fork函数创建
if __name__ == '__main__':
    for epoch in range(100):
        loss_epoch=0
        for i, data in enumerate(train_loader, 0):  # data 拿到的是batch_size大小的矩阵
            # 1 准备数据
            inputs, labels = data
            # 2 forward
            y_pred = model(inputs)
            loss = criterion(y_pred, labels)
            # 3 backward
            optimizer.zero_grad()
            loss.backward()
            # update
            optimizer.step()
            loss_epoch = loss.item()
        print(epoch,loss_epoch)
        loss_list.append(loss_epoch)
        epoch_list.append(epoch)
        plt.clf()
        agraphic = plt.subplot(1, 1, 1)
        agraphic.set_title('loss')  # 添加子标题
        agraphic.set_xlabel('epoch', fontsize=10)  # 添加轴标签
        agraphic.set_ylabel('loss', fontsize=20)
        plt.plot(epoch_list, loss_list)
        plt.pause(0.1)
    plt.ioff()
    plt.show()




