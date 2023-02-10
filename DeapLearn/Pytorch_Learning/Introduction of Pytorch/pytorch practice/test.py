import torch
import matplotlib.pyplot as plt
import numpy as np
from torch.utils.data import Dataset
from torch.utils.data import DataLoader


class Test_Datasets(Dataset):
    def __init__(self,filepath):
        xy = np.loadtxt(filepath,delimiter=',',dtype = np.float32)
        self.len = xy.shape[0]
        self.x_data = torch.from_numpy(xy[:,:-1])
        self.y_data = torch.from_numpy(xy[:,[-1]])

    def __getitem__(self, index):
        return self.x_data[index],self.y_data[index]

    def __len__(self):
        return self.len


train_data = Test_Datasets('datasets/diabetes.csv.gz')
train_loader = DataLoader(dataset=train_data,
                          batch_size=32,
                          shuffle=True,
                          num_workers=5)

class Test_Model(torch.nn.Module):
    def __init__(self):
        super(Test_Model, self).__init__()
        self.linear1 = torch.nn.Linear(8,6)
        self.linear2 = torch.nn.Linear(6,4)
        self.linear3 = torch.nn.Linear(4,1)
        self.activate1 = torch.nn.ReLU()
        self.activate2 = torch.nn.Sigmoid()
    def forward(self,x):
        x = self.activate1(self.linear1(x))
        x = self.activate1(self.linear2(x))
        x = self.activate2(self.linear3(x))
        return x

model = Test_Model()

criterion = torch.nn.BCELoss(reduction='mean')
optimizer = torch.optim.SGD(model.parameters(),lr=0.01)

if __name__ == '__main__':
    for epoch in range(100):
        loss_val=0
        for i,data in enumerate(train_loader,0):
            x_val,y_val = data
            y_pred = model(x_val)
            loss = criterion(y_pred,y_val)
            loss_val = loss.item()
            optimizer.zero_grad()
            loss.backward()
            optimizer.step()
        print(epoch, loss_val)