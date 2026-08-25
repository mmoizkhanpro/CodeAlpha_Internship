#include <iostream>
#include <fstream>
#include <string>
#include <vector>

using namespace std;

// structure to store one course
struct Course
{
    string name;
    float grade;
    float creditHours;
};

int main()
{
    vector<Course> courses;
    string studentName;
    int numCourses;

    cout << "==============================" << endl;
    cout << "       CGPA Calculator        " << endl;
    cout << "==============================" << endl;

    cout << "Enter your name: ";
    getline(cin, studentName);

    cout << "How many courses do you have? ";
    cin >> numCourses;

    // take input for each course
    for (int i = 0; i < numCourses; i++)
    {
        Course c;

        cout << "\n--- Course " << i + 1 << " ---" << endl;

        cout << "Enter course name: ";
        cin.ignore();
        getline(cin, c.name);

        cout << "Enter grade (0.0 - 4.0): ";
        cin >> c.grade;

        cout << "Enter credit hours: ";
        cin >> c.creditHours;

        // simple validation
        if (c.grade < 0 || c.grade > 4.0)
        {
            cout << "Invalid grade! Skipping this course." << endl;
            i--;
            continue;
        }

        if (c.creditHours <= 0)
        {
            cout << "Invalid credit hours! Skipping this course." << endl;
            i--;
            continue;
        }

        courses.push_back(c);
    }

    // calculate total grade points and total credits
    float totalGradePoints = 0;
    float totalCredits = 0;

    for (int i = 0; i < courses.size(); i++)
    {
        totalGradePoints += courses[i].grade * courses[i].creditHours;
        totalCredits += courses[i].creditHours;
    }

    float cgpa = totalGradePoints / totalCredits;

    // display results
    cout << "\n==============================" << endl;
    cout << "  Results for " << studentName << endl;
    cout << "==============================" << endl;

    cout << "\nCourse Details:" << endl;
    cout << "---------------------------------" << endl;

    for (int i = 0; i < courses.size(); i++)
    {
        cout << i + 1 << ". " << courses[i].name
             << "  |  Grade: " << courses[i].grade
             << "  |  Credits: " << courses[i].creditHours << endl;
    }

    cout << "---------------------------------" << endl;
    cout << "Total Credit Hours : " << totalCredits << endl;
    cout << "Total Grade Points : " << totalGradePoints << endl;
    cout << "Your CGPA          : " << cgpa << endl;
    cout << "=================================" << endl;

    // save to file
    ofstream file("result.txt");

    if (!file)
    {
        cout << "Could not save to file." << endl;
        return 1;
    }

    file << "Student: " << studentName << endl;
    file << "---------------------------------" << endl;

    for (int i = 0; i < courses.size(); i++)
    {
        file << i + 1 << ". " << courses[i].name
             << "  |  Grade: " << courses[i].grade
             << "  |  Credits: " << courses[i].creditHours << endl;
    }

    file << "---------------------------------" << endl;
    file << "Total Credits : " << totalCredits << endl;
    file << "Total Points  : " << totalGradePoints << endl;
    file << "CGPA          : " << cgpa << endl;

    file.close();
    cout << "\nResult saved to result.txt" << endl;

    return 0;
}
