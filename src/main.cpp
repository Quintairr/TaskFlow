#include <iostream>
#include "Task.h"
#include "TaskManager.h"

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


int main() {
	TaskManager manager;
	manager.addTask("Finish project", "Complete the final report for the project", "2023-12-01", Priority::High);
	manager.addTask("Buy groceries", "Milk, eggs, bread, and fruits", "2023-11-15", Priority::Medium);
	manager.addTask("Call plumber", "Fix the leaking sink in the kitchen", "2023-11-20", Priority::Low);


	return 0;
}
