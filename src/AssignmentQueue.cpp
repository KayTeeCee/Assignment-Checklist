#include "AssignmentQueue.hpp"
#include <fstream>
#include "Assignment.hpp"
using std::ofstream;
using std::ifstream;

AssignmentQueue::AssignmentQueue() {
    courses = vector<Course*>();
    queue = priority_queue<Assignment*>();
}

void AssignmentQueue::addCourse(const string& inputName)
{
    //dont add duplicate course names
    if(findCourse(inputName) != -1) return;
    courses.push_back(new Course(inputName));
}

bool AssignmentQueue::removeCourse(const string& courseName)
{
    int i = findCourse(courseName);
    while (i != -1){
        Course* del = courses.at(i);
        courses.erase(courses.begin()+i);
        delete del;
        return true;
    }
    return false;
}

int AssignmentQueue::findCourse(string name) {
    int i = 0;
    for (Course* course : courses) {
        if (course->courseName == name) {
            return i;
        }
        i++;
    }
    return -1;
}

vector<Course*>& AssignmentQueue::getCourses() { return courses; }

bool AssignmentQueue::empty() const
{
    if (queue.empty()) {
        return true;
    }
    return false;
}

Assignment* AssignmentQueue::popNext()
{
    Assignment* to_return = queue.top();
    queue.pop();
    return to_return;
}

void AssignmentQueue::setCourseGrade(const string& name, double grade)
{
    int i = findCourse(name);

    if (i != -1) {
        courses[i]->currentGrade = grade;
    }
}

char AssignmentQueue::getCourseLetterGrade(const string& name)
{
     // Find correct course
    for (Course* course : courses) {
        if (course->courseName == name) {

            // Implementation for converting double current grade to letter grade
            // return course.
            return 'A';
        }
    }
    return 'F';
}
     
//assignment related functions
void AssignmentQueue::addAssignment(string inputCourse, string inputCategory, string inputAssignment, double points, int dueYear, int dueMonth, int dueDay)
{
    // Create due date array
    int dateArray[3] = {dueYear, dueMonth, dueDay};

    // Find correct course
    for (Course* course : courses) {
        if (course->courseName == inputCourse) {

            // Find correct category
            for (Category* category : course->categories) {
                if (category->name == inputCategory) {

                    // Add the Assignment to corresponding category within corrsponding course
                    category->assignments.push_back(new Assignment(inputAssignment, category, points, dateArray));
                    break;
                }
            }
        }
    }
}

vector<Assignment*> AssignmentQueue::sortedAssignments() const {
    vector<Assignment*> new_vec;
    while (!queue.empty()) {
        new_vec.push_back(queue.top());
    }
    return new_vec;
}

bool AssignmentQueue::updateAssignment(Assignment*& oldItem, const Assignment*& updatedItem)
{
    // Use similar code from addAssignment (find assignment to edit using name, then update the rest of the values)
    return true;
}
    
void AssignmentQueue::markDone(string courseName, string categoryName, string assignmentName)
{
    // Find correct course
    for (Course* course : courses) {
        if (course->courseName == courseName) {

            // Find correct category
            for (Category* category : course->categories) {
                if (category->name == categoryName) {

                    // Mark assignmentdone
                    for (Assignment* assignment : category->assignments) {
                        assignment->isComplete = true;
                    }
                }
            }
        }
    }
}

//save/load functions
void AssignmentQueue::save()
{
    // Create the file variable for writing using the file stored in "data" repository
    ofstream inData("data/data.json");

    for (Course* course : courses) {
        // save courses
        for (Category* category : course->categories) {
            // save categories
            for (Assignment* assignment : category->assignments) {
                // save assignments
            }
        }
    }

    // Close file when we're done with it
    inData.close();
}

void AssignmentQueue::load()
{
    // Create the file variable for reading using the file stored in "data" repository
    ifstream outData("data/data.json");

    for (Course* course : courses) {
        // process courses
        for (Category* category : course->categories) {
            // process categories
            for (Assignment* assignment : category->assignments) {
                // process assignments
            }
        }
    }

    // Close file when we're done with it
    outData.close();
}
