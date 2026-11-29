#ifndef CATEGORY
#define CATEGORY

#include "Assignment.hpp"
#include <iostream>
#include <vector>
#include "Course.hpp"

class Course;

using std::string;

struct Category {
    string name;
    double value; // % out of 100.0
    std::vector<Assignment*> assignments; // store all assignments within category
    Course* course;	// <- Course it is contained in

    Category(string inputName, Course* inputCourse, double inputValue) : name(inputName), course(inputCourse), value(inputValue) {
        assignments = std::vector<Assignment*>();
    }
    ~Category(){
        //delete all assignments
        while(!assignments.empty()){
            Assignment* cur = assignments.back();
            assignments.pop_back();
            delete cur;
        }
    }
};
#endif
