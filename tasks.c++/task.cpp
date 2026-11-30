

#include <iostream>
#include <iomanip>
using namespace std;

int main()
{
    int n;
    float grade, credits;
    float totalCredits = 0;
    float totalGradePoints = 0;
    float gpa, cgpa;

    cout << "Enter number of courses: ";
    cin >> n;

    for (int i = 1; i <= n; i++)
    {
        cout << "\nCourse " << i << endl;

        cout << "Enter grade point: ";
        cin >> grade;

        cout << "Enter credit hours: ";
        cin >> credits;

        totalCredits += credits;
        totalGradePoints += grade * credits;
    }

    if (totalCredits <= 0)
    {
        cout << "Invalid total credits!";
        return 0;
    }

    // Calculate GPA and CGPA
    gpa = totalGradePoints / totalCredits;
    cgpa = gpa;

    cout << "\n========== CGPA RESULT ==========" << endl;

    cout << fixed << setprecision(2);

    cout << "Total Credits: " << totalCredits << endl;
    cout << "Total Grade Points: " << totalGradePoints << endl;
    cout << "Semester GPA: " << gpa << endl;
    cout << "Overall CGPA: " << cgpa << endl;

    cout << "================================" << endl;

    return 0;
}
