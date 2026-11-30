#include "AssignmentQueue.hpp"
#include "Assignment.hpp"

#include <algorithm>
#include <chrono>

#include <fstream>
#include "json.hpp"

using std::ofstream;
using std::ifstream;
using nlohmann::json;
using std::cout;
using std::endl;
using std::cin;

AssignmentQueue::AssignmentQueue() {
    courses = vector<Course*>();
    queue = priority_queue<Assignment*>();
    auto now = std::chrono::zoned_time{std::chrono::current_zone(), std::chrono::system_clock::now()};
    auto today = std::chrono::year_month_day{std::chrono::floor<std::chrono::days>(now.get_local_time())};
    int date[3] = {0,0,0};
    currentDate[0] = static_cast<int>(today.year());
    currentDate[1] = static_cast<unsigned>(today.month());
    currentDate[2] = static_cast<unsigned>(today.day());
}

void AssignmentQueue::addCourse(const string& inputName)
{
    //dont add duplicate course names
    if (findCourse(inputName) != -1) return;
    Course* course = new Course(inputName);
    course->categories.push_back(new Category("default", course, 100.0));
    courses.push_back(course);
}

//delete a course, and all of its categories and assignments from memory
bool AssignmentQueue::removeCourse(const string& courseName)
{
    int i = findCourse(courseName);

    if (i == -1) {return false;}

    Course* course = courses[i];

    while (!course->categories.empty()) {
        removeCategory(courseName, course->categories.back()->name);
    }

    // Delete course from vector
    courses.erase(courses.begin() + i);
    // Delete course pointer
    delete course;

    return true;
}

void AssignmentQueue::removeCategory(Course* course, const string &categoryName){
    vector<Assignment*> pList;
    int categoryIndex = course->findCategory(categoryName);
    Category* category = course->categories.at(categoryIndex);
    
    //take all assignments off the queue, store in a list
    while(!queue.empty()){
        pList.push_back(popNext());
    }

    //remove items with matching category
    // for(int i = 0; i < pList.size(); i++){
    //     if(pList.at(i)->category == )
    // }

    //put remaining assignments back on queue
    while(!pList.empty()){
        queue.push(pList.at(0));
        pList.erase(pList.begin());
    }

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

bool AssignmentQueue::removeCategory(string courseName, string categoryName) {
    for (Course* course : courses) {
        if (course->courseName == courseName) {

            for (size_t x = 0; x < course->categories.size(); x++){
                Category* category = course->categories[x];
                if (category->name == categoryName) {

                    while (!category->assignments.empty()){
                        Assignment* toDelete= category->assignments.back();

                        // Delete assignment
                        removeAssignment(courseName, categoryName, toDelete->assignmentName);
                    }
                    // Delete category from vector
                    course->categories.erase(course->categories.begin() + x);
                    // Delete category pointer
                    delete category;
                    return true;
                }
            }
        }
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
    int dateArray[3] = { dueYear, dueMonth, dueDay };

    // Find correct course
    for (Course* course : courses) {
        if (course->courseName == inputCourse) {

            // Find correct category
            for (Category* category : course->categories) {
                if (category->name == inputCategory) {
                    Assignment* newAssign = new Assignment(inputAssignment, category, points, dateArray, currentDate);
                    category->assignments.push_back(newAssign);
                    queue.push(newAssign);
                    return;
                }
            }
        }
    }
}

vector<Assignment*> AssignmentQueue::sortedAssignments() const {
    vector<Assignment*> activeList;
    for (const Course* course : courses) {
        for (const Category* category : course->categories) {
            for (Assignment* assignment : category->assignments) {
                if (!assignment->isComplete) {
                    activeList.push_back(assignment);
                }
            }
        }
    }

    std::sort(activeList.begin(), activeList.end(), [](Assignment* a, Assignment* b) {
        return a->priority > b->priority; // Highest priority first
    });

    return activeList;
}

bool AssignmentQueue::updateAssignment(Assignment*& oldItem, const Assignment*& updatedItem)
{
    if (oldItem == nullptr) return false;
    oldItem->updatePriority(currentDate);

    // Rebuild queue so priority order updates
    priority_queue<Assignment*> newQueue;
    while (!queue.empty()) {
        newQueue.push(queue.top());
        queue.pop();
    }
    queue = newQueue;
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
                        if (assignment->assignmentName == assignmentName) {
                            assignment->isComplete = true;
                            return;
                        }
                    }
                }
            }
        }
    }
}

bool AssignmentQueue::removeAssignment(const string& courseName, const string& categoryName, const string& assignmentName)
{
    for (Course* course : courses) {
        if (course->courseName == courseName) {
            for (Category* category : course->categories) {
                if (category->name == categoryName) {
                    for (size_t i = 0; i < category->assignments.size(); i++) {
                        if (category->assignments[i]->assignmentName == assignmentName) {
                            Assignment* toDelete = category->assignments[i];
                            category->assignments.erase(category->assignments.begin() + i);
                            
                            // Rebuild priority_queue without the deleted pointer
                            priority_queue<Assignment*> newQueue;
                            while (!queue.empty()) {
                                Assignment* top = queue.top();
                                queue.pop();
                                if (top != toDelete) {
                                    newQueue.push(top);
                                }
                            }
                            queue = newQueue;

                            delete toDelete;
                            return true;
                        }
                    }
                }
            }
        }
    }
    return false;
}

// save function
void AssignmentQueue::save()
{
    // Create json object
    json j;

    for (Course* course : courses) {
        j["Courses"][course->courseName]["Grade"] = course->currentGrade;
        j["Courses"][course->courseName]["Letter Ranges"][0] = course->letterRange[0];
        j["Courses"][course->courseName]["Letter Ranges"][1] = course->letterRange[1];
        j["Courses"][course->courseName]["Letter Ranges"][2] = course->letterRange[2];
        j["Courses"][course->courseName]["Letter Ranges"][3] = course->letterRange[3];

        for (Category* category : course->categories) {
            j["Courses"][course->courseName]["Categories"][category->name]["Category Value"] = category->value;

            for (Assignment* assignment : category->assignments) {
                j["Courses"][course->courseName]["Categories"][category->name]["Assignments"][assignment->assignmentName]["Point Value"] = assignment->points; // points

                j["Courses"][course->courseName]["Categories"][category->name]["Assignments"][assignment->assignmentName]["Due Date"][0] = assignment->dueDate[0]; // year
                j["Courses"][course->courseName]["Categories"][category->name]["Assignments"][assignment->assignmentName]["Due Date"][1] = assignment->dueDate[1]; // month
                j["Courses"][course->courseName]["Categories"][category->name]["Assignments"][assignment->assignmentName]["Due Date"][2] = assignment->dueDate[2]; // day

                j["Courses"][course->courseName]["Categories"][category->name]["Assignments"][assignment->assignmentName]["Is Complete?"] = assignment->isComplete; // bool on whether the assignment is complete or not
            }
        }
    }

    // Create the file variable for writing using the file stored in "data" repository
    ofstream inData("data.json");

    if (!inData.is_open()) {
        std::cout << "Failed to save file.\n";
        return;
    }

    // Save json object data to the file
    inData << j.dump(4);

    // Close file when we're done with it
    inData.close();

    cout << "Successfully saved data" << endl;
}
// load function
void AssignmentQueue::load()
{
    // Create the file variable for reading using the file stored in "data" repository
    ifstream outData("data.json");

    if (!outData.is_open()) {
        std::cout << "Failed to load save file.\n";
        return;
    }

    // Create the json object
    json j;

    // Load data from file into the json object
    outData >> j;

    for (auto& courseItem : j["Courses"].items()) {
        string courseName = courseItem.key();
        auto& courseData = courseItem.value();

        // Create and set values for current course
        Course* course = new Course(courseName, courseData["Grade"].get<double>());
        course->letterRange[0] = courseData["Letter Ranges"][0].get<double>();
        course->letterRange[1] = courseData["Letter Ranges"][1].get<double>();
        course->letterRange[2] = courseData["Letter Ranges"][2].get<double>();
        course->letterRange[3] = courseData["Letter Ranges"][3].get<double>();

        for (auto& categoryItem : courseData["Categories"].items()) {
            string categoryName = categoryItem.key();
            auto& categoryData = categoryItem.value();

            // Create and set values for current category
            Category* category = new Category(categoryName, course, categoryData["Category Value"].get<double>());

            for (auto& assignmentItem : categoryData["Assignments"].items()) {
                string assignmentName = assignmentItem.key();
                auto& assignmentData = assignmentItem.value();

                int arr_for_dueDate[3];

                arr_for_dueDate[0] = assignmentData["Due Date"][0].get<int>(); // year
                arr_for_dueDate[1] = assignmentData["Due Date"][1].get<int>(); // month
                arr_for_dueDate[2] = assignmentData["Due Date"][2].get<int>(); // day

                // Create and set values for current assignment
                Assignment* assignment = new Assignment(assignmentName, category, assignmentData["Point Value"].get<int>(), arr_for_dueDate, currentDate);
                assignment->isComplete = assignmentData["Is Complete?"].get<bool>();

                // Add created assignment to assignments vector in corresponding category
                category->assignments.push_back(assignment);
            }
            // Add created category to categories vector in corresponding course
            course->categories.push_back(category);
        }
        // Add created course to vector of courses
        courses.push_back(course);
    }

    // Close file when we're done with it
    outData.close();

    cout << "Successfully loaded save file" << endl;
    cout << "Press Enter to Continue...";
    cin.get();
    cout << endl;
}
// Print json file
void AssignmentQueue::printJSON() {
    // Create the file variable for reading using the file stored in "data" repository
    ifstream outData("data.json");

    if (!outData.is_open()) {
        std::cout << "Failed to read file.\n";
        return;
    }

    // Create the json object
    json j;

    // Load data from file into the json object
    outData >> j;

    cout << "{Courses}" << endl;
    for (auto& courseItem : j["Courses"].items()) {
        string courseName = courseItem.key();
        auto& courseData = courseItem.value();

        cout << courseName << ":" << endl;
        cout << "   " << "Grade = " << courseData["Grade"].get<double>() << endl;
        cout << "   Grade Lower Bounds = A:" << courseData["Letter Ranges"][0].get<double>() << "%, ";
        cout << "B:" << courseData["Letter Ranges"][1].get<double>() << "%, ";
        cout << "C:" << courseData["Letter Ranges"][2].get<double>() << "%, ";
        cout << "D:" << courseData["Letter Ranges"][3].get<double>() << "%" << endl;

        cout << "   {Categories}" << endl;
        for (auto& categoryItem : courseData["Categories"].items()) {
            string categoryName = categoryItem.key();
            auto& categoryData = categoryItem.value();

            cout << "   " << categoryName << ":" << endl;
            cout << "       Percentage of Total Grade = " << categoryData["Category Value"].get<double>() << endl;

            cout << "       {Assignments}" << endl;
            for (auto& assignmentItem : categoryData["Assignments"].items()) {
                string assignmentName = assignmentItem.key();
                auto& assignmentData = assignmentItem.value();

                cout << "       " << assignmentName << ":" << endl;
                cout << "           Points = " << assignmentData["Point Value"].get<int>() << endl;
                cout << "           Due Date = " << assignmentData["Due Date"][2].get<int>() << "/" << assignmentData["Due Date"][1].get<int>() << "/" << assignmentData["Due Date"][0].get<int>() << endl;
                cout << "           Completed? = " << ((assignmentData["Is Complete?"].get<bool>()) ? "true" : "false") << endl;
            }
        }
    }

    // Close file when we're done with it
    outData.close();
    cout << endl;
}