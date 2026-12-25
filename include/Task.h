#pragma once

#include <string>

enum class Priority {
	Low,
	Medium,
	High
};

enum class Status {
	Pending,
	InProgress,
	Completed
};

class Task {
private:
	const int id;
	std::string title;
	std::string description;
	std::string dueDate;
	Priority priority;
	Status status;
public:
	Task(int idVal, 
		std::string titleVal, 
		std::string descriptionVal, 
		std::string dueDateVal, 
		Priority priorityVal,
		Status ststusVal = Status::Pending);

	int getId() const;

	void setTitle(std::string titleVal);
	std::string getTitle() const;

	void setDescription(std::string descriptionVal);
	std::string getDescription() const;

	void setDueDate(std::string dueDateVal);
	std::string getDueDate() const;

	void setPriority(Priority priorityVal);
	Priority getPriority() const;

	void setStatus(Status statusVal);
	Status getStatus() const;
};