# 全连接网络又叫Dense NeuralNetwork（DNN）
# RNN网络的输入序列是有”时间“关系的，而且下一次的输入都与之间的输入有关系
# [batch_size,seq_len,input_dim],batch_size是批次大小，seq_len是序列长度，比如预测天气，
# 每四天为一组，第四天是输出，前三天作为一个序列输入，所以序列长度为3，而每天的特征维度就是input_dim

import torch

batch_size = 1
seq_len = 3
input_size = 4
hidden_size = 2
num_layers = 1

cell = torch.nn.RNN(input_size = input_size,hidden_size=hidden_size,num_layers=num_layers)
# batch_first=True,要把输入的数据集改变
# cell = torch.nn.RNN(input_size = input_size,hidden_size=hidden_size,num_layers=num_layers,batch_first=True)
# (seq,batch,features)
inputs = torch.randn(seq_len,batch_size,input_size)
# inputs = torch.randn(batch_size,seq_len,input_size)
hidden = torch.zeros(num_layers,batch_size,hidden_size)

out,hidden = cell(inputs,hidden)

print('output size:',out.shape)
print('output:',out)
print('hidden size:',hidden.shape)
print('hidden:',hidden)