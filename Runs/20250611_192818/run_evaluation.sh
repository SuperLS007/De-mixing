#!/bin/bash

# 美化输出函数
print_separator() {
    echo "$(printf '=%.0s' $(seq 1 80))"
}

print_title() {
    title="$1"
    width=80
    padding=$(( (width - ${#title}) / 2 ))
    
    printf "%${padding}s" ""
    echo -n "$title"
    padding=$(( padding - (${#title} % 2 == 0 ? 0 : 1) ))
    printf "%${padding}s\n" ""
}

print_step() {
    echo -e "\n\033[1;34m>> $1\033[0m"
}

print_success() {
    echo -e "\033[1;32m✓ $1\033[0m"
}

print_error() {
    echo -e "\033[1;31m✗ $1\033[0m"
}

# 获取脚本所在目录的绝对路径
SCRIPT_DIR="$( cd "$( dirname "${BASH_SOURCE[0]}" )" && pwd )"
cd "$SCRIPT_DIR"

# 生成时间戳
TIMESTAMP=$(date +"%Y%m%d_%H%M%S")
print_separator
print_title "De-mixing 评估开始 [$TIMESTAMP]"
print_separator

# 创建目录结构
print_step "创建目录结构"
mkdir -p "Runs/$TIMESTAMP/bin"
mkdir -p "Runs/$TIMESTAMP/Results"
mkdir -p "Runs/$TIMESTAMP/GroundTruth"
mkdir -p "Runs/$TIMESTAMP/Output"
mkdir -p "Runs/$TIMESTAMP/Accuracy"

# 更新Latest链接
rm -rf "Runs/Latest"
ln -sf "$TIMESTAMP" "Runs/Latest"

print_success "目录结构创建完成"

# 复制代码文件作为备份
print_step "备份代码文件"
cp Generate_test_data.cpp "Runs/$TIMESTAMP/"
cp De-mixing.cpp "Runs/$TIMESTAMP/"
cp accuracy.cpp "Runs/$TIMESTAMP/"
cp -r include "Runs/$TIMESTAMP/"
cp run_evaluation.sh "Runs/$TIMESTAMP/"
print_success "代码文件备份完成"

# 编译代码
print_step "编译代码"

# 编译 Generate_test_data
g++ -std=c++11 Generate_test_data.cpp -o "Runs/$TIMESTAMP/bin/generate_test_data"
if [ $? -ne 0 ]; then
    print_error "Generate_test_data 编译失败"
    exit 1
fi
print_success "Generate_test_data 编译成功"

# 编译 De-mixing
g++ -std=c++11 De-mixing.cpp -o "Runs/$TIMESTAMP/bin/de_mixing"
if [ $? -ne 0 ]; then
    print_error "De-mixing 编译失败"
    exit 1
fi
print_success "De-mixing 编译成功"

# 编译 accuracy
g++ -std=c++11 accuracy.cpp -o "Runs/$TIMESTAMP/bin/accuracy"
if [ $? -ne 0 ]; then
    print_error "accuracy 编译失败"
    exit 1
fi
print_success "accuracy 编译成功"

# 运行测试数据生成
print_step "生成测试数据"
export RUN_TIMESTAMP="$TIMESTAMP"
"Runs/$TIMESTAMP/bin/generate_test_data"
if [ $? -ne 0 ]; then
    print_error "测试数据生成失败"
    exit 1
fi
print_success "测试数据生成完成"

# 运行去混币算法
print_step "运行去混币算法"
"Runs/$TIMESTAMP/bin/de_mixing"
if [ $? -ne 0 ]; then
    print_error "去混币算法运行失败"
    exit 1
fi
print_success "去混币算法运行完成"

# 评估准确率
print_step "评估准确率"
"Runs/$TIMESTAMP/bin/accuracy"
if [ $? -ne 0 ]; then
    print_error "准确率评估失败"
    exit 1
fi
print_success "准确率评估完成"

print_separator
print_title "De-mixing 评估完成"
echo "结果保存在: Runs/$TIMESTAMP"
echo "或者: Runs/Latest"
print_separator

exit 0 