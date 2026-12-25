#pragma once

#include <vector>
#include "Task.h"

class FileStorage {
private:

public:
	bool saveTasks(const std::vector<const Task*>& tasks) const;
	std::vector<Task> loadTasks();
};