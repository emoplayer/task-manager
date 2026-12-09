#pragma once

#include <string>

enum class TaskStatus{
    Pending,
    Completed
};

class Task{
    private:
        int id;
        std::string title;
        TaskStatus status = TaskStatus::Pending;
        
    public:
        Task(int id, const std::string& title);

        int getId() const;

        std::string getTitle() const;

        TaskStatus getStatus() const;
        bool isCompleted() const;

        void markCompleted();
};