# 由于使用热编码hot-coding会使得输入的维度变高，
# 而且数据比较稀疏，所以引入了embedding层进行降维处理

import torch

num_class = 4
input_size = 4
hidden_size = 8
embedding_size = 10
num_layers = 2
batch_size = 1
seq_len = 5

idx2char = ['e', 'h', 'l', 'o']
x_data = [[1, 0, 2, 2, 3]]  # 输入hello (batch_size,seq_len)
y_data = [3, 1, 2, 3, 2]  # 输出ohlol (batch*seq_len)
inputs = torch.LongTensor(x_data)
labels = torch.LongTensor(y_data)  # 这里的targret要用long类型，因为做交叉熵时，类别必须是整形


class Model(torch.nn.Module):
    def __init__(self):
        super(Model, self).__init__()
        self.emb = torch.nn.Embedding(input_size, embedding_size)
        self.lstm = torch.nn.LSTM(input_size=embedding_size,
                                  hidden_size=hidden_size,
                                  num_layers=num_layers, )
        self.fc = torch.nn.Linear(hidden_size, num_class)

    def forward(self, x):
        (h0, c0) = (torch.randn(num_layers, x.size(1), hidden_size), torch.randn(num_layers, x.size(1), hidden_size))
        x = self.emb(x)
        x, _ = self.lstm(x, (h0, c0))
        x = self.fc(x)
        out = x.view(-1, num_class)
        return out


net = Model()
critrion = torch.nn.CrossEntropyLoss()
optimizer = torch.optim.Adam(net.parameters(), lr=0.05)
print(net)

for epoch in range(15):
    optimizer.zero_grad()
    outputs = net(inputs)  # outputs的大小为(seq_len*batch_size,hidden_size)
    loss = critrion(outputs, labels)
    loss.backward()
    optimizer.step()
    _, idx = outputs.max(dim=1)
    idx = idx.data.numpy()
    print('predicted:', ''.join([idx2char[x] for x in idx]), end='')
    print(', Epoch [%d/15] loss = %.3f' % (epoch + 1, loss.item()))
