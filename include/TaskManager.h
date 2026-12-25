#pragma once
#include "Task.h"
#include "FileStorage.h"
#include <vector>
#include <unordered_map>
#include <string>

class TaskManager {
private:
	std::unordered_map<int, Task> tasks;
	int nextId;
public:
	TaskManager();

	int addTask(const std::string& title, const std::string& description,
		const std::string& dueDate, const Priority priority);

	bool removeTask(int id);

	const Task* findTaskById(int id) const;

	std::vector<const Task*> findTasksByTitle(const std::string& title) const;

	std::vector<const Task*> getTasksByStatus(Status status) const;

	std::vector<const Task*> getTasksByPriority(Priority priority) const;

	std::vector<const Task*> getAllTasks() const;

	bool updateTaskStatus(int id, Status status);

	void getTasksFromStorage(FileStorage storage);

	bool setTasksToStorage(FileStorage storage);
};