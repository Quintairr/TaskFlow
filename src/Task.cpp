#include "Task.h"
#include <string>

Task::Task (int idVal,
	std::string titleVal,
	std::string descriptionVal,
	std::string dueDateVal,
	Priority priorityVal,
	Status statusVal)
	: id(idVal), title(titleVal),
	description(descriptionVal), dueDate(dueDateVal), priority(priorityVal), status(Status::Pending) {}
int Task::getId() const {
	return id;
}
void Task::setTitle(std::string titleVal) {
	title = titleVal;
}
std::string Task::getTitle() const {
	return title;
}
void Task::setDescription(std::string descriptionVal) {
	description = descriptionVal;
}
std::string Task::getDescription() const {
	return description;
}
void Task::setDueDate(std::string dueDateVal) {
	dueDate = dueDateVal;
}
std::string Task::getDueDate() const {
	return dueDate;
}
void Task::setPriority(Priority priorityVal) {
	priority = priorityVal;
}
Priority Task::getPriority() const {
	return priority;
}
void Task::setStatus(Status statusVal) {
	status = statusVal;
}
Status Task::getStatus() const {
	return status;
}