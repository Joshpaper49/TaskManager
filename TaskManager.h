#pragma once
#include "Task.h"
#include <vector>
#include <chrono>
#include <string>
#include <sstream>
#include <iostream>
#include <cctype>
#include <optional>
#include <limits>
#include <stdexcept>
#include <iterator>

class TaskManager {
    private:
    std::vector<Task> currentTasks{};
    std::vector<Task> completedTasks{};
    std::vector<Task> overdueTasks{};

    static std::optional<std::chrono::year_month_day> toDate(std::string dateStr);
    void printTaskList(const std::vector<Task> &list) const;
    void printHeader() const;
    bool editMenu(Task &task);
    void updateTaskList();
    void redistributeTasks(std::vector<Task> &list);

    enum class InputStatus {
        Success,
        InvalidLength,
        StreamFailed
    };

    struct InputResult {
        std::string input;
        InputStatus status;
    };

    static std::optional<std::string> getInput(const std::optional<size_t> &required_size = std::nullopt);    
    static std::optional<std::chrono::year_month_day> getDate();




    public:
    bool menu();
    void viewTasks();
    std::vector<Task>* selectList();    
    void loadTaskList();
    bool addTask(std::vector<Task> &list);
    void editTask(std::vector<Task> &list);
    bool confirmExit();
    

    TaskManager() = default;

    ~TaskManager() = default;
};