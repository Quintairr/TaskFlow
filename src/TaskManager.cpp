#include "TaskManager.h"

#include <cctype>
#include <algorithm>


TaskManager::TaskManager() : nextId(1) {}

int TaskManager::addTask(const std::string& title, const std::string& description,
	const std::string& dueDate, const Priority priority)
{
	int id = nextId++;
	tasks.emplace(id, Task(id, title, description, dueDate, priority));
	return id;
}

bool TaskManager::removeTask(int id) {
	auto it = tasks.find(id);
	if (it != tasks.end()) {
		tasks.erase(it);
		return true;
	}
	return false;
}

const Task* TaskManager::findTaskById(int id) const {
	auto it = tasks.find(id);
	if (it != tasks.end()) {
		return &it->second;
	}
	return nullptr;
}

std::vector<const Task*> TaskManager::findTasksByTitle(const std::string& title) const {
	std::vector<const Task*> tempTasks;
	std::string tempTitle = title;
	std::transform(tempTitle.begin(), tempTitle.end(), tempTitle.begin(), [](unsigned char c) { return std::tolower(c); });
	for (const auto& pair : tasks) {
		std::string lowTitle = pair.second.getTitle();
		std::transform(lowTitle.begin(), lowTitle.end(), lowTitle.begin(), [](unsigned char c) { return std::tolower(c); });
		if (lowTitle.find(tempTitle) != std::string::npos) {
			tempTasks.push_back(&pair.second);
		}
	}
	return tempTasks;
}

std::vector<const Task*> TaskManager::getTasksByStatus(Status status) const {
	std::vector<const Task*> result;
	for (auto& pair : tasks) {
		if (pair.second.getStatus() == status) {
			result.push_back(&pair.second);
		}
	}
	return result;
}

std::vector<const Task*> TaskManager::getTasksByPriority(Priority priority) const {
	std::vector<const Task*> result;
	for (auto& pair : tasks) {
		if (pair.second.getPriority() == priority) {
			result.push_back(&pair.second);
		}
	}
	return result;
}

std::vector<const Task*> TaskManager::getAllTasks() const {
	std::vector<const Task*> result;
	for (auto& pair : tasks) {
		result.push_back(&pair.second);
	}
	std::sort(result.begin(), result.end(), [](const Task* a, const Task* b) {
		return a->getId() < b->getId();
		});
	return result;

}

bool TaskManager::updateTaskStatus(int id, Status status) {
	auto it = tasks.find(id);
	if (it != tasks.end()) {
		it->second.setStatus(status);
		return true;
	}
	return false;
}

void TaskManager::getTasksFromStorage(FileStorage storage) {
	std::vector<Task> storageTasks = storage.loadTasks();
	int maxId = 0;
	for (Task task : storageTasks) {
		tasks.emplace(task.getId(), task);
		maxId = std::max(maxId, task.getId());
	}
	nextId = ++maxId;
}

bool TaskManager::setTasksToStorage(FileStorage storage) {
	bool result = storage.saveTasks(TaskManager::getAllTasks());
	return result;
}
