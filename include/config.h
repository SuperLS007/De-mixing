#ifndef CONFIG_H
#define CONFIG_H

#include <string>

// 全局配置参数
struct Config {
    // 结果文件数量(完全自定义)
    static const int NUMBER_OF_RESULT = 10;
    
    // 每个文件中的输入交易数量（数据库里上限1.2w）
    static const int NUMBER_OF_TRANSACTION = 50;
    
    // 是否随机选择数据库中的输入交易 (1:随机选择, 0:顺序选择)
    static const int RANDOM_SELECTION = 1;
    
    // 混币服务参数
    static const int HELIX_MAXIMUM_DELAY = 1440;  // 最大延迟时间(分钟)
    static const int HELIX_MAXIMUM_WITHDRAW = 5;  // 最大输出交易数
    static constexpr double HELIX_FEE = 2.5;      // 手续费百分比
    
    // 地址索引
    static const int ADDRESS_INDEX = 4;
    
    // 目录配置
    static std::string RUN_TIMESTAMP;             // 当前运行的时间戳
    static std::string BASE_DIR;                  // 基础目录
    static std::string DATA_DIR;                  // 数据目录
    static std::string RESULTS_DIR;               // 结果目录
    static std::string GROUND_TRUTH_DIR;          // 真相数据目录
    static std::string OUTPUT_DIR;                // 输出目录
    static std::string ACCURACY_DIR;              // 准确率目录
    static std::string BIN_DIR;                   // 可执行文件目录
    
    // 文件名
    static const std::string INPUT_DATA_FILE;     // 输入数据文件名
    
    // 初始化目录
    static void initDirectories(const std::string& timestamp);
};

// 初始化静态常量
const int Config::NUMBER_OF_RESULT;
const int Config::NUMBER_OF_TRANSACTION;
const int Config::RANDOM_SELECTION;
const int Config::HELIX_MAXIMUM_DELAY;
const int Config::HELIX_MAXIMUM_WITHDRAW;
constexpr double Config::HELIX_FEE;
const int Config::ADDRESS_INDEX;
const std::string Config::INPUT_DATA_FILE = "Chainalysis_Helix_Mixer_input_June.txt";

// 静态变量定义
std::string Config::RUN_TIMESTAMP = "";
std::string Config::BASE_DIR = "";
std::string Config::DATA_DIR = "Data/";
std::string Config::RESULTS_DIR = "";
std::string Config::GROUND_TRUTH_DIR = "";
std::string Config::OUTPUT_DIR = "";
std::string Config::ACCURACY_DIR = "";
std::string Config::BIN_DIR = "";

// 初始化目录
void Config::initDirectories(const std::string& timestamp) {
    RUN_TIMESTAMP = timestamp;
    BASE_DIR = "Runs/" + timestamp + "/";
    RESULTS_DIR = BASE_DIR + "Results/";
    GROUND_TRUTH_DIR = BASE_DIR + "GroundTruth/";
    OUTPUT_DIR = BASE_DIR + "Output/";
    ACCURACY_DIR = BASE_DIR + "Accuracy/";
    BIN_DIR = BASE_DIR + "bin/";
}

#endif // CONFIG_H 