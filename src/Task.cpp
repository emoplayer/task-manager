#include "Task.h"

Task::Task(int id, const std::string& title) : id(id), title(title), status(TaskStatus::Pending) {}

int Task::getId() const {
    return id;
}

std::string Task::getTitle() const {
    return title;
}

TaskStatus Task::getStatus() const {
    return status;
}

bool Task::isCompleted() const {
    return status == TaskStatus::Completed;
}

void Task::markCompleted() {
    status = TaskStatus::Completed;
}