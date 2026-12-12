#include "TaskManager.h"

std::optional<std::chrono::year_month_day> TaskManager::toDate(std::string dateStr) {
     std::istringstream in{dateStr};
     std::chrono::year_month_day parsedDate;
     
     //basically the string should be made like year-month-day
     in >> std::chrono::parse("%F", parsedDate);

     if (!in.fail())
     {
      return parsedDate;
     } else {
      return std::nullopt;
     }
}

std::optional<std::chrono::year_month_day> TaskManager::getDate() {
   std::string year, month, day, raw_date;

    std::cout << "Initializing dueDate: " << std::endl;

    std::cout << "Enter year: ";
    if (!(std::cin >> year)) {
        return std::nullopt;
    }

    std::cout << "Enter month: ";
    if (!(std::cin >> month)) {
        return std::nullopt;
    }

    std::cout << "Enter day: ";
    if (!(std::cin >> day)) {
        return std::nullopt;
    }

    std::cin.ignore(
        std::numeric_limits<std::streamsize>::max(), '\n'
    );

    raw_date = year + "-" + month + "-" + day;

    auto parsedDate = toDate(raw_date);

    if(!parsedDate.has_value()) {
      std::cout << "Unable to parse date" << std::endl;
      return std::nullopt;
    }   

    return parsedDate;
}

bool TaskManager::menu() {
   updateTaskList();

   std::cout << std::endl;
   std::cout << "Task Manager" << std::endl;
   std::cout << "============" << std::endl;
   std::cout << "L - Load Task List" << std::endl;
   std::cout << "V - View Tasks" << std::endl;
   std::cout << "A - Add Task" << std::endl;
   std::cout << "E - Edit Task" << std::endl;   
   std::cout << "X - Exit" << std::endl;

   std::cout << std::endl;

   std::cout << "Enter your choice: ";
   auto input = getInput(1);

   if(!input) {
      return true;
   }

   char choice = static_cast<char>(std::toupper(static_cast<unsigned char>((*input)[0])));

   switch(choice) {
      case 'L': {
         loadTaskList();
         break;
      }
      case 'A': {
         if(addTask(currentTasks)) {
            std::cout << "Task added sucessfully!\n";
         } else {
            std::cout << "Task could not be added.\n";
         }
         break;
      }
      case 'V': {
         viewTasks();
         break;
      }
      case 'E': {
         std::vector<Task>* chosen_list = selectList();
         if(chosen_list != nullptr) {
         editTask(*chosen_list);            
         } 
         break;
      }
      case 'X': {
         return confirmExit();
      }

      default: {
         std::cout << "Invalid input. Please try again!" << std::endl;
         break;
      }

   }

   return !std::cin;
}

bool TaskManager::confirmExit() {
   std::cout << "Ending program." << std::endl;
   return true;
}

bool TaskManager::addTask(std::vector<Task> &list)
{
    std::cout << std::endl;
    auto parsedDueDate = getDate();

    if(!parsedDueDate) {
      return false;
    }

    std::cout << "Enter task name: ";
    auto task_name = getInput();
    if(!task_name) {
      return false;
    }

    std::cout << "Enter the task description: ";
    auto description = getInput();
    if(!description) {
      return false;
    }

    try {
        list.emplace_back(*parsedDueDate, *task_name, *description);
    } catch (const std::invalid_argument &e) {
        std::cout << e.what() << '\n';
        return false;
    }

    return true;
}

void TaskManager::editTask(std::vector<Task> &list)
{
   while (true) {
   
   updateTaskList();

   if(list.empty()) {
      std::cout << "No tasks to edit.\n";
      return;
   }

   std::cout << std::endl;
   printTaskList(list);
   std::cout << "Select your task using numbers 1 to " << list.size() << std::endl;   
   std::cout << "X - Exit\n" << std::endl;

   std::cout << "Enter your choice: ";
   auto input = getInput();

   if(!input)
      return;

   if(input == "X" || input == "x" ) {
      std::cout << "Exiting..." << std::endl;
      return;
   }

   int selection;

   try {
      std::size_t pos;
      selection = std::stoi(input.value(), &pos);

      if(pos != (*input).size()) {
         std::cout << "Invalid input.\n";
         continue;
      }
   } catch (const std::invalid_argument&) {
      std::cout << "Please enter a number.\n";
      continue;
   } catch(const std::out_of_range&) {
      std::cout << "Number is too large.\n";
      continue;
   }

   if(selection <= 0 || static_cast<size_t>(selection) > list.size()) {
      std::cout << "Invalid task number" << std::endl;
      continue;
   }
   // if the input stream has closed and we need to end the program
   if(!editMenu(list.at(selection-1))) {
      return;
   } 
   }
}

bool TaskManager::editMenu(Task &task) {
   while(true) {
   std::cout << "Edit Menu" << std::endl;
   std::cout << "============" << std::endl;
   std::cout << "1 - Change due date" << std::endl;
   std::cout << "2 - Change name" << std::endl;
   std::cout << "3 - Change description" << std::endl;
   std::cout << "4 - Change status" << std::endl;   
   std::cout << "X - Exit" << std::endl;

   auto selection = getInput(1);

   if(!selection) {
      return false;
   }

   switch((*selection)[0]) {
      case '1': {
         auto new_date = getDate();
         if(!new_date) {
            if(!std::cin) {
               return false;               
            }
            break;

         } else {
            if(task.setDueDate(*new_date)) {
               std::cout << "Task due date successfully updated. \n";
            } else {
               std::cout << "Invalid task due date. Try again. \n";
            }
         }
         break;
      }
      case '2': {
         std::cout << "Enter new task name: ";
         auto name = getInput();
         if(!name) {
         return false;
         }
         if(task.setName(*name)) {
            std::cout << "Task name successfully updated.\n";
         } else {
            std::cout << "Invalid task name. Try again. \n";
         }
         break;
      }
      case '3': {
         auto description = getInput();
         if(!description) {
         return false;
         }
         task.setDescription(*description);
         std::cout << "Task description successfully updated.\n";
         break;
      }
      case '4': {
         task.setStatus();
         std::cout << "Task completion status updated.\n";
         break;
      }
      case 'x':
      case 'X': {
         return true;
      }
      default: {
         std::cout << "Invalid selection. Try again.\n";
         break;
      }

   }
   }
};

void TaskManager::viewTasks() {
   //prints all of the task lists
      std::cout << std::endl;
      std::cout << "Current Tasks" << std::endl;
      std::cout << "============" << std::endl;
      printTaskList(currentTasks);

      std::cout << std::endl;
      std::cout << "Completed Tasks" << std::endl;
      std::cout << "============" << std::endl;
      printTaskList(completedTasks);

      std::cout << std::endl;
      std::cout << "Overdue Tasks" << std::endl;
      std::cout << "============" << std::endl;
      printTaskList(overdueTasks);
}

std::vector<Task>* TaskManager::selectList() {
      std::cout << "[1] Current Tasks" << std::endl;
      std::cout << "[2] Completed Tasks" << std::endl;
      std::cout << "[3] Overdue Tasks" << std::endl;

      while(true) {
         std::cout << "Enter your choice (1-3): ";
         auto input = getInput(1);         

         if(!input) {
            return nullptr;
         }          

         switch((*input)[0]) {
            case '1': {
               return &currentTasks;
            }

            case '2': {
               return &completedTasks;
            }

            case '3': {
               return &overdueTasks;
            }

            default: {
               std::cout << "Invalid input. Try again. \n";
               break;
            }

         }
      }
}

void TaskManager::loadTaskList()
{
   std::cout << "Load task list is not implemented yet.\n";
}

void TaskManager::printTaskList(const std::vector<Task> &list) const {
   if (list.empty()) {
        std::cout << "No tasks to display.\n";
        return;
   }

   //header
   printHeader();

   for (std::size_t i = 0; i < list.size(); ++i) {
      std::string number = "[" + std::to_string(i + 1) + "]";

      std::cout << std::left << std::setw(6) << number
               << list.at(i) << '\n';
   }
}

void TaskManager::printHeader() const {
       std::cout << std::left << std::setw(6) << "#" << std::setw(15) << "Date Created" << std::setw(15) << "Date Due" << std::setw(40) << "Description" << std::setw(25) << "Task Name" <<  "Completion Status" << '\n';
}

std::optional<std::string> TaskManager::getInput(const std::optional<size_t> &required_size) {
   while(true) {
   std::string output;

   if(!std::getline(std::cin, output)) {
      std::cout << "Input stream closed. Exiting" << std::endl;
      return std::nullopt;
   }

   if(required_size.has_value() && output.size() != required_size.value()) {
      std::cout << "Invalid input length. Try again." << std::endl;
      continue;
   }

   return output;
}

}

void TaskManager::updateTaskList() {
   redistributeTasks(currentTasks);
   redistributeTasks(overdueTasks);
   redistributeTasks(completedTasks);

}

void TaskManager::redistributeTasks(std::vector<Task> &list) {
   auto it = list.begin();
   while(it != list.end()) {

      std::vector<Task>* destination = nullptr;      

      //determine where this task should potentially be going
      if(it->isCompleted()) {
         destination = &completedTasks;
      }
      else if(it->isOverdue()) {
         destination = &overdueTasks;
      } else {
         destination = &currentTasks;
      }


      //logic to decide whether to transfer task to move on
         if(destination == &list) {
            ++it;
         } else {
            destination->push_back(*it);
            it = list.erase(it);
         }
   }
}