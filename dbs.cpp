#include <iostream>
#include <fstream>
#include <iomanip>
#include <string>
using namespace std;

char calculateGrade(float x)
{
    if (x >= 80) return 'A';
    else if (x >= 60) return 'B';
    else if (x >= 40) return 'C';
    else return 'F';
}

int report(int x)
{
    system("cls");
    ifstream file;
    file.open("students.txt");
    if(!file)
    {
        cout << "\nFile not found!\n";
        return 0;
    }
    string line;
    cout << "\n========== STUDENT REPORT ==========\n\n";
    while(getline(file, line))
    {
        cout << line << endl;
    }
    cout << "\n====================================\n";
    file.close();
    return 0;
}

int data(int y)
{
    system("cls");
    int n;
    cout << "\nEnter number of students: ";
    cin >> n;

    // Check if file exists
    ifstream checkFile("students.txt");
    bool fileExists = checkFile.good();
    checkFile.close();

    // Open in append mode
    ofstream file("students.txt", ios::app);

    if (!file)
    {
        cout << "\nFile not opened!\n";
        return 0;
    }

    string name;
    int cls, m1, m2, m3;
    int total;
    float per;
    char grade;

    // Only write header if file is new
    if (!fileExists)
    {
        file << left << setw(15) << "Name"
             << setw(10) << "Class"
             << setw(10) << "M1"
             << setw(10) << "M2"
             << setw(10) << "M3"
             << setw(10) << "Total"
             << setw(12) << "Percent"
             << setw(8) << "Grade" << endl;

        file << "------------------------------------------------------------------------------------\n";
    }

    for (int i = 0; i < n; i++)
    {
        cout << "\n--- Student " << (i+1) << " ---\n";
        cout << "Enter Name: ";
        cin >> name;
        cout << "Class: ";
        cin >> cls;
        cout << "Marks (3 subjects): ";
        cin >> m1 >> m2 >> m3;

        total = m1 + m2 + m3;
        per = total / 3.0;
        grade = calculateGrade(per);

        file << left << setw(15) << name
             << setw(10) << cls
             << setw(10) << m1
             << setw(10) << m2
             << setw(10) << m3
             << setw(10) << total
             << setw(12) << fixed << setprecision(2) << per
             << setw(8) << grade << endl;
    }

    file.close();
    cout << "\nRecords saved successfully!\n";
    return 0;
}

int update(int z)
{
    system("cls");
    string name;
    int cls, m1, m2, m3;
    int total;
    float per;
    char grade;
    
    string searchName;
    cout << "\nEnter student name to update: ";
    cin >> searchName;

    ifstream readFile("students.txt");
    if(!readFile)
    {
        cout << "\nFile not found! Please create records first.\n";
        return 0;
    }
    
    ofstream temp("temp.txt");

    bool found = false;

    string line;
    getline(readFile, line);
    temp << line << endl;
    getline(readFile, line);
    temp << line << endl;

    while (readFile >> name >> cls >> m1 >> m2 >> m3 >> total >> per >> grade)
    {
        if (name == searchName)
        {
            found = true;
            cout << "\n--- Current Record Found ---\n";
            cout << "Enter NEW marks (3 subjects): ";
            cin >> m1 >> m2 >> m3;

            total = m1 + m2 + m3;
            per = total / 3.0;
            grade = calculateGrade(per);
        }

        temp << left << setw(15) << name
             << setw(10) << cls
             << setw(10) << m1
             << setw(10) << m2
             << setw(10) << m3
             << setw(10) << total
             << setw(12) << fixed << setprecision(2) << per
             << setw(8) << grade << endl;
    }
    
    readFile.close();
    temp.close();

    remove("students.txt");
    rename("temp.txt", "students.txt");

    if (found)
        cout << "\nRecord updated successfully!\n";
    else
        cout << "\nStudent not found!\n";

    return 0;
}

int main()
{
    system("cls");
    int want;

    do
    {
        cout << "\n======================================\n";
        cout << "=  STUDENT REPORT MANAGEMENT SYSTEM  =\n";
        cout << "======================================\n\n";
        
        cout << "1. Read Students Report\n";
        cout << "2. Enter Student Report\n";
        cout << "3. Update Student Report\n";
        cout << "4. Exit\n\n";
        cout << "Enter your choice: ";

        cin >> want;
        
        if(want == 1)
        {
            report(want);
        }
        else if(want == 2)
        {
            data(want);
        }
        else if(want == 3)
        {
            update(want);
        }
        else if(want == 4)
        {
            cout << "\nExiting program. Goodbye!\n";
        }
        else
        {
            cout << "\nInvalid choice!\n";
        }
    } while(want != 4);

    return 0;
}