#include <iostream>
#include <string>
using namespace std;

class Course
{
private:
    string courseCode;
    string courseName;
    int maxCapacity;
    int enrolledStudents;

public:

    Course()
    {
        courseCode = "";
        courseName = "";
        maxCapacity = 0;
        enrolledStudents = 0;
    }


    void setCourse()
    {
        cout << "Enter Course Code: ";
        cin >> courseCode;

        cin.ignore();

        cout << "Enter Course Name: ";
        getline(cin, courseName);

        while (true)
        {
            try
            {
                cout << "Enter Maximum Capacity: ";
                cin >> maxCapacity;

                if (maxCapacity <= 0)
                {
                    throw maxCapacity;
                }

                break;
            }
            catch (...)
            {
                cout << "Invalid capacity! Capacity must be positive."<<endl;
                cin.clear();
                cin.ignore(1000, '\n');
            }
        }

        enrolledStudents = 0;
    }

    void displayCourseDetails()
    {
        cout << endl;
        cout << "Course Code       : " << courseCode << endl;
        cout << "Course Name       : " << courseName << endl;
        cout << "Maximum Capacity  : " << maxCapacity << endl;
        cout << "Enrolled Students : " << enrolledStudents << endl;

        if (checkFull())
        {
            cout << "Status            : FULL"<<endl;
        }
        else
        {
            cout << "Status            : AVAILABLE"<<endl;
        }

        cout << endl;
    }


    void registerStudent()
    {
        if (checkFull())
        {
            cout << "Course is already full!"<<endl;
            cout << "Enrollment denied to maintain valid data."<<endl;
        }
        else
        {
            enrolledStudents++;
            cout << "Student registered successfully."<<endl;
        }
    }


    void dropStudent()
    {
        if (enrolledStudents <= 0)
        {
            cout << "No students available to drop."<<endl;
        }
        else
        {
            enrolledStudents--;
            cout << "Student dropped successfully."<<endl;
        }
    }


    bool checkFull()
    {
        return enrolledStudents >= maxCapacity;
    }


    string getCourseCode()
    {
        return courseCode;
    }

    string getCourseName()
    {
        return courseName;
    }
};

class RegistrationSystem
{
private:
    Course courseList[100];
    int totalCourses;

public:
    RegistrationSystem()
    {
        totalCourses = 0;
    }


    void addCourse()
    {
        if (totalCourses >= 100)
        {
            cout << "Course storage is full!"<<endl;
            return;
        }

        string tempCode;

        cout << "Enter Course Code to Check Duplicate: ";
        cin >> tempCode;


        for (int i = 0; i < totalCourses; i++)
        {
            if (courseList[i].getCourseCode() == tempCode)
            {
                cout << "Duplicate course code not allowed!"<<endl;
                return;
            }
        }

        cin.ignore();

        cout << "Re-enter complete course information:"<<endl;

        Course temp;

        cout << "Enter Course Code: " << tempCode << endl;


        string name;
        int capacity;

        cout << "Enter Course Name: ";
        getline(cin, name);

        while (true)
        {
            try
            {
                cout << "Enter Maximum Capacity: ";
                cin >> capacity;

                if (capacity <= 0)
                {
                    throw capacity;
                }

                break;
            }
            catch (...)
            {
                cout << "Invalid capacity!"<<endl;
                cin.clear();
                cin.ignore(1000, '\n');
            }
        }


        courseList[totalCourses] = Course();


        cin.ignore();


        cout << "Please enter the information again carefully:"<<endl;
        courseList[totalCourses].setCourse();

        totalCourses++;

        cout << "Course added successfully."<<endl;
    }


    int searchCourse(string key)
    {
        for (int i = 0; i < totalCourses; i++)
        {
            if (courseList[i].getCourseCode() == key ||
                courseList[i].getCourseName() == key)
            {
                return i;
            }
        }

        return -1;
    }


    void registerStudent()
    {
        string key;

        cin.ignore();

        cout << "Enter Course Code or Course Name: ";
        getline(cin, key);

        int index = searchCourse(key);

        if (index == -1)
        {
            cout << "Course not found!"<<endl;
        }
        else
        {
            courseList[index].registerStudent();
        }
    }


    void dropStudent()
    {
        string key;

        cin.ignore();

        cout << "Enter Course Code or Course Name: ";
        getline(cin, key);

        int index = searchCourse(key);

        if (index == -1)
        {
            cout << "Course not found!"<<endl;
        }
        else
        {
            courseList[index].dropStudent();
        }
    }


    void generateCourseReport()
    {
        if (totalCourses == 0)
        {
            cout << "No courses available."<<endl;
            return;
        }

        cout << "========== COURSE REPORT ==========" << endl;

        for (int i = 0; i < totalCourses; i++)
        {
            courseList[i].displayCourseDetails();
        }
    }


    void generateFullCourseReport()
    {
        bool found = false;

        cout << "====== FULL COURSE REPORT ======"<<endl;

        for (int i = 0; i < totalCourses; i++)
        {
            if (courseList[i].checkFull())
            {
                courseList[i].displayCourseDetails();
                found = true;
            }
        }

        if (!found)
        {
            cout << "No full courses found."<<endl;
        }
    }


    void menu()
    {
        int choice;

        do
        {

            cout << " STUDENT COURSE REGISTRATION SYSTEM "<<endl;
            cout << "1. Add a Course"<<endl;
            cout << "2. Register Student"<<endl;
            cout << "3. Drop Student"<<endl;
            cout << "4. Generate Course Report"<<endl;
            cout << "5. Search Course"<<endl;
            cout << "6. Generate Full Course Report"<<endl;
            cout << "7. Exit"<<endl;
            cout << "Enter your choice: ";
            cin >> choice;

            switch (choice)
            {
            case 1:
                addCourse();
                break;

            case 2:
                registerStudent();
                break;

            case 3:
                dropStudent();
                break;

            case 4:
                generateCourseReport();
                break;

            case 5:
            {
                string key;

                cin.ignore();

                cout << "Enter Course Code or Course Name: ";
                getline(cin, key);

                int index = searchCourse(key);

                if (index == -1)
                {
                    cout << "Course not found!"<<endl;
                }
                else
                {
                    cout << "Course Found:"<<endl;
                    courseList[index].displayCourseDetails();
                }

                break;
            }

            case 6:
                generateFullCourseReport();
                break;

            case 7:
                cout << "Exiting the system..."<<endl;
                break;

            default:
                cout << "Invalid choice! Please try again."<<endl;
            }

        } while (choice != 7);
    }
};


int main()
{
    RegistrationSystem system;

    system.menu();

    return 0;
}
