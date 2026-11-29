#ifndef UI_HPP
#define UI_HPP

#include "AssignmentQueue.hpp"
#include "Category.hpp"

class UI {
public:
    explicit UI(AssignmentQueue& q) : queue(q) {}
    void run();
private:
    AssignmentQueue& queue;

    Course* chooseCourse();
    Category* chooseCategory(Course* c);

//∨ Main Menu ∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨
    void showMenu() const;                   // Show Options
    void doMenu();                           // Function runner
    // Options
        //> Courses ∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨ 1 <
            void showCourseOptions() const;          // Show Options
            void doCourseOptions();                  // Function runner
            // Options
                void addCourse();                   // 1 <<
                void deleteCourse();                // 2 <<
                void editCourse();                  // 3 <<
                // Edit Course ∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨
                    void showCourseEditOptions() const;  // Show Options
                    void doCourseEditOptions(Course* c); // Function runner
                    // Options
                        void editCourseName(Course* c);         // 1 <<<
                        void editCourseGrade(Course* c);        // 2 <<<
                        void editGradeRange(Course* c);         // 3 <<<

                        void categoryOptions(Course* c);      // 4 <<<                
                        // Categories                           // 4 <<< ∨
                            void showCategoryOptions() const;       // Show Options
                            void doCategoryOptions(Course* c);      // Function runner
                            // Options                          // 4 <<< ∧

                                void addCategory(Course* c);            // 1 <<<<
                                void removeCategory(Course* c);         // 2 <<<<
                                void editCategory(Course* c);           // 3 <<<< // TO DO
                                void viewCategories(Course* c);         // 4 <<<<
                                // Back up one menu                     // 5 <<<<

                        // Back up one menu                     // 5 <<<

                void viewCourses() const;           // 4 <<
                // Back to Main Menu                // 5 <<

        //> Assignments ∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨ 2 <
                void showAssignmentOptions() const;      // Show Options
                void doAssignmentOptions();              // Function runner
                // Options
                    void addAssignment();           // 1 <<
                    void deleteAssignment();        // 2 <<
                    void editAssignment();          // 3 <<
                    void viewAssignments() const;   // 4 <<
                    void markAssignmentDone();      // 5 <<

        //> View Priority List ∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨ 3 <
        void viewPriorityList() const;
        //> Save and Quit ∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨∨ 4 <
        // Break the loop //
};

#endif
