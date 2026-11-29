#include "Assignment.hpp"

Assignment::Assignment(string name, Category* category, double points, int dueDate[3]) {
    this->assignmentName = name;
    this->category = category;
    this->points = points;
    this->dueDate[0] = dueDate[0]; // Year
    this->dueDate[1] = dueDate[1]; // Month
    this->dueDate[2] = dueDate[2]; // Day
    this->isComplete = false;
    this->priority = 0;
    updatePriority();
}


void Assignment::updatePriority() {
	//implement later, need to fix broken parts first
}

bool operator< (Assignment& lhs, Assignment& rhs) {
	return lhs.priority < rhs.priority;
}


bool operator== (Assignment& lhs, Assignment& rhs) {
	return lhs.priority == rhs.priority;
}
