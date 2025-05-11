# De-mixing 比特币混币服务去匿名化算法

本项目实现了一个用于比特币混币服务去匿名化的算法，能够匹配混币服务中的输入和输出交易。项目基于论文 ['A Practical De-mixing Algorithm for Bitcoin Mixing Services'](https://dl.acm.org/citation.cfm?id=3205234)。

## 项目结构

```
De-mixing/
├── include/           # 头文件目录
│   └── config.h       # 配置文件
├── Generate_test_data.cpp  # 测试数据生成程序
├── De-mixing.cpp      # 去混币算法实现
├── accuracy.cpp       # 准确率评估程序
├── run_evaluation.sh  # 自动化评估脚本
├── Data/              # 输入数据目录
└── Runs/              # 运行结果目录
    ├── [timestamp]/   # 每次运行的结果目录
    │   ├── bin/       # 编译后的可执行文件
    │   ├── Results/   # 生成的交易数据
    │   ├── GroundTruth/  # 真实匹配数据
    │   ├── Output/    # 去混币算法输出
    │   └── Accuracy/  # 准确率评估结果
    └── Latest -> [timestamp]  # 最新运行结果的链接
```

## 工作流程

1. **生成测试数据**：`Generate_test_data` 读取真实混币服务数据，生成模拟的输入和输出交易
2. **去混币算法**：`De-mixing` 分析交易数据，尝试匹配输入和输出交易
3. **准确率评估**：`accuracy` 比较算法结果与真实匹配，计算准确率

## 配置参数

主要配置参数位于 `include/config.h`：

- `NUMBER_OF_RESULT`：生成的结果文件数量
- `NUMBER_OF_TRANSACTION`：每个文件中的输入交易数量
- `RANDOM_SELECTION`：是否随机选择输入交易
- `HELIX_MAXIMUM_DELAY`：最大延迟时间(分钟)
- `HELIX_MAXIMUM_WITHDRAW`：最大输出交易数
- `HELIX_FEE`：手续费百分比

## 使用方法

直接运行评估脚本：

```bash
cd De-mixing
./run_evaluation.sh
```

这将自动执行以下步骤：
1. 创建基于时间戳的目录结构
2. 编译所有程序
3. 生成测试数据
4. 运行去混币算法
5. 评估算法准确率
6. 输出结果摘要

## 结果查看

评估完成后，可以在以下位置查看结果：
- `Runs/[timestamp]/Results/`：生成的交易数据
- `Runs/[timestamp]/GroundTruth/`：真实匹配数据
- `Runs/[timestamp]/Output/`：去混币算法输出和匹配结果
- `Runs/[timestamp]/Accuracy/`：准确率评估结果
  - `accuracy_X.txt`：简要准确率结果
  - `accuracy_detail_X.log`：详细匹配日志
- `Runs/Latest/`：指向最新运行结果的链接 