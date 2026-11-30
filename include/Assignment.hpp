#ifndef ASSIGNMENT
#define ASSIGNMENT

#include <iostream>

#define DUE_DATE_MULT 10
#define SCORE_MULT 5
#define LETTER_MULT 5

struct Category;

using std::string;

struct Assignment {
	string assignmentName;	// <- Name of this assignment
	Category *category;	// <- Category it is contained in
    double points; 
    int dueDate[3];	// <- Stored as (year, month, day)

	int priority;	// <- Calculated based on other values
    bool isComplete;

	// Constructor
    Assignment(string name, Category *category, double points, int dueDate[3], int currentDate[3]);

    int toNearestLetterGrade();
	// Calculate priority based on due date, course grade, and assignment value, using custom equation
    void updatePriority(int currentDate[3]);

    

    // Overload assignment operators to use priority value for priority queue
    friend bool operator< (Assignment& lhs, Assignment& rhs);
    friend bool operator== (Assignment& lhs, Assignment& rhs);
};
#endif
