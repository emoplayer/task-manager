#pragma once

#include "Task.h"

#include <vector>
#include <string>

enum class CompleteResult {
    Success,
    NotFound,
    AlreadyCompleted
};

class TaskManager {
    private:
        std::vector<Task> tasks;
        int nextId = 1;  // 用于生成唯一的任务ID，初始值为1。

    public:
        int addTask(const std::string& title);

        CompleteResult completeTask(int id);

        bool deleteTask(int id);

        const std::vector<Task>& getTasks() const;  // 返回任务列表的常量引用，避免复制，提高效率。const: 表示返回的引用指向的任务列表在函数外部不会被修改。&: 引用符号，表示返回的是任务列表的引用，而不是副本。
};