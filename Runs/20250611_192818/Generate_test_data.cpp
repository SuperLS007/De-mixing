/*
1. Read Chainalysis data and store it in transaction structure
2. Generate random output transaction data per input transaction
3. Sort
4. Create output file
*/

#include <iostream>
#include <string>
#include <fstream>
#include <time.h>
#include <vector>
#include <iomanip>
#include <cmath>
#include <sstream>
#include <cstdlib>
#include <algorithm>  // 添加 algorithm 头文件以使用 std::find
#include "include/config.h"

using namespace std;

// 美化输出相关函数
void print_separator(int width = 80) {
    cout << string(width, '-') << endl;
}

void print_title(const string& title, int width = 80) {
    int padding = (width - title.length()) / 2;
    cout << string(padding, '=') << " " << title << " " << string(padding - (title.length() % 2 == 0 ? 0 : 1), '=') << endl;
}

struct transaction
{
	string type;
	string date;
	string time;
	string address;
	double amount;
	int yyyy, mm, dd, hour, minute;
};

void print_vector(vector<transaction> vec)
{
	cout << "交易数量: " << vec.size() << endl;
	for (int i = 0; i < min(10, (int)vec.size()); i++)  // 只打印前10条，避免输出过多
	{
		cout << vec[i].type << " " << vec[i].address << " " <<
			vec[i].yyyy << "-" << vec[i].mm << "-" << vec[i].dd << " " <<
			vec[i].hour << ":" << vec[i].minute << " " << vec[i].amount << endl;
	}
	if (vec.size() > 10) {
	    cout << "... (共" << vec.size() << "条交易)" << endl;
	}
}

// 1. Read Chainalysis data and store it in transaction structure

char Base58Check(int value)
{
	if (value < 9) return value + 49;
	else if (value < 17) return value + 56;
	else if (value < 22) return value + 57;
	else if (value < 33) return value + 58;
	else if (value < 44) return value + 64;
	else if (value < 58) return value + 65;

	return 47; //NULL
}

int length_of_int(int num)
{
	int count = 0;

	while (num > 0)
	{
		count++;
		num /= 10;
	}

	return count;
}

string generate_address(int num)
{
	string add = "1";
	for (int i = 0; i < 34 - Config::ADDRESS_INDEX - 1; i++) 
		add.push_back(Base58Check(rand() % 58));

	for (int i = 0; i < Config::ADDRESS_INDEX - length_of_int(num); i++)
		add.push_back('0');

	string str = to_string(num);
	if(num != 0)
		add.append(str);

	return add;
}

int string_to_int(string s, int start, int end)
{
	int sum = 0;
	
	for (int i = start; i <= end; i++)
		sum += (s[i] - '0')*pow(10, end-i);
	
	return sum;
}

void read_txt(string Filename, vector<transaction> &vec) //generate single result
{
	ifstream read_txt(Filename);
	if (read_txt.is_open()) {
		cout << "文件读取成功: " << Filename << endl;
	}
	else
	{
		cout << "文件未找到: " << Filename << endl;
		return;
	}

	for (int i = 0; !read_txt.eof(); i++)
	{
		transaction a;

		string s;
		double d;

		read_txt >> s;
		if (read_txt.eof()) break;
		
		a.date = s;
		a.yyyy = string_to_int(s, 0, 3);
		a.mm = string_to_int(s, 5, 6);
		a.dd = string_to_int(s, 8, 9);

		read_txt >> s;
		a.time = s;
		if (s.length() == 4)
		{
			a.hour = string_to_int(s, 0, 0);
			a.minute = string_to_int(s, 2, 3);
		}
		else if (s.length() == 5)
		{
			a.hour = string_to_int(s, 0, 1);
			a.minute = string_to_int(s, 3, 4);
		}
		read_txt >> d;
		a.amount = d;
		
		a.type = "input";
		a.address = generate_address(i);

		vec.push_back(a);
	}
	
	read_txt.close();
}

void read_txt(string Filename, vector<vector<transaction>> &in, int num, int number_of_transaction) //generate multiple result
{
	ifstream read_txt(Filename);
	if (read_txt.is_open()) {
		cout << "文件读取成功: " << Filename << endl;
	}
	else
	{
		cout << "文件未找到: " << Filename << endl;
		return;
	}

	// 读取所有交易到临时向量
	vector<transaction> all_transactions;
	string s;
	double d;
	
	while (!read_txt.eof()) {
	    transaction a;
	    
	    read_txt >> s;
	    if (read_txt.eof()) break;
	    
	    a.date = s;
	    a.yyyy = string_to_int(s, 0, 3);
	    a.mm = string_to_int(s, 5, 6);
	    a.dd = string_to_int(s, 8, 9);
	    
	    read_txt >> s;
	    a.time = s;
	    if (s.length() == 4) {
	        a.hour = string_to_int(s, 0, 0);
	        a.minute = string_to_int(s, 2, 3);
	    } else if (s.length() == 5) {
	        a.hour = string_to_int(s, 0, 1);
	        a.minute = string_to_int(s, 3, 4);
	    }
	    
	    read_txt >> d;
	    a.amount = d;
	    a.type = "input";
	    
	    all_transactions.push_back(a);
	}
	
	read_txt.close();
	
	// 根据配置决定如何选择交易
	for (int number_of_result = 0; number_of_result < num; number_of_result++) {
	    vector<transaction> vec;
	    vector<int> selected_indices;
	    
	    // 如果启用随机选择
	    if (Config::RANDOM_SELECTION == 1) {
	        // 随机选择不重复的交易
	        while (selected_indices.size() < number_of_transaction && selected_indices.size() < all_transactions.size()) {
	            int idx = rand() % all_transactions.size();
	            if (find(selected_indices.begin(), selected_indices.end(), idx) == selected_indices.end()) {
	                selected_indices.push_back(idx);
	                transaction a = all_transactions[idx];
	                a.address = generate_address(selected_indices.size() - 1);
	                vec.push_back(a);
	            }
	        }
	    } else {
	        // 顺序选择前N个交易
	        for (int i = 0; i < number_of_transaction && i < all_transactions.size(); i++) {
	            transaction a = all_transactions[i];
	            a.address = generate_address(i);
	            vec.push_back(a);
	        }
	    }
	    
	    in.push_back(vec);
	}
}

 // 2. Generate random output transaction data per input transaction

void set_time(transaction input, int delay, transaction &output)
{
	int month[12] = { 31,28,31,30,31,30,31,31,30,31,30,31 };

	output.minute = (input.minute + delay) % 60;
	output.hour = (input.hour + (input.minute + delay) / 60) % 24;
	
	output.dd = input.dd + (input.hour + (input.minute + delay) / 60) / 24;

	output.mm = input.mm;
	output.yyyy = input.yyyy;
}

double rounding(double value, int num)
{
	unsigned long long a = value*pow(10, num);

	return a/ pow(10, num);
}

// 存储输入交易和对应的输出交易，用于生成真相数据
struct ground_truth_data {
    transaction input;
    vector<transaction> outputs;
};

vector<ground_truth_data> truth_data;

void generate_output(vector<transaction> vec, vector<transaction> &out)
{
	truth_data.clear();
	
	for (int i = 0; i < vec.size(); i++)
	{
		int number_of_withdraw = (rand() % Config::HELIX_MAXIMUM_WITHDRAW) + 1;
		double balance = rounding((vec[i].amount * (100 - Config::HELIX_FEE) / 100), 8);
		
		ground_truth_data current_truth;
		current_truth.input = vec[i];

		for (int j = 0; j < number_of_withdraw; j++)
		{
			transaction make_out;

			make_out.type = "output";

			//set amount
			if (j == number_of_withdraw - 1) 
				make_out.amount = balance;
			else
			{
				make_out.amount = rounding((balance * (rand() % 50 + 1) / 100), 8);

				//set balance
				balance -= make_out.amount;
			}

			//set date & time
			set_time(vec[i], rand() % Config::HELIX_MAXIMUM_DELAY, make_out);
			
			//set address & index
			make_out.address = generate_address(i);

			out.push_back(make_out);
			current_truth.outputs.push_back(make_out);
		}
		
		truth_data.push_back(current_truth);
	}

	cout << "生成了 " << out.size() << " 条输出交易" << endl;
}

 // 3. Sort

void transaction_copy(transaction &input, transaction output)
{
	input.type = output.type;
	input.date = output.date;
	input.time = output.time;
	input.address = output.address;
	input.amount = output.amount;
	input.yyyy = output.yyyy;
	input.mm = output.mm;
	input.dd = output.dd;
	input.hour = output.hour;
	input.minute = output.minute;
}

void swap(int i, int j, vector<transaction> &out)
{
	transaction temp;

	transaction_copy(temp, out[i]);
	transaction_copy(out[i], out[j]);
	transaction_copy(out[j], temp);
}

bool compare_transaction(transaction a, transaction b) //true if a> b after time comparison. (a大于b)
{
	if (a.yyyy > b.yyyy) return true;
	else if(a.yyyy == b.yyyy)
		if(a.mm > b.mm) return true;
		else if (a.mm == b.mm)
			if (a.dd > b.dd) return true;
			else if (a.dd == b.dd)
				if (a.hour > b.hour) return true;
				else if (a.hour == b.hour)
					if (a.minute > b.minute) return true;

	return false;
}

void sort_result(vector<transaction> vec, vector<transaction> &out)
{
	for (int i = 0; i < vec.size(); i++)
		out.push_back(vec[i]);

	for (int i = 0; i < out.size(); i++)
	{
		int min_index = i;

		for (int j = i+1; j < out.size(); j++)
		{
			if (compare_transaction(out[min_index], out[j]))
				min_index = j;		
		}

		if (i != min_index)
			swap(i, min_index, out);
	}
}

 // 4. Create output file

void write_fuction(string filename, vector<transaction> vec)
{
	ofstream out(filename);
	if (out.is_open())
	{
		for (int i = 0; i < vec.size(); i++)
		{
			out << vec[i].type << " " << vec[i].address << " " <<
				vec[i].yyyy << " " << vec[i].mm << " " << vec[i].dd << " " <<
				vec[i].hour << " " << vec[i].minute << " " << std::setprecision(10)<< vec[i].amount << endl;
		}
	}
	out.close();
}

void write_fuction2(string filename, vector<transaction> vec)
{
	ofstream out(filename);
	if (out.is_open())
	{
		for (int i = 0; i < vec.size(); i++)
		{
			out << vec[i].type << " " << vec[i].address << " " <<
				vec[i].yyyy << "-" << vec[i].mm << "-" << vec[i].dd << " " <<
				vec[i].hour << ":" << vec[i].minute << " " << vec[i].amount << endl;
		}
	}
	out.close();
}

// 写入真相数据
void write_ground_truth(string filename)
{
	ofstream out(filename);
	if (out.is_open())
	{
		for (const auto& truth : truth_data)
		{
			// 写入输入交易
			out << truth.input.type << " " << truth.input.address << " " <<
				truth.input.yyyy << "-" << truth.input.mm << "-" << truth.input.dd << " " <<
				truth.input.hour << ":" << truth.input.minute << " " << truth.input.amount << endl;
			
			// 写入对应的输出交易
			for (const auto& output : truth.outputs)
			{
				out << output.type << " " << output.address << " " <<
					output.yyyy << "-" << output.mm << "-" << output.dd << " " <<
					output.hour << ":" << output.minute << " " << output.amount << endl;
			}
			
			// 空行分隔不同的匹配
			out << endl;
		}
	}
	out.close();
}

void write_input_txt(vector<transaction> vec)
{
	write_fuction("input.txt", vec);
	write_fuction2("input_view.txt", vec);
}

void write_output_txt(vector<transaction> vec)
{
	write_fuction("output.txt", vec);
	write_fuction2("output_view.txt", vec);
}

void write_result_txt(vector<transaction> vec)
{
	write_fuction("result.txt", vec);
	write_fuction2("result_view.txt", vec);
}

void write_result_txt(vector<transaction> vec, char num) //generate multiple result
{
	string filename = Config::RESULTS_DIR + "result_";
	
	filename.push_back(num);
	
	write_fuction(filename + ".txt", vec);
}

int main()
{
	srand(time(NULL));

	print_title("生成测试数据开始", 80);
	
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
	
	clock_t begin = clock();
	vector<transaction> vec;
	
	vector<vector<transaction>> in;
	int number_of_result = Config::NUMBER_OF_RESULT;
	int number_of_transaction = Config::NUMBER_OF_TRANSACTION;

	cout << "配置信息:" << endl;
	cout << "- 结果文件数量: " << number_of_result << endl;
	cout << "- 每个文件的交易数量: " << number_of_transaction << endl;
	cout << "- 随机选择: " << (Config::RANDOM_SELECTION ? "是" : "否") << endl;
	cout << "- 输入数据文件: " << Config::DATA_DIR + Config::INPUT_DATA_FILE << endl;
	print_separator();

	read_txt(Config::DATA_DIR + Config::INPUT_DATA_FILE, in, number_of_result, number_of_transaction);
	
	for (int i = 0; i < number_of_result; i++)
	{
		cout << "生成结果文件 " << i << "..." << endl;
		
		vector<transaction> out;
		generate_output(in[i], out);
		
		// 保存真相数据
		string truth_filename = Config::GROUND_TRUTH_DIR + "ground_truth_" + to_string(i) + ".txt";
		write_ground_truth(truth_filename);
		
		sort_result(in[i], out);
		write_result_txt(out, i + '0');
		
		cout << "结果文件 " << i << " 生成完成" << endl;
		print_separator();
	}

	double time_spent = (double)(clock() - begin) / CLOCKS_PER_SEC;
	cout << "总耗时: " << fixed << setprecision(2) << time_spent << " 秒" << endl;
	
	print_title("生成测试数据完成", 80);
	
	return 0;
}
