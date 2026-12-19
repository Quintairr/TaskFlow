#include <iostream>
#include "Task.h"
#include "TaskManager.h"
#include <limits>

void printTaskDetails(const Task* task) {
	if (task) {
		std::cout << "Task ID: " << task->getId() << '\n';
		std::cout << "Title: " << task->getTitle() << '\n';
		std::cout << "Description: " << task->getDescription() << '\n';
		std::cout << "Due Date: " << task->getDueDate() << '\n';
		switch (task->getPriority()) {
			case Priority::Low:
				std::cout << "Priority: Low" << '\n';
				break;
			case Priority::Medium:
				std::cout << "Priority: Medium" << '\n';
				break;
			case Priority::High:
				std::cout << "Priority: High" << '\n';
				break;
		}
		switch (task->getStatus()) {
			case Status::Pending:
				std::cout << "Status: Pending" << '\n';
				break;
			case Status::InProgress:
				std::cout << "Status: In Progress" << '\n';
				break;
			case Status::Completed:
				std::cout << "Status: Completed" << '\n';
				break;
		}
		std::cout << "------------------------" << '\n';
	} else {
		std::cout << "Task not found." << '\n';
	}
}

void menu() {
	std::cout << "TaskFlow" << '\n';
	std::string s(25, '=');
	std::cout << s << '\n';
	std::cout << "1. Add task" << '\n';
	std::cout << "2. Remove task" << '\n';
	std::cout << "3. Update task status" << '\n';
	std::cout << "4. Show all tasks" << '\n';
	std::cout << "5. Find task by ID" << '\n';
	std::cout << "6. Find tasks by title" << '\n';
	std::cout << "7. Show tasks by status" << '\n';
	std::cout << "8. Show tasks by priority" << '\n';
	std::cout << "Enter a number (1-8): ";
}

Priority priorityOption(int n) {   // конвертирует int в Priority
	switch (n) {
	case 1:
		return Priority::Low;
	case 2:
		return Priority::Medium;
	case 3:
		return Priority::High;
	default:
		std::cout << "Wrong data, try again: ";
		int newN;
		std::cin >> newN;
		return priorityOption(newN);
	}
}
Status statusOption(int n) {
	switch (n) {
	case 1:
		return Status::Pending;
	case 2:
		return Status::InProgress;
	case 3:
		return Status::Completed;
	default:
		std::cout << "Wrong data, try again: ";
		int newN;
		std::cin >> newN;
		return statusOption(newN);
	}
}

void addTaskMenu(TaskManager& manager) {
	std::cout << "Enter title: ";
	std::string title;
	std::getline(std::cin >> std::ws, title);
	std::cout << "Enter description: ";
	std::string description;
	std::getline(std::cin >> std::ws, description);
	std::cout << "Enter due date: ";
	std::string dueDate;
	std::cin >> dueDate;
	std::cout << "Set priority (1-low, 2-medium, 3-high): ";
	int priorityInt;
	std::cin >> priorityInt;
	Priority priority = priorityOption(priorityInt);
	int currTaskId = manager.addTask(title, description, dueDate, priority);
	std::cout << "Created task with id " << currTaskId << '\n';
	std::cout << "Press Enter to return to menu" << '\n';
	std::cout << '\n';
	std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // игнорирование предыдущих символов из буфера до символа пустой строки
	std::cin.get();
}
void removeTaskMenu(TaskManager& manager) {
	std::cout << "Enter id to delete a task: ";
	int id;
	std::cin >> id;
	bool succDeleting = manager.removeTask(id);
	if (succDeleting) {
		std::cout << "Task is deleted successfully" << '\n';
		std::cout << "Press Enter to return to menu" << '\n';
		std::cout << '\n';
		std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // игнорирование предыдущих символов из буфера до символа пустой строки
		std::cin.get();
		return;
	}
	std::cout << "There is no task with that ID" << '\n';
	std::cout << "Press Enter to return to menu" << '\n';
	std::cout << '\n';
	std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // игнорирование предыдущих символов из буфера до символа пустой строки
	std::cin.get();
	return;
}
void updateTaskStatusMenu(TaskManager& manager) {
	std::cout << "Enter id of task to change it status: ";
	int id;
	std::cin >> id;
	std::cout << "Choose new status of task (1 - Pending, 2 - In Progress, 3 - Completed): ";
	int statusInt;
	std::cin >> statusInt;
	auto status = statusOption(statusInt);
	bool sucUpdateStatus = manager.updateTaskStatus(id, status);
	if (sucUpdateStatus) {
		std::cout << "Status is successfully updated" << '\n';
		std::cout << "Press Enter to return to menu" << '\n';
		std::cout << '\n';
		std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // игнорирование предыдущих символов из буфера до символа пустой строки
		std::cin.get();
		return;
	}
	else {
		std::cout << "There is no task with that ID" << '\n';
		std::cout << "Press Enter to return to menu" << '\n';
		std::cout << '\n';
		std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // игнорирование предыдущих символов из буфера до символа пустой строки
		std::cin.get();
		return;
	}
}

int main() {
	TaskManager manager;
	while (true) {
		menu();
		int option;
		std::cin >> option;
		switch (option) {
		case 1:
			addTaskMenu(manager);
			break;
		case 2:
			removeTaskMenu(manager);
			break;
		case 3:
			updateTaskStatusMenu(manager);
			break;
		}
	}

	return 0;
}
