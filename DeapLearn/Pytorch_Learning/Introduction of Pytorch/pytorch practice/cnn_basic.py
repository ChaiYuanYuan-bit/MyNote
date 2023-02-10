import matplotlib.pyplot as plt
import torch
import torch.nn.functional as F
import torch.optim as optim
from torch.utils.data import DataLoader
# torchvision 里自带的数据集
from torchvision import datasets
from torchvision import transforms

# batch-size
batch_size = 64
# transform工具，Compose方法类似于创建一个pipline，自动处理图片数据，将图片由w*h*c转化为c*w*h
transform = transforms.Compose([
    transforms.ToTensor(),
    transforms.Normalize((0.1307,), (0.3081,))  # 0.1307是MNIST数据集的均值，0.3081是其标准差,
    # Normalize是进行归一化处理
])

# 准备数据集
# 训练集
train_data = datasets.MNIST(
    root='data',
    train=True,
    download=True,
    transform=transform
)
train_loader = DataLoader(
    dataset=train_data,
    batch_size=batch_size,
    shuffle=True
)
# 测试集
test_data = datasets.MNIST(
    root='data',
    train=False,
    download=True,
    transform=transform
)
test_loader = DataLoader(
    dataset=test_data,
    batch_size=batch_size,
    shuffle=False
)


# 定义模型
class MNIST_Model(torch.nn.Module):
    def __init__(self):
        super(MNIST_Model, self).__init__()
        self.cov1 = torch.nn.Conv2d(1, 10, kernel_size=5)
        self.cov2 = torch.nn.Conv2d(10, 20, kernel_size=5)
        self.pooling = torch.nn.MaxPool2d(2)
        self.fc = torch.nn.Linear(320, 10)

    def forward(self, x):
        batch_size = x.size(0)  # （batch,height,width,channel）这里的batch是样本的个数
        x = F.relu(self.pooling(self.cov1(x)))
        x = F.relu((self.pooling(self.cov2(x))))
        x = x.view(batch_size, -1)  # 将每一个样本展开为一列
        x = self.fc(x)
        return x


model = MNIST_Model()
device = torch.device("cuda:0" if torch.cuda.is_available() else "cpu")
model.to(device)

critrion = torch.nn.CrossEntropyLoss()
optimizer = optim.SGD(model.parameters(), lr=0.01, momentum=0.5)

epoch_list = []
loss_list = []
accuracy_list = []


def train(epoch):
    running_loss = 0
    epoch_loss = 0
    epoch_list.append(epoch)
    for batch_idx, data in enumerate(train_loader, 0):
        inputs, target = data
        inputs, target = inputs.to(device), target.to(device)
        outputs = model(inputs)
        loss = critrion(outputs, target)
        optimizer.zero_grad()
        loss.backward()
        optimizer.step()
        running_loss += loss.item()
        epoch_loss = loss.item()
        if batch_idx % 300 == 0:
            print('[%d,%5d] loss: %.3f' % (epoch + 1, batch_idx + 1, running_loss / 300))
            running_loss = 0
    loss_list.append(epoch_loss)


def test():
    correct = 0
    total = 0
    with torch.no_grad():
        for data in test_loader:
            images, labels = data
            images, labels = images.to(device), labels.to(device)
            outputs = model(images)
            _, predicted = torch.max(outputs.data, dim=1)
            total += labels.size(0)
            correct += (predicted == labels).sum().item()
        accuracy_list.append(correct / 100)
        print('Accuracy on test set:%d %%' % (100 * correct / total))


if __name__ == '__main__':
    for epoch in range(10):
        train(epoch)
        test()

plt.subplot(1, 2, 1)
plt.title("train curve")
plt.plot(epoch_list, loss_list)
plt.xlabel("epoch")
plt.ylabel("loss")
plt.legend()

plt.subplot(1, 2, 2)
plt.title("test curve")
plt.plot(epoch_list, accuracy_list)
plt.xlabel("epoch")
plt.ylabel("loss")
plt.show()
