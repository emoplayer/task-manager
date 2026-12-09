#include "TaskManager.h"

#include <algorithm> //algorithm: 提供了各种算法函数，如排序、查找、删除等。这里使用了 find_if 算法来完成和删除满足条件的任务。

int TaskManager::addTask(const std::string& title) {
    Task newTask(nextId, title);
    tasks.push_back(newTask);
    return nextId++;
}

CompleteResult TaskManager::completeTask(int id) {  //有三个状态，所以返回值类型是 CompleteResult 枚举类
    auto it = find_if(
        tasks.begin(),
        tasks.end(),
        [id](const Task& t){
            return t.getId() == id;
        }
    );
    if(it == tasks.end()){
        return CompleteResult::NotFound;
    }
    if(it->isCompleted()){
        return CompleteResult::AlreadyCompleted;
    }
    it->markCompleted();
    return CompleteResult::Success;
}

bool TaskManager::deleteTask(int id) {
    auto it = find_if(
        tasks.begin(), 
        tasks.end(),  
        [id](const Task& t) { 
            return t.getId() == id; 
        }
    );  //find_if: 查找满足条件的元素。lambda表达式: 用于定义一个匿名函数，判断任务ID是否匹配。人话解释：在前两个参数中指定了要操作的范围（tasks.begin() 到 tasks.end()），第三个参数是一个 lambda 表达式，它接受一个 Task 对象 t，并返回一个布尔值，表示该任务是否应该被找到（即其 ID 是否与指定的 id 相同）。find_if 会返回一个指向找到的元素的迭代器 it。
    if(it == tasks.end()){
        return false;
    }
    tasks.erase(it);   //erase: 删除该位置的一个元素。
    return true;
}

const std::vector<Task>& TaskManager::getTasks() const {
    return tasks;
}

std::vector<Task> TaskManager::findTasks(const std::string& keyword) const {
    std::vector<Task> result;
    for(const Task& task : tasks){
        if(task.getTitle().find(keyword) != std::string::npos){  //find: 查找子字符串，返回子字符串的起始位置，如果未找到则返回 std::string::npos。
            result.push_back(task);  
        }
    }
}

void TaskManager::SortById(){
    std::sort(
        tasks.begin(),
        tasks.end(),
        [](const Task& a, const Task& b){
            return a.getId() < b.getId();
        }
);
}

void TaskManager::SortByStatus(){
    std::sort(
        tasks.begin(),
        tasks.end(),
        [](const Task& a, const Task& b){
            if(a.getStatus() != b.getStatus()){
                return a.getStatus() == TaskStatus::Pending;
            }
            return a.getId() < b.getId();
        }
    );
}