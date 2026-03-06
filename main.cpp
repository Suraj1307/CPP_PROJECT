#include <iostream>
#include <fstream>
#include <cstring>
#include <limits>

using namespace std;

int readInt(const char* prompt)
{
    int value;
    while (true)
    {
        cout << prompt;
        if (cin >> value)
            return value;

        cout << "Invalid number. Try again.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

void readText(const char* prompt, char* dest, int size)
{
    cout << prompt;
    cin >> ws;
    cin.getline(dest, size);
}

class Patient
{
    int id;
    char name[50];
    int age;
    char gender[10];
    char disease[50];
    char phone[20];

public:

    void setID(int pid)
    {
        id = pid;
    }

    int getID()
    {
        return id;
    }

    void input()
    {
        readText("Enter Name: ", name, 50);
        age = readInt("Enter Age: ");
        readText("Enter Gender: ", gender, 10);
        readText("Enter Disease: ", disease, 50);
        readText("Enter Phone: ", phone, 20);
    }

    void display()
    {
        cout << "\nPatient ID : " << id << endl;
        cout << "Name       : " << name << endl;
        cout << "Age        : " << age << endl;
        cout << "Gender     : " << gender << endl;
        cout << "Disease    : " << disease << endl;
        cout << "Phone      : " << phone << endl;
        cout << "-----------------------------\n";
    }

    void update()
    {
        readText("Enter New Name: ", name, 50);
        age = readInt("Enter New Age: ");
        readText("Enter New Gender: ", gender, 10);
        readText("Enter New Disease: ", disease, 50);
        readText("Enter New Phone: ", phone, 20);
    }

};

int generateID()
{
    Patient p;
    ifstream file("hospital.dat", ios::binary);

    int lastID = 1000;

    while(file.read((char*)&p,sizeof(p)))
    {
        lastID = p.getID();
    }

    file.close();

    return lastID + 1;
}

void addPatient()
{
    Patient p;

    ofstream file("hospital.dat", ios::binary | ios::app);
    if (!file)
    {
        cout << "Error opening hospital.dat for writing.\n";
        return;
    }

    int id = generateID();

    cout << "\nGenerated Patient ID: " << id << endl;

    p.setID(id);

    p.input();

    file.write((char*)&p,sizeof(p));

    file.close();

    cout << "Patient Added Successfully\n";
}

void viewPatients()
{
    Patient p;

    ifstream file("hospital.dat", ios::binary);
    if (!file)
    {
        cout << "\nNo records found.\n";
        return;
    }

    cout << "\n---- Patient List ----\n";
    bool found = false;

    while(file.read((char*)&p,sizeof(p)))
    {
        found = true;
        p.display();
    }

    if (!found)
        cout << "No records found.\n";

    file.close();
}

void searchPatient()
{
    Patient p;
    int id;
    bool found=false;

    id = readInt("Enter Patient ID to Search: ");

    ifstream file("hospital.dat", ios::binary);
    if (!file)
    {
        cout << "No records found.\n";
        return;
    }

    while(file.read((char*)&p,sizeof(p)))
    {
        if(p.getID()==id)
        {
            p.display();
            found=true;
        }
    }

    if(!found)
        cout << "Patient Not Found\n";

    file.close();
}

void deletePatient()
{
    Patient p;
    int id;
    bool found = false;

    id = readInt("Enter Patient ID to Delete: ");

    ifstream file("hospital.dat", ios::binary);
    ofstream temp("temp.dat", ios::binary);
    if (!file || !temp)
    {
        cout << "Error opening data file.\n";
        return;
    }

    while(file.read((char*)&p,sizeof(p)))
    {
        if(p.getID()!=id)
            temp.write((char*)&p,sizeof(p));
        else
            found = true;
    }

    file.close();
    temp.close();

    remove("hospital.dat");
    rename("temp.dat","hospital.dat");

    if (found)
        cout << "Record Deleted\n";
    else
        cout << "Patient Not Found\n";
}

void updatePatient()
{
    Patient p;
    int id;
    bool found=false;

    id = readInt("Enter Patient ID to Update: ");

    fstream file("hospital.dat", ios::binary | ios::in | ios::out);
    if (!file)
    {
        cout << "No records found.\n";
        return;
    }

    while(file.read((char*)&p,sizeof(p)))
    {
        if(p.getID()==id)
        {
            cout << "\nEnter New Details\n";

            p.update();

            file.seekp(-static_cast<streamoff>(sizeof(p)),ios::cur);

            file.write((char*)&p,sizeof(p));

            found=true;
            break;
        }
    }

    if(!found)
        cout << "Patient Not Found\n";

    file.close();
}

int main()
{
    int choice;

    while(true)
    {
        cout << "\n===== Hospital Management System =====\n";

        cout << "1. Add Patient\n";
        cout << "2. View Patients\n";
        cout << "3. Search Patient\n";
        cout << "4. Update Patient\n";
        cout << "5. Delete Patient\n";
        cout << "6. Exit\n";

        choice = readInt("Enter Choice: ");

        switch(choice)
        {
            case 1: addPatient(); break;
            case 2: viewPatients(); break;
            case 3: searchPatient(); break;
            case 4: updatePatient(); break;
            case 5: deletePatient(); break;
            case 6: return 0;
            default: cout << "Invalid Choice\n";
        }
    }
}
