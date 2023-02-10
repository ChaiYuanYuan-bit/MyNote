import torch

x = torch.ones(5)  # input tensor
y = torch.zeros(3)  # expected output
w = torch.randn(5, 3, requires_grad=True)
b = torch.randn(3, requires_grad=True)
z = torch.matmul(x, w)+b
loss = torch.nn.functional.binary_cross_entropy_with_logits(z, y)
print(f"Gradient function for z = {z.grad_fn}")
print(f"Gradient function for loss = {loss.grad_fn}")

loss.backward()
print(w.grad)
print(b.grad)

# Disabling Gradient Tracking
#reasons:To speed up computations when you are only doing forward pass,
# because computations on tensors that do not track gradients would be more efficient.
print(z.requires_grad)
with torch.no_grad():
    z = torch.matmul(x, w)+b
print("使用with torch.no_grad()取消requires_grad：",z.requires_grad)
#or
z = torch.matmul(x, w)+b
z_det = z.detach()
print("使用.detach()取消requires_grad：",z_det.requires_grad)
# 可以用.requires_grad_()的方式改变requires_grad的属性
z = torch.matmul(x, w)+b
z_det = z.detach()
z.requires_grad_(True)
print("使用.requires_grad_添加requires_grad属性：",z.requires_grad)