from torchvision.datasets import CIFAR10
from torchvision.transforms import transforms
from torch.utils.data import DataLoader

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
train_set =CIFAR10(root="./data",train=True,transform=transformations,download=True)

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