#include <iostream>
#include <fstream>
#include <iomanip>
#include <string>
using namespace std;
class Student
{
public:
    int id;
    string name;
    int age;
    float marks;
};
void addStudent()
{
    Student s;
    ofstream file("students.txt", ios::app);
    cout << "\nEnter Student ID: ";
    cin >> s.id;
    cin.ignore();
    cout << "Enter Name: ";
    getline(cin, s.name);
    cout << "Enter Age: ";
    cin >> s.age;
    cout << "Enter Marks: ";
    cin >> s.marks;
    file << s.id << "," << s.name << "," << s.age << "," << s.marks << endl;
    file.close();
    cout << "\nStudent Added Successfully!\n";
}
void displayStudents()
{
    ifstream file("students.txt");
    string line;
    cout << "\n----------------------------------------------\n";
    cout << "Student Records\n";
    cout << "----------------------------------------------\n";
    while(getline(file,line))
    {
        cout << line << endl;
    }
    file.close();
}
void searchStudent()
{
    ifstream file("students.txt");
    string line;
    int id;
    bool found=false;
    cout << "\nEnter Student ID: ";
    cin >> id;
    while(getline(file,line))
    {
        if(line.find(to_string(id))==0)
        {
            cout << "\nRecord Found\n";
            cout << line << endl;
            found=true;
            break;
        }
    }
    if(!found)
        cout << "\nStudent Not Found!\n";
    file.close();
}
void updateStudent()
{
    ifstream file("students.txt");
    ofstream temp("temp.txt");
    string line;
    int id;
    bool found=false;
    cout << "\nEnter Student ID to Update: ";
    cin >> id;
    cin.ignore();
    while(getline(file,line))
    {
        if(line.find(to_string(id))==0)
        {
            Student s;
            s.id=id;
            cout<<"Enter New Name: ";
            getline(cin,s.name);
            cout<<"Enter New Age: ";
            cin>>s.age;
            cout<<"Enter New Marks: ";
            cin>>s.marks;
            temp<<s.id<<","<<s.name<<","<<s.age<<","<<s.marks<<endl;
            found=true;
        }
        else
        {
            temp<<line<<endl;
        }
    }
    file.close();
    temp.close();
    remove("students.txt");
    rename("temp.txt","students.txt");
    if(found)
        cout<<"\nRecord Updated Successfully!\n";
    else
        cout<<"\nStudent Not Found!\n";
}
void deleteStudent()
{
    ifstream file("students.txt");
    ofstream temp("temp.txt");
    string line;
    int id;
    bool found=false;
    cout<<"\nEnter Student ID to Delete: ";
    cin>>id;
    while(getline(file,line))
    {
        if(line.find(to_string(id))!=0)
            temp<<line<<endl;
        else
            found=true;
    }
    file.close();
    temp.close();
    remove("students.txt");
    rename("temp.txt","students.txt");
    if(found)
        cout<<"\nRecord Deleted Successfully!\n";
    else
        cout<<"\nStudent Not Found!\n";
}
int main()
{
    int choice;
    do
    {
        cout<<"\n===================================";
        cout<<"\n   STUDENT MANAGEMENT SYSTEM";
        cout<<"\n===================================";
        cout<<"\n1. Add Student";
        cout<<"\n2. Display Students";
        cout<<"\n3. Search Student";
        cout<<"\n4. Update Student";
        cout<<"\n5. Delete Student";
        cout<<"\n6. Exit";
        cout<<"\n\nEnter Your Choice: ";
        cin>>choice;
        switch(choice)
        {
            case 1:
                addStudent();
                break;
            case 2:
                displayStudents();
                break;
            case 3:
                searchStudent();
                break;
            case 4:
                updateStudent();
                break;
            case 5:
                deleteStudent();
                break;
            case 6:
                cout<<"\nThank You!\n";
                break;
            default:
                cout<<"\nInvalid Choice!\n";
        }
    }while(choice!=6);
    return 0;
}
