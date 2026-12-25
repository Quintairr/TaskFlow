#include "FileStorage.h"

#include <fstream>
#include <iomanip>
#include <filesystem>


bool FileStorage::saveTasks(const std::vector<const Task*>& tasks) const {
	std::filesystem::path filePath = std::filesystem::path(TASKFLOW_DATA_DIR) / "SavedTasks.txt";
	std::ofstream outFile(filePath);
	for (auto task : tasks) {
		int id = task->getId();
		std::string title = task->getTitle();
		std::string description = task->getDescription();
		std::string dueDate = task->getDueDate();
		Priority priority = task->getPriority();
		Status status = task->getStatus();

		outFile << id << " ";
		outFile << std::quoted(title) << " ";
		outFile << std::quoted(description) << " ";
		outFile << std::quoted(dueDate) << " ";
		outFile << static_cast<int>(priority) << " ";
		outFile << static_cast<int>(status) << '\n';
	}
	if (outFile.is_open() && outFile.good()) {
		return true;
	}
	return false;
}

std::vector<Task> FileStorage::loadTasks() {
	std::filesystem::path filePath = std::filesystem::path(TASKFLOW_DATA_DIR) / "SavedTasks.txt";
	std::vector<Task> tasks;
	std::ifstream inFile(filePath);
	if (inFile.is_open()) {
		int id;
		std::string title;
		std::string description;
		std::string dueDate;
		int priorityVal;
		int statusVal;
		while (inFile >> id >> std::quoted(title) >> std::quoted(description)
			>> std::quoted(dueDate) >> priorityVal >> statusVal)
		{
			if (0 <= priorityVal && priorityVal <= 2 && 0 <= statusVal && statusVal <= 2) {
				Task task(id, title, description, dueDate, static_cast<Priority>(priorityVal), static_cast<Status>(statusVal));
				tasks.push_back(task);
			}
			else {
				continue;
			}
		}
	}
	return tasks;
}