from torchvision.datasets import CIFAR10
from torchvision.transforms import transforms
from torch.utils.data import DataLoader

import torch
import torch.nn as nn
import torchvision
import torch.nn.functional as F
from torch.optim import Adam
from torch.autograd import Variable
import matplotlib.pyplot as plt
import numpy as np

# 加载并标准化数据
# 定义训练集和测试集的转换操作
transformations = transforms.Compose([
    transforms.ToTensor(),
    transforms.Normalize((0.5, 0.5, 0.5), (0.5, 0.5, 0.5))
])

# CIFAR10数据集包含5万张训练图像。我们设置批次大小为10，以加载5000批次的图像。
batch_size = 10
number_of_labels = 10 

# 创建训练集实例
# 首次运行此代码时，CIFAR10训练数据集将被下载到本地
train_set = CIFAR10(root="./data",train=True,transform=transformations,download=True)

# 为训练集创建一个数据加载器，它将按批次大小读取数据并放入内存
train_loader = DataLoader(train_set, batch_size=batch_size, shuffle=True, num_workers=0)
print("The number of images in a training set is: ", len(train_loader)*batch_size)

# 创建测试集实例，注意 train 参数设为 False
# 首次运行此代码时，CIFAR10测试数据集将被下载到本地 
test_set = CIFAR10(root="./data", train=False, transform=transformations, download=True)

# 为测试集创建一个数据加载器，它将按批次大小读取数据并放入内存
# 注意测试加载器的 shuffle 参数设为 False
test_loader = DataLoader(test_set, batch_size=batch_size, shuffle=False, num_workers=0)
print("The number of images in a test set is: ", len(test_loader)*batch_size)

print("The number of batches per epoch is: ", len(train_loader))
classes = ('plane', 'car', 'bird', 'cat', 'deer', 'dog', 'frog', 'horse', 'ship', 'truck')

# 自定义卷积神经网络类，继承PyTorch网络基类nn.Module
class Network(nn.Module):
    def __init__(self):
        super(Network, self).__init__()
        
        self.conv1 = nn.Conv2d(in_channels=3, out_channels=12, kernel_size=5, stride=1, padding=1)
        self.bn1 = nn.BatchNorm2d(12)
        self.conv2 = nn.Conv2d(in_channels=12, out_channels=12, kernel_size=5, stride=1, padding=1)
        self.bn2 = nn.BatchNorm2d(12)
        self.pool = nn.MaxPool2d(2,2)
        self.conv4 = nn.Conv2d(in_channels=12, out_channels=24, kernel_size=5, stride=1, padding=1)
        self.bn4 = nn.BatchNorm2d(24)
        self.conv5 = nn.Conv2d(in_channels=24, out_channels=24, kernel_size=5, stride=1, padding=1)
        self.bn5 = nn.BatchNorm2d(24)
        self.fc1 = nn.Linear(24*10*10, 10)
    # 前向传播函数：定义数据从输入到输出的计算流程，训练/推理自动调用
    def forward(self, input):
        output = F.relu(self.bn1(self.conv1(input)))      
        output = F.relu(self.bn2(self.conv2(output)))     
        output = self.pool(output)                        
        output = F.relu(self.bn4(self.conv4(output)))     
        output = F.relu(self.bn5(self.conv5(output)))     
        output = output.view(-1, 24*10*10)
        output = self.fc1(output)

        return output

# 实例化搭建好的CNN网络模型
model = Network()

# 损失函数：交叉熵损失，适用于图像多分类任务
loss_fn = nn.CrossEntropyLoss()
optimizer = Adam(model.parameters(), lr=0.001, weight_decay=0.0001)

# 保存模型的函数
def saveModel():
    path = "./myFirstModel.pth"
    torch.save(model.state_dict(), path)

# 使用测试集测试模型并打印测试图片准确率的函数
def testAccuracy():
    
    model.eval()
    accuracy = 0.0
    total = 0.0
    device = torch.device("cuda:0" if torch.cuda.is_available() else "cpu")
    
    with torch.no_grad():
        for data in test_loader:
            images, labels = data
            # 在测试集上运行模型以预测标签
            outputs = model(images.to(device))
            # 得分最高的类别即为预测结果
            _, predicted = torch.max(outputs.data, 1)
            total += labels.size(0)
            accuracy += (predicted == labels.to(device)).sum().item()
    
    # 计算所有测试图片的准确率
    accuracy = (100 * accuracy / total)
    return(accuracy)


# 训练函数。我们只需循环遍历数据迭代器，将输入送入网络并执行优化。
def train(num_epochs):
    
    best_accuracy = 0.0

    # 指定运行设备
    device = torch.device("cuda:0" if torch.cuda.is_available() else "cpu")
    print("The model will be running on", device, "device")
    # 将模型参数与缓存数据转移至CPU或GPU
    model.to(device)

    for epoch in range(num_epochs):  # 多次循环遍历数据集
        running_loss = 0.0
        running_acc = 0.0

        for i, (images, labels) in enumerate(train_loader, 0):
            
            # 获取输入数据
            images = Variable(images.to(device))
            labels = Variable(labels.to(device))

            # 清空参数梯度
            optimizer.zero_grad()
            # 使用训练集图片预测类别
            outputs = model(images)
            # 根据模型输出与真实标签计算损失
            loss = loss_fn(outputs, labels)
            # 损失反向传播
            loss.backward()
            # 根据计算出的梯度更新参数
            optimizer.step()

            # 每1000张图片打印一次训练信息
            running_loss += loss.item()     # 取出损失数值
            if i % 1000 == 999:    
                # 每1000步打印一次（每个轮次打印两次）
                print('[%d, %5d] loss: %.3f' %
                      (epoch + 1, i + 1, running_loss / 1000))
                # 重置累计损失
                running_loss = 0.0

        # 在全部10000张测试图片上计算并打印当前轮次平均准确率
        accuracy = testAccuracy()
        print('For epoch', epoch+1,'the test accuracy over the whole test set is %d %%' % (accuracy))
        
        # 如果当前准确率为历史最优，则保存模型
        if accuracy > best_accuracy:
            saveModel()
            best_accuracy = accuracy

# 展示图片的函数
def imageshow(img):
    img = img / 2 + 0.5 # 取消规范化
    npimg = img.numpy()
    plt.imshow(np.transpose(npimg, (1, 2, 0)))
    plt.show()


# 使用一批图片测试模型并展示真实标签与预测标签的函数
def testBatch():
    # 从测试数据加载器中获取一批图片
    images, labels = next(iter(test_loader))

    # 将所有图片拼接成一张网格图展示
    imageshow(torchvision.utils.make_grid(images))

    # 在控制台打印真实标签
    print('Real labels: ', ' '.join('%5s' % classes[labels[j]] 
                               for j in range(batch_size)))

    # 使用模型对这批样本进行预测
    outputs = model(images)
    
    # 得到10个类别的预测概率，概率最大值对应的类别即为预测标签
    _, predicted = torch.max(outputs, 1)
    
    # 打印预测标签，与真实标签做对比
    print('Predicted: ', ' '.join('%5s' % classes[predicted[j]] 
                              for j in range(batch_size)))

# 每个类别单独准确率
def testClassess():
    class_correct = list(0. for i in range(number_of_labels))
    class_total = list(0. for i in range(number_of_labels))
    with torch.no_grad():
        for data in test_loader:
            images, labels = data
            outputs = model(images)
            _, predicted = torch.max(outputs, 1)
            c = (predicted == labels).squeeze()
            for i in range(batch_size):
                label = labels[i]
                class_correct[label] += c[i].item()
                class_total[label] += 1

    for i in range(number_of_labels):
        print('Accuracy of %5s : %2d %%' % (
            classes[i], 100 * class_correct[i] / class_total[i]))
    
if __name__ == "__main__":
    
    # 开始训练模型
    train(5)
    print('Finished Training')

    # 测试整体分类准确率
    testAccuracy()
    
    # 加载刚刚训练保存的模型，测试各标签预测效果
    model = Network()
    path = "myFirstModel.pth"
    model.load_state_dict(torch.load(path))

    # 打印每个类别单独准确率
    testClassess()

    # 用一批图片进行可视化测试
    testBatch()