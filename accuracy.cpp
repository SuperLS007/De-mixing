/*
 * 准确率评估代码
 * 用于比较去混币算法的结果与真实数据，计算准确率
 */

#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <map>
#include <iomanip>
#include <cmath>
#include <algorithm>
#include <cstdlib>
#include <sstream>  // 添加 sstream 头文件以使用 stringstream
#include "include/config.h"

using namespace std;

// 交易结构体
struct transaction {
    string type;
    string address;
    double amount;
    int yyyy, mm, dd, hour, minute;
};

// 匹配结果结构体
struct match_result {
    transaction input;
    vector<transaction> outputs;
};

// 读取交易数据
void read_transaction(const string& filename, vector<transaction>& transactions) {
    ifstream file(filename);
    if (!file.is_open()) {
        cerr << "无法打开文件: " << filename << endl;
        return;
    }

    transaction t;
    while (file >> t.type >> t.address >> t.yyyy >> t.mm >> t.dd >> t.hour >> t.minute >> t.amount) {
        transactions.push_back(t);
    }
    file.close();
}

// 读取匹配结果
void read_match_results(const string& filename, vector<match_result>& results) {
    ifstream file(filename);
    if (!file.is_open()) {
        cerr << "无法打开文件: " << filename << endl;
        return;
    }

    string line;
    while (getline(file, line)) {
        if (line.empty()) continue;
        
        match_result result;
        stringstream ss(line);
        
        // 读取输入交易
        ss >> result.input.type >> result.input.address >> result.input.yyyy;
        char dash;
        ss >> result.input.mm >> dash >> result.input.dd;
        ss >> result.input.hour >> dash >> result.input.minute;
        ss >> result.input.amount;
        
        // 读取输出交易
        while (getline(file, line) && !line.empty()) {
            transaction output;
            stringstream out_ss(line);
            out_ss >> output.type >> output.address >> output.yyyy;
            out_ss >> output.mm >> dash >> output.dd;
            out_ss >> output.hour >> dash >> output.minute;
            out_ss >> output.amount;
            result.outputs.push_back(output);
        }
        
        results.push_back(result);
    }
    file.close();
}

// 比较两个交易是否相同
bool compare_transactions(const transaction& a, const transaction& b) {
    return (a.type == b.type && 
            a.address == b.address && 
            a.yyyy == b.yyyy && 
            a.mm == b.mm && 
            a.dd == b.dd && 
            a.hour == b.hour && 
            a.minute == b.minute && 
            fabs(a.amount - b.amount) < 1e-10);
}

// 格式化交易信息为字符串
string transaction_to_string(const transaction& t) {
    stringstream ss;
    ss << t.type << " " << t.address << " " 
       << t.yyyy << "-" << t.mm << "-" << t.dd << " "
       << t.hour << ":" << t.minute << " " << t.amount;
    return ss.str();
}

// 比较两个匹配结果是否相同
bool compare_match_results(const match_result& a, const match_result& b, ofstream& log_file) {
    // 比较输入交易
    bool input_match = compare_transactions(a.input, b.input);
    
    if (!input_match) {
        log_file << "输入交易不匹配:" << endl;
        log_file << "  真实: " << transaction_to_string(a.input) << endl;
        log_file << "  算法: " << transaction_to_string(b.input) << endl;
        return false;
    }
    
    log_file << "输入交易匹配: " << transaction_to_string(a.input) << endl;
    
    // 比较输出交易（不考虑顺序）
    if (a.outputs.size() != b.outputs.size()) {
        log_file << "输出交易数量不匹配: 真实=" << a.outputs.size() 
                << ", 算法=" << b.outputs.size() << endl;
        return false;
    }
    
    // 检查每个输出交易是否都能在另一个结果中找到匹配
    vector<bool> b_matched(b.outputs.size(), false);
    bool all_outputs_match = true;
    
    log_file << "输出交易比对:" << endl;
    
    for (size_t i = 0; i < a.outputs.size(); i++) {
        bool found = false;
        size_t match_idx = 0;
        
        for (size_t j = 0; j < b.outputs.size(); j++) {
            if (!b_matched[j] && compare_transactions(a.outputs[i], b.outputs[j])) {
                found = true;
                b_matched[j] = true;
                match_idx = j;
                break;
            }
        }
        
        if (found) {
            log_file << "  √ 真实[" << i << "]: " << transaction_to_string(a.outputs[i]) << endl;
            log_file << "    匹配算法[" << match_idx << "]: " << transaction_to_string(b.outputs[match_idx]) << endl;
        } else {
            log_file << "  × 真实[" << i << "]: " << transaction_to_string(a.outputs[i]) << " (未匹配)" << endl;
            
            // 输出所有未匹配的算法输出交易
            for (size_t j = 0; j < b.outputs.size(); j++) {
                if (!b_matched[j]) {
                    log_file << "    候选算法[" << j << "]: " << transaction_to_string(b.outputs[j]) << endl;
                }
            }
            
            all_outputs_match = false;
        }
    }
    
    // 检查是否有未匹配的算法输出交易
    for (size_t j = 0; j < b.outputs.size(); j++) {
        if (!b_matched[j]) {
            log_file << "  × 算法[" << j << "]: " << transaction_to_string(b.outputs[j]) << " (多余)" << endl;
            all_outputs_match = false;
        }
    }
    
    if (all_outputs_match) {
        log_file << "所有输出交易匹配成功!" << endl;
    } else {
        log_file << "存在不匹配的输出交易!" << endl;
    }
    
    return all_outputs_match && input_match;
}

// 计算准确率
double calculate_accuracy(const vector<match_result>& ground_truth, 
                         const vector<match_result>& demixing_results,
                         ofstream& log_file) {
    if (ground_truth.empty()) {
        log_file << "警告: 真实匹配数据为空!" << endl;
        return 0.0;
    }
    
    int correct_matches = 0;
    log_file << "详细匹配比对结果:" << endl;
    log_file << "=======================================" << endl;
    
    // 对于每个真实匹配，检查是否在去混币结果中找到
    for (size_t i = 0; i < ground_truth.size(); i++) {
        log_file << "真实匹配 #" << i << ":" << endl;
        
        bool found = false;
        size_t match_idx = 0;
        
        for (size_t j = 0; j < demixing_results.size(); j++) {
            log_file << "比对算法匹配 #" << j << ":" << endl;
            
            if (compare_match_results(ground_truth[i], demixing_results[j], log_file)) {
                found = true;
                match_idx = j;
                break;
            }
            log_file << "--------------------------------------" << endl;
        }
        
        if (found) {
            log_file << "✓ 真实匹配 #" << i << " 与算法匹配 #" << match_idx << " 匹配成功!" << endl;
            correct_matches++;
        } else {
            log_file << "✗ 真实匹配 #" << i << " 未找到匹配!" << endl;
        }
        
        log_file << "=======================================" << endl;
    }
    
    double accuracy = static_cast<double>(correct_matches) / ground_truth.size() * 100.0;
    log_file << "匹配成功: " << correct_matches << "/" << ground_truth.size() << endl;
    log_file << "准确率: " << fixed << setprecision(2) << accuracy << "%" << endl;
    
    return accuracy;
}

// 打印美化的分隔线
void print_separator(int width = 80) {
    cout << string(width, '=') << endl;
}

// 打印美化的标题
void print_title(const string& title, int width = 80) {
    int padding = (width - title.length()) / 2;
    cout << string(padding, '=') << " " << title << " " << string(padding - (title.length() % 2 == 0 ? 0 : 1), '=') << endl;
}

int main() {
    print_title("准确率评估开始", 80);
    
    // 获取环境变量中的时间戳
    char* timestamp_env = getenv("RUN_TIMESTAMP");
    if (timestamp_env != nullptr) {
        Config::initDirectories(timestamp_env);
        cout << "使用时间戳: " << timestamp_env << endl;
    } else {
        // 如果没有环境变量，使用当前时间作为时间戳
        time_t now = time(0);
        struct tm* timeinfo = localtime(&now);
        char buffer[20];
        strftime(buffer, sizeof(buffer), "%Y%m%d_%H%M%S", timeinfo);
        Config::initDirectories(buffer);
        cout << "使用当前时间戳: " << buffer << endl;
    }
    
    cout << endl;
    
    vector<double> accuracies;
    double total_accuracy = 0.0;
    
    for (int i = 0; i < Config::NUMBER_OF_RESULT; i++) {
        string result_num = to_string(i);
        string ground_truth_file = Config::GROUND_TRUTH_DIR + "ground_truth_" + result_num + ".txt";
        string demixing_result_file = Config::OUTPUT_DIR + "demixing_result_" + result_num + ".txt";
        
        vector<match_result> ground_truth, demixing_results;
        
        read_match_results(ground_truth_file, ground_truth);
        read_match_results(demixing_result_file, demixing_results);
        
        // 创建详细日志文件
        string detail_log_file = Config::ACCURACY_DIR + "accuracy_detail_" + result_num + ".log";
        ofstream log_file(detail_log_file);
        
        if (!log_file.is_open()) {
            cerr << "无法创建详细日志文件: " << detail_log_file << endl;
            continue;
        }
        
        log_file << "准确率评估详细日志" << endl;
        log_file << "文件: " << result_num << endl;
        log_file << "真实匹配文件: " << ground_truth_file << endl;
        log_file << "算法匹配文件: " << demixing_result_file << endl;
        log_file << "真实匹配数量: " << ground_truth.size() << endl;
        log_file << "算法匹配数量: " << demixing_results.size() << endl;
        log_file << "=======================================" << endl << endl;
        
        double accuracy = calculate_accuracy(ground_truth, demixing_results, log_file);
        accuracies.push_back(accuracy);
        total_accuracy += accuracy;
        
        log_file.close();
        
        cout << "结果文件 " << i << " 的准确率: " << fixed << setprecision(2) << accuracy << "% (详细日志: " << detail_log_file << ")" << endl;
        
        // 将准确率写入文件
        ofstream acc_file(Config::ACCURACY_DIR + "accuracy_" + result_num + ".txt");
        if (acc_file.is_open()) {
            acc_file << "结果文件: " << i << endl;
            acc_file << "真实匹配数量: " << ground_truth.size() << endl;
            acc_file << "算法匹配数量: " << demixing_results.size() << endl;
            acc_file << "准确率: " << fixed << setprecision(2) << accuracy << "%" << endl;
            acc_file.close();
        }
    }
    
    // 计算平均准确率
    double avg_accuracy = total_accuracy / Config::NUMBER_OF_RESULT;
    
    cout << endl;
    print_separator();
    cout << "平均准确率: " << fixed << setprecision(2) << avg_accuracy << "%" << endl;
    
    // 将总体准确率写入文件
    ofstream summary_file(Config::ACCURACY_DIR + "summary.txt");
    if (summary_file.is_open()) {
        summary_file << "总体评估结果" << endl;
        summary_file << "评估文件数量: " << Config::NUMBER_OF_RESULT << endl;
        summary_file << "平均准确率: " << fixed << setprecision(2) << avg_accuracy << "%" << endl;
        summary_file << endl;
        
        for (int i = 0; i < accuracies.size(); i++) {
            summary_file << "结果文件 " << i << " 的准确率: " << fixed << setprecision(2) << accuracies[i] << "%" << endl;
        }
        
        summary_file.close();
    }
    
    print_title("准确率评估完成", 80);
    
    return 0;
} 