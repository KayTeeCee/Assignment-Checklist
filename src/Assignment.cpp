#include "Assignment.hpp"
#include "Category.hpp"
#include "Course.hpp"

Assignment::Assignment(string name, Category* category, double points, int dueDate[3], int currentDate[3]) {
    this->assignmentName = name;
    this->category = category;
    this->points = points;
    this->dueDate[0] = dueDate[0]; // Year
    this->dueDate[1] = dueDate[1]; // Month
    this->dueDate[2] = dueDate[2]; // Day
    this->isComplete = false;
    this->priority = 0;
    updatePriority(currentDate);
}

int dayTotal(int date[3]) {
    int total = 0;
    //add 365.25 days for each year
    total = int(double(date[0]) * 365.25);
    //add up days in months preceeding current month, accounting for leap years
    for(int month = 1; month < date[1]; month++){
        if(month == 2){
            month += 28;
            //1 extra day for leap year
            if(date[0] % 4 == 0){
                month += 1;
            }
        }
        else if(month == 4 || month == 6 || month == 9 || month == 11){
            month += 30;
        }
        else{
            month += 31;
        }
    }
    total += date[2];
    return total;
}

int Assignment::toNearestLetterGrade(){
    double grade = category->course->currentGrade;
    double *ranges = category->course->letterRange;
    double nearest = ranges[0];
    int prevDiff = 0;
    for(int i = 0; i < 4; i++){
        int diff = grade - ranges[i];
        if(diff > 0){
            return prevDiff;
        }
        prevDiff = diff;
    }
    return 0;
}


void Assignment::updatePriority(int currentDate[3]) {
    int daysToDue = dayTotal(dueDate) - dayTotal(currentDate);
    priority = (100 - daysToDue) * DUE_DATE_MULT;
    priority += ((points * category->value) / 100) * SCORE_MULT;
    priority += (10 - toNearestLetterGrade()) * LETTER_MULT;
}

bool operator< (Assignment& lhs, Assignment& rhs) {
	return lhs.priority < rhs.priority;
}


bool operator== (Assignment& lhs, Assignment& rhs) {
	return lhs.priority == rhs.priority;
}
