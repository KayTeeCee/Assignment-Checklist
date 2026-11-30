#include "UI.hpp"

#include <iostream>
#include <string>
#include <vector>
#include <cctype>

using std::string;
using std::vector;
using std::cin;
using std::cout;
using std::endl;

string getNonEmptyLine(const string& prompt) {
    string line;
    while (true) {
        cout << prompt;
        std::getline(cin, line);
        if (!line.empty()) {
            return line;
        }
        cout << "Input can't be empty.\n";
    }
}

double getNumberInRange(const string& prompt, double low, double high) {
    double val;
    while (true) {
        cout << prompt;
        if (cin >> val && val >= low && val <= high) {
            cin.ignore(1000, '\n');
            return val;
        }
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Enter a number from " << low << " to " << high << ".\n";
    }
}

int getMaxDaysInMonth(int year, int month) {
    if (month == 2) {
        bool isLeap = (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
        return isLeap ? 29 : 28;
    }
    if (month == 4 || month == 6 || month == 9 || month == 11) {
        return 30;
    }
    return 31;
}

Course* UI::chooseCourse() {
    vector<Course*>& courses = queue.getCourses();
    if (courses.empty()) {
        cout << "No courses added yet.\n";
        return nullptr;
    }
    cout << "Courses:\n";
    for (size_t i = 0; i < courses.size(); i++) {
        cout << i + 1 << ". " << courses[i]->courseName << "\n";
    }
    cout << "\n";
    int pick = (int)getNumberInRange("Pick a course: ", 1, courses.size());
    return courses[pick - 1];
}

Category* UI::chooseCategory(Course* c) {
    if (c->categories.empty()) {
        cout << "No categories added yet.\n";
        return nullptr;
    }
    cout << "Categories:\n";
    for (size_t i = 0; i < c->categories.size(); i++) {
        cout << i + 1 << ". " << c->categories[i]->name << "\n";
    }
    cout << "\n";
    int pick = (int)getNumberInRange("Pick a category: ", 1, c->categories.size());
    return c->categories[pick - 1];
}

void UI::viewPriorityList() const {
    vector<Assignment*> list = queue.sortedAssignments();
    if (list.empty()) {
        cout << "Nothing to do.\n";
        return;
    }
    cout << "Priority list:\n";
    int index = 1;
    for (const auto& item : list) {
        cout << index++ << ". " << item->assignmentName << " (" << item->category->course->courseName << ", " << item->category->name << ")\n";
        cout << "   Priority: " << item->priority << "\n";
    }
}

// Menu ∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨
// Run Program
void UI::run() {
    string ans;
    // Ask to print JSON file
    do {
        ans = getNonEmptyLine("Would you like to see data in save file? (y/n): ");
        cout << endl;

        if (ans == "y") { queue.printJSON(); break; }
        else if (ans == "n") { break; }

        cout << "Invalid, please enter 'y' or 'n'.\n";
    } while (ans != "y" && ans != "n");
    // Ask to load JSON file
    do {
        ans = getNonEmptyLine("Would you like to load data from save file? (y/n): ");
        cout << endl;

        if (ans == "y") { queue.load(); break; }
        else if (ans == "n") { break; }

        cout << "Invalid, please enter 'y' or 'n'.\n";
    } while (ans != "y" && ans != "n");

    doMenu();

    // Ask to save file
    do {
        ans = getNonEmptyLine("Would you like to save your data to the save file? (y/n): ");
        cout << endl;

        if (ans == "y") { queue.save(); break; }
        else if (ans == "n") { break; }

        cout << "Invalid, please enter 'y' or 'n'.\n";
    } while (ans != "y" && ans != "n");

    cout << "Quit the Program" << endl;
}
// Show Main Menu
void UI::showMenu() const {
    cout << "-------------------------------\n";
    cout << "1. Course Options\n";
    cout << "2. Assignment Options\n";
    cout << "3. View Priority List\n";
    cout << "0. Quit\n";
    cout << "-------------------------------\n";
}
// Do Main Menu
void UI::doMenu() {
    int choice;
    do {
        showMenu();
        choice = (int)getNumberInRange("Choose an option: ", 0, 3);
        cout << "\n";
        switch (choice) {
        case 1: doCourseOptions(); break;
        case 2: doAssignmentOptions(); break;
        case 3: viewPriorityList(); cout << endl << "Press Enter to Continue..."; cin.get(); break;
        case 0: break;
        }
    } while (choice != 0);
}
// Menu ∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧

// Course ∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨
// Show Course Options
void UI::showCourseOptions() const {
    cout << "-------------------------------\n";
    cout << "1. Add a course\n";
    cout << "2. Delete a course\n";
    cout << "3. Edit a course\n";
    cout << "4. View courses\n";
    cout << "5. Back to Main Menu\n";
    cout << "-------------------------------\n";
}
// Do Course Options
void UI::doCourseOptions() {
    int choice;
    do {
        showCourseOptions();
        choice = (int)getNumberInRange("Choose an option: ", 1, 5);
        cout << "\n";
        switch (choice) {
        case 1: addCourse(); cout << endl << "Press Enter to Continue..."; cin.get(); break;
        case 2: deleteCourse(); cout << endl << "Press Enter to Continue..."; cin.get(); break;
        case 3: editCourse(); cout << endl << "Press Enter to Continue..."; cin.get(); break;
        case 4: viewCourses(); cout << endl << "Press Enter to Continue..."; cin.get(); break;
        case 5: break;
        }
        cout << "\n";
    } while (choice != 5);
}
// Add Course
void UI::addCourse() {
    string name = getNonEmptyLine("Course name: ");
    const vector<Course*>& courses = queue.getCourses();
    // Skip if already exists
    for (const Course* course : courses) {
        if (course->courseName == name) {
            cout << "You already have a course called " << name << ".\n";
            return;
        }
    }
    // Add the course
    queue.addCourse(name);
    cout << "  Added " << name << ".\n";
}
// Delete Course
void UI::deleteCourse() {
    Course* c = chooseCourse();
    if (c == nullptr) return;

    string name = c->courseName;
    queue.removeCourse(name);
    cout << " Deleted " << name << ".\n";
}
// Edit Course
void UI::editCourse() {
    Course* c = chooseCourse();
    if (c == nullptr) return;

    doCourseEditOptions(c);
}
// Course Edit Options ∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨
// Show Course Edit Options
void UI::showCourseEditOptions() const {
    cout << "-------------------------------\n";
    cout << "1. Change this course name\n";
    cout << "2. Change the current grade for this course\n";
    cout << "3. Edit Grade Ranges\n";
    cout << "4. Course Category Options\n";
    cout << "5. Back\n";
    cout << "-------------------------------\n";
}
// Do Course Edit Options
void UI::doCourseEditOptions(Course* c) {
    int choice;
    do {
        showCourseEditOptions();
        choice = (int)getNumberInRange("Choose an option: ", 1, 5);
        cout << "\n";
        switch (choice) {
        case 1: editCourseName(c); cout << endl << "Press Enter to Continue..."; cin.get(); break;
        case 2: editCourseGrade(c); cout << endl << "Press Enter to Continue..."; cin.get(); break;
        case 3: editGradeRange(c); cout << endl << "Press Enter to Continue..."; cin.get(); break;
        case 4: categoryOptions(c); cout << endl << "Press Enter to Continue..."; cin.get(); break;
        case 5: break; // Go back up one menu
        }
        std::cout << "\n";
    } while (choice != 5);
}
// Edit Course name
void UI::editCourseName(Course* c) {
    string new_name = getNonEmptyLine("New course name: ");
    if (new_name == c->courseName) {
        cout << "Course is already named " << new_name << ".\n";
        return;
    }

    const vector<Course*>& courses = queue.getCourses();
    for (const Course* course : courses) {
        if (course->courseName == new_name) {
            cout << "You already have a course called " << new_name << ".\n";
            return;
        }
    }

    c->courseName = new_name;
    cout << "Updated course name to " << new_name << ".\n";
}

// Edit Course Grade
void UI::editCourseGrade(Course* c) {
    c->currentGrade = getNumberInRange("New course grade in percent: ", 0, 100);
}
// Edit Grade Range
void UI::editGradeRange(Course* c) {
    string input = getNonEmptyLine("Letter (A-D): ");
    char letter = (char)std::toupper(input[0]);
    if (input.length() != 1 || letter < 'A' || letter > 'D') {
        cout << " Enter a single letter: A, B, C, or D.\n";
        return;
    }
    double percent = getNumberInRange("New minimum percent: ", 0, 100);
    if (c->setLowerBound(letter, percent))
        cout << " Updated.\n";
    else
        cout << " Not updated, it has to stay between the letters above and below it.\n";
}
// Edit Category
void UI::categoryOptions(Course* c) {
    doCategoryOptions(c);
}
// Category ∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨
// Show Category Options
void UI::showCategoryOptions() const {
    cout << "-------------------------------\n";
    cout << "1. Add a category\n";
    cout << "2. Delete a category\n";
    cout << "3. Edit a category\n";
    cout << "4. View categories\n";
    cout << "5. Back\n";
    cout << "-------------------------------\n";
}
// Do Category Options
void UI::doCategoryOptions(Course* c) {
    int choice;
    do {
        showCategoryOptions();
        choice = (int)getNumberInRange("Choose an option: ", 1, 5);
        cout << "\n";
        switch (choice) {
        case 1: addCategory(c); cout << endl << "Press Enter to Continue..."; cin.get(); break;
        case 2: removeCategory(c); cout << endl << "Press Enter to Continue..."; cin.get(); break;
        case 3: editCategory(c); cout << endl << "Press Enter to Continue..."; cin.get(); break;
        case 4: viewCategories(c); cout << endl << "Press Enter to Continue..."; cin.get(); break;
        case 5: break;
        }
        cout << "\n";
    } while (choice != 5);
}
// Add Category
void UI::addCategory(Course* c) {
    string name = getNonEmptyLine("Category name: ");
    if (c->findCategory(name) != -1) {
        cout << "  This category already exists in " << c->courseName << ".\n";
        return;
    }

    double percent = getNumberInRange("Weight in percent: ", 0, 100);
    c->addOrEditCategory(name, percent);

    double total = 0.0;
    for (const Category* cat : c->categories) {
        total += cat->value;
    }

    // Weight validation
    if (c->verifyCategories()) {
        cout << "  Weights now add up to 100%.\n";
    }
    else if (total > 100.0) {
        cout << "  Category weights exceed 100%.\n";
    }
    else {
        cout << "  Saved. Weights don't add up to 100% yet.\n";
    }
}
// Remove Category
void UI::removeCategory(Course* c) {
    if (c->categories.empty() || (c->categories.size() == 1 && (c->categories[0]->name == "Assignments" || c->categories[0]->name == "default"))) {
        cout << "  No categories to remove.\n";
        return;
    }

    cout << "Categories:\n";
    for (size_t i = 0; i < c->categories.size(); i++) {
        cout << i + 1 << ". " << c->categories[i]->name << " (" << c->categories[i]->value << "%)\n";
    }
    cout << "\n";

    int pick = (int)getNumberInRange("Pick a category to remove: ", 1, c->categories.size());
    string name = c->categories[pick - 1]->name;
    queue.removeCategory(c, name);
    cout << "  Removed " << name << ".\n";
}
// Edit Category
void UI::editCategory(Course* c) {
    if (c->categories.empty() || (c->categories.size() == 1 && (c->categories[0]->name == "Assignments" || c->categories[0]->name == "default"))) {
        cout << "No categories to edit.\n";
        return;
    }

    for (size_t i = 0; i < c->categories.size(); i++) {
        cout << i + 1 << ". " << c->categories[i]->name << " (" << c->categories[i]->value << "%)\n";
    }
    cout << "\n";
    int pick = (int)getNumberInRange("Pick a category to edit: ", 1, c->categories.size());
    Category* cat = c->categories[pick - 1];

    cout << "1. Edit category name\n";
    cout << "2. Edit category weight\n";
    int choice = (int)getNumberInRange("What do you want to change? ", 1, 2);

    if (choice == 1) {
        string newName = getNonEmptyLine("New category name: ");
        if (c->findCategory(newName) != -1) {
            cout << "A category with that name already exists.\n";
            return;
        }
        cat->name = newName;
        cout << "Updated category name.\n";
    }
    else {
        double newPercent = getNumberInRange("New weight in percent: ", 0, 100);
        c->addOrEditCategory(cat->name, newPercent);

        double total = 0.0;
        for (const Category* item : c->categories) {
            total += item->value;
        }
        if (c->verifyCategories()) {
            cout << "Updated. Weights now add up to 100%.\n";
        }
        else if (total > 100.0) {
            cout << "Updated, but category weights exceed 100%.\n";
        }
        else {
            cout << "Updated. Weights don't add up to 100% yet.\n";
        }
    }
}
// View Categories
void UI::viewCategories(Course* c) {
    if (c->categories.empty() || (c->categories.size() == 1 && (c->categories[0]->name == "Assignments" || c->categories[0]->name == "default"))) {
        cout << "No categories added yet.\n";
        return;
    }

    cout << "Categories for " << c->courseName << ":\n";
    double total = 0.0;
    for (size_t i = 0; i < c->categories.size(); i++) {
        cout << i + 1 << ". " << c->categories[i]->name << " (" << c->categories[i]->value << "%)\n";
        total += c->categories[i]->value;
    }
    cout << "Total weight: " << total << "%\n";
}
// Category ∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧
// Course Edit Options ∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧

// View Courses
void UI::viewCourses() const {
    const vector<Course*>& courses = queue.getCourses();
    if (courses.empty()) {
        cout << "No courses yet.\n";
        return;
    }

    bool first = true;
    for (const Course* c : courses) {
        if (!first) cout << "\n";
        first = false;

        cout << c->courseName << " (Current Grade: " << c->currentGrade << "%)\n";
        cout << "   Grade Lower Bounds = ";
        for (int i = 0; i < 4; i++) {
            cout << char('A' + i) << ":" << c->letterRange[i] << "%, ";
        }
        cout << endl;

        if (c->categories.empty() || (c->categories.size() == 1 && (c->categories[0]->name == "Assignments" || c->categories[0]->name == "default"))) {
            cout << "   No categories added yet.\n";
        }
        else {
            cout << "   {Categories}" << endl;
            for (const Category* cat : c->categories) {
                cout << "   " << cat->name << ": " << cat->value << "%\n";
            }
        }
    }
}
// Course ∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧

// Assignment ∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨
// Show Assignment Options
void UI::showAssignmentOptions() const {
    cout << "-------------------------------\n";
    cout << "1. Add an assignment\n";
    cout << "2. Delete an assignment\n";
    cout << "3. Edit an assignment\n";
    cout << "4. View assignments\n";
    cout << "5. Mark assignment as done\n";
    cout << "6. Back to Main Menu\n";
    cout << "-------------------------------\n";
}
// Do Assignment Options
void UI::doAssignmentOptions() {
    int choice;
    do {
        showAssignmentOptions();
        choice = (int)getNumberInRange("Choose an option: ", 1, 6);
        cout << "\n";

        switch (choice) {
        case 1: addAssignment(); cout << endl << "Press Enter to Continue..."; cin.get(); break;
        case 2: deleteAssignment(); cout << endl << "Press Enter to Continue..."; cin.get(); break;
        case 3: editAssignment(); cout << endl << "Press Enter to Continue..."; cin.get(); break;
        case 4: viewAssignments(); cout << endl << "Press Enter to Continue..."; cin.get(); break;
        case 5: markAssignmentDone(); cout << endl << "Press Enter to Continue..."; cin.get(); break;
        case 6: break;
        }

        std::cout << "\n";
    } while (choice != 6);
}
// Add Assignment
void UI::addAssignment() {
    Course* c = chooseCourse();
    if (c == nullptr) return;

    if (c->categories.empty() || (c->categories.size() == 1 && (c->categories[0]->name == "Assignments" || c->categories[0]->name == "default"))) {
        cout << "  This course has no categories yet. Add one in course options.\n";
        return;
    }

    vector<string> names;
    for (const Category* cat : c->categories) {
        names.push_back(cat->name);
    }
    cout << "Categories:\n";
    for (size_t i = 0; i < names.size(); i++) {
        cout << i + 1 << ". " << names[i] << "\n";
    }
    cout << "\n";
    int pick = (int)getNumberInRange("Pick a category: ", 1, names.size());

    string name = getNonEmptyLine("Assignment name: ");
    double points = getNumberInRange("Points: ", 0, 10000);
    int year = (int)getNumberInRange("Due year: ", 2000, 2100);
    int month = (int)getNumberInRange("Due month (1-12): ", 1, 12);
    int maxDay = getMaxDaysInMonth(year, month);
    int day = (int)getNumberInRange("Due day (1-" + std::to_string(maxDay) + "): ", 1, maxDay);
    queue.addAssignment(c->courseName, names[pick - 1], name, points, year, month, day);
    cout << " Added " << name << ".\n";
}

void UI::deleteAssignment() {
    vector<Assignment*> list = queue.sortedAssignments();
    if (list.empty()) {
        cout << "No assignments to delete.\n";
        return;
    }
    cout << "Assignments:\n";
    for (size_t i = 0; i < list.size(); i++) {
        cout << i + 1 << ". " << list[i]->assignmentName << " (" << list[i]->category->course->courseName << ", " << list[i]->category->name << ")\n";
    }
    cout << "\n";
    int pick = (int)getNumberInRange("Pick an assignment to delete: ", 1, list.size());
    Assignment* target = list[pick - 1];
    string name = target->assignmentName; // Save name BEFORE deleting

    if (queue.removeAssignment(target->category->course->courseName, target->category->name, name)) {
        cout << "Deleted " << name << ".\n";
    }
    else {
        cout << "Could not delete assignment.\n";
    }
}

void UI::editAssignment() {
    vector<Assignment*> list = queue.sortedAssignments();
    if (list.empty()) {
        cout << "No assignments to edit.\n";
        return;
    }
    cout << "Assignments:\n";
    for (size_t i = 0; i < list.size(); i++) {
        cout << i + 1 << ". " << list[i]->assignmentName
            << " (" << list[i]->category->course->courseName << ", " << list[i]->category->name << ")\n";
    }
    cout << "\n";
    int pick = (int)getNumberInRange("Pick an assignment: ", 1, list.size());
    Assignment* updated = list[pick - 1];

    cout << "1. Edit name\n";
    cout << "2. Edit points\n";
    cout << "3. Edit due date\n";
    int field = (int)getNumberInRange("What do you want to change? ", 1, 3);

    if (field == 1) {
        updated->assignmentName = getNonEmptyLine("New assignment name: ");
    }
    else if (field == 2) {
        updated->points = getNumberInRange("New points: ", 0, 100000);
    }
    else {
        int year = (int)getNumberInRange("New due year: ", 2000, 2100);
        int month = (int)getNumberInRange("New due month (1-12): ", 1, 12);
        int maxDay = getMaxDaysInMonth(year, month);
        int day = (int)getNumberInRange("New due day (1-" + std::to_string(maxDay) + "): ", 1, maxDay);

        updated->dueDate[0] = year;
        updated->dueDate[1] = month;
        updated->dueDate[2] = day;
    }

    const Assignment* constUpdated = updated;
    if (queue.updateAssignment(updated, constUpdated)) {
        cout << "Updated " << updated->assignmentName << ".\n";
    }
    else {
        cout << "Could not update the assignment.\n";
    }
}

// View Assignments
void UI::viewAssignments() const {
    const vector<Course*>& courses = queue.getCourses();
    if (courses.empty()) {
        cout << "No courses yet.\n";
        return;
    }

    cout << "{Courses}" << endl;
    for (const Course* c : courses) {
        cout << c->courseName << ":\n";

        cout << "   {Categories}" << endl;
        for (const Category* cat : c->categories) {
            cout << "   " << cat->name << ":\n";

            if (cat->assignments.empty()) {
                cout << "       No assignments yet.\n";
                continue;
            }

            cout << "       {Assignments}" << endl;
            for (const Assignment* a : cat->assignments) {
                cout << "       " << a->assignmentName
                    << " | " << a->points << " pts"
                    << " | due " << a->dueDate[1] << "/" << a->dueDate[2] << "/" << a->dueDate[0]
                    << (a->isComplete ? " | done" : " | not done") << "\n";
            }
        }
    }
}
// Mark Assignment as Done
void UI::markAssignmentDone() {
    vector<Assignment*> list = queue.sortedAssignments();
    if (list.empty()) {
        cout << "Nothing to mark done.\n";
        return;
    }

    for (size_t i = 0; i < list.size(); i++) {
        cout << i + 1 << ". " << list[i]->assignmentName << " (" << list[i]->category->course->courseName << ", " << list[i]->category->name << ")\n";
    }
    cout << "\n";

    int pick = (int)getNumberInRange("Which one is done? ", 1, list.size());
    Assignment* chosen = list[pick - 1];

    queue.markDone(chosen->category->course->courseName, chosen->category->name, chosen->assignmentName);
    cout << "  Done: " << chosen->assignmentName << " (" << chosen->category->course->courseName << ")\n";
}
// Assignment ∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧∧
