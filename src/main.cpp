#include <iostream>  //iostream: 提供了输入输出流类，如 cin、cout 等，用于处理标准输入输出。这里使用了 cout 来打印信息到控制台，使用了 cin 来读取用户输入。
#include <string>  //string: 提供了字符串类 string，用于处理文本数据。这里使用了 string 类来存储任务标题和用户输入的命令。
#include <vector>  //vector: 提供了动态数组类 vector，用于存储任务列表。这里使用了 vector<Task> 来存储所有的任务。
#include <sstream>  //sstream: 提供了字符串流类，用于将字符串作为输入流进行处理。这里使用了 istringstream 类来解析用户输入的命令和参数。
#include <cctype>  //cctype: 提供了字符处理函数，如 isspace、isdigit 等。这里使用了 isspace 函数来判断字符是否为空白字符。
#include <algorithm> //algorithm: 提供了各种算法函数，如排序、查找、删除等。这里使用了 find_if 算法来完成和删除满足条件的任务。 

#include "Task.h" 
#include "TaskManager.h"

using namespace std;

// struct Task{
//     int id;
//     string title;
//     bool completed;
// };

string trim(const string& text){ //const string& text: 传递字符串的引用，避免复制，提高效率。const: 表示该引用指向的字符串在函数内部不会被修改。&: 引用符号，表示传递的是字符串的引用，而不是副本。
    size_t first = 0;
    while(first < text.size() && isspace(static_cast<unsigned char>(text[first])) != 0){   //isspace: 判断是否是空白字符，是就返回非0，不是就返回0。static_cast：C++ 中的显式类型转换。unsigned char：无符号字符类型，数值范围通常是 0～255。
        first++;
    }

    if(first == text.size()){
        return "";
    }

    size_t last = text.size() - 1;
    while(last > first && isspace(static_cast<unsigned char>(text[last])) != 0){
        last--;
    }

    return text.substr(first, last - first + 1);  //substr: 返回从指定位置开始的子字符串。第一个参数是起始下标，第二个参数是子字符串的长度。
}

bool hasExtraArgument(istringstream& input) {
    string extra;
    return static_cast<bool>(input >> extra);  //尝试从输入流中读取一个额外的字符串，如果成功读取到，则说明有额外的参数，返回 true；否则返回 false。
}

void printMenu(){
    cout << "---------Task Manager----------" << endl;
    cout << "1.Add Task" << endl;
    cout << "2.View Tasks" << endl;
    cout << "3.Complete Task" << endl;
    cout << "4.Delete Task" << endl;
    cout << "5.Seach Task" << endl;
    cout << "6.Sort by Id" << endl;
    cout << "7.Sort by Status" << endl;
    cout << "8.help" << endl;
    cout << "9.Exit" << endl;
    cout << "-------------------------------" << endl;
}

void viewTasks(const vector<Task>& tasks){
    if(tasks.empty()){
        cout << "当前没有任务" << endl;
        return;
    }

    for(const Task& task : tasks){
        cout << "Id:" << task.getId() << ", Title: " << task.getTitle() << ", Completed: " << (task.isCompleted() ? "[x] " : "[ ] ") << '\n';
    }
}

int main(){
    TaskManager taskManager;

    printMenu();

    while(true){
        cout << "\n>" << flush;

        string line;
        if(!getline(cin,line)){
            cout << "检测到输入结束，程序退出" << endl;
            break;
        }

        istringstream input(line);  //istringstream: 输入字符串流类，用于将字符串作为输入流进行处理。它允许我们像处理标准输入流一样处理字符串。
        string command;
        if(! (input >> command)){  //尝试从输入流中读取一个命令，如果读取失败，则说明没有输入命令，继续下一次循环。
            continue;
        }

        if(command == "1"){
            if(hasExtraArgument(input)){
                cout << "错误的命令，添加任务不需要额外参数" << endl;
                continue;
            }

            string title;
            cout << "请输入任务标题: ";
            if(!getline(cin, title)){
                cout << "检测到输入结束，程序退出" << endl;
                break;
            }
            title = trim(title);
            if(title.empty()){
                cout << "任务标题不能为空" << endl;
                continue;
            }

            int newId = taskManager.addTask(title);
            
            cout << "任务已添加: Id: " << newId << ", Title: " << title << endl;
        } else if(command == "2"){
            if(hasExtraArgument(input)){
                cout << "错误的命令，查看任务不需要额外参数" << endl;
                continue;
            }

            viewTasks(taskManager.getTasks());
        } else if(command == "3"){
            int id;
            if(!(input >> id) || id <= 0 || hasExtraArgument(input)){
                cout << "错误的命令，完成任务需要一个有效的任务ID" << endl;
                continue;
            }

            CompleteResult result = taskManager.completeTask(id);
            if(result == CompleteResult::NotFound){
                cout << "任务 " << id << " 不存在" << endl;
            }else if(result == CompleteResult::AlreadyCompleted){
                cout << "任务 " << id << " 已经完成" << endl;
            }else if(result == CompleteResult::Success){
                cout << "任务 " << id << " 已标记为完成" << endl;
            }
        } else if(command == "4"){
            int id;
            if(!(input >> id) || id <= 0 || hasExtraArgument(input)){
                cout << "错误的命令，删除任务需要一个有效的任务ID" << endl;
                continue;
            }
            bool deleted = taskManager.deleteTask(id);

            if(deleted){
                cout << "任务 " << id << " 已删除" << endl;
            }else{
                cout << "任务 " << id << " 不存在" << endl;
            }
        } else if(command == "5"){
            string keyword;
            if(!(input >> keyword) || hasExtraArgument(input)){
                cout << "错误的命令，搜索任务需要一个关键字" << endl;
                continue;
            }

            vector<Task> foundTasks = taskManager.findTasks(keyword);
            if(foundTasks.empty()){
                cout << "没有找到包含关键字 '" << keyword << "' 的任务" << endl;
            }else{
                cout << "找到以下任务:" << endl;
                viewTasks(foundTasks);
            }
            
        } else if(command == "6"){
            if(hasExtraArgument(input)){
                cout << "错误的命令，按ID排序不需要额外参数" << endl;
                continue;
            }
            taskManager.sortById();
            cout << "任务已按ID排序" << endl;
            viewTasks(taskManager.getTasks());
        } else if(command == "7"){
            if(hasExtraArgument(input)){
                cout << "错误的命令，按状态排序不需要额外参数" << endl;
                continue;
            }
            taskManager.sortByStatus();
            cout << "任务已按状态排序" << endl;
            viewTasks(taskManager.getTasks());
        } else if(command == "8"){
            if(hasExtraArgument(input)){
                cout << "错误的命令，帮助不需要额外参数" << endl;
                continue;
            }

            printMenu();
        } else if(command == "9"){
            if(hasExtraArgument(input)){
                cout << "错误的命令，退出不需要额外参数" << endl;
                continue;
            }

            cout << "程序退出" << endl;
            break;
        } else{
            cout << "无效的命令，请输入 1, 2, 3, 4, 5 或 6" << endl;
        }
    }
}