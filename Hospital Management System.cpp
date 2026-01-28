#include <iostream>
using namespace std;

class Person
{
protected:
    int id;
    string name;
    int age;
    string address;

public:
    Person() {}//constractor

    virtual void displayInfo() = 0; // Pure virtual function
    int getid() {
        return id;
    }
};

class Doctor : public Person
{
private:
    string specialization;

public:
    Doctor(int i, string n, int a, string addr, string spec)
    {
        id = i;
        name = n;
        age = a;
        address = addr;
        specialization = spec;
    }

    void displayInfo() override
    {
        cout << "ID: " << id << endl;
        cout << "Doctor Name: " << name << endl;
        cout << "Age: " << age << endl;
        cout << "Address: " << address << endl;
        cout << "Specialization: " << specialization << endl;
        cout << "------------------------\n";
    }
};


class Patient : public Person
{
private:
    string disease;
    string treatment;

public:
    Patient(int i, string n, int a, string addr, string dis, string treat)
    {
        id = i;
        name = n;
        age = a;
        address = addr;
        disease = dis;
        treatment = treat;
    }

    void displayInfo() override
    {
        cout << "ID: " << id << endl;
        cout << "Patient Name: " << name << endl;
        cout << "Age: " << age << endl;
        cout << "Address: " << address << endl;
        cout << "Disease: " << disease << endl;
        cout << "Treatment: " << treatment << endl;
        cout << "------------------------\n";
    }
};

class Hospital
{
private:
    Person* doctors[100];
    Person* patients[100];
    int doctorCount;
    int patientCount;
    int dID, pID;
public:
    Hospital()
    {
        dID = 1;
        pID = 1;
        doctorCount = 0;
        patientCount = 0;
    }

    void addDoctor(string name, int age, string address, string specialization)
    {
        if (doctorCount < 100)
        {
            doctors[doctorCount++] = new Doctor(dID, name, age, address, specialization);
            dID++;
        }
    }
    void addPatient(string name, int age, string address, string disease, string treatment)
    {
        if (patientCount < 100)
        {
            patients[patientCount++] = new Patient(pID, name, age, address, disease, treatment);
            pID++;
        }
    }

    void displayDoctors()
    {
        cout << "--- Doctors ---\n";
        for (int i = 0; i < doctorCount; ++i)
        {
            doctors[i]->displayInfo();
        }
    }

    void displayPatients()
    {
        cout << "--- Patients ---\n";
        for (int i = 0; i < patientCount; ++i)
        {
            patients[i]->displayInfo();
        }
    }

    void Serch_DOCTOR_OR_PATIENTS(int ID) {
        bool match = false;
        for (int i = 0;i < doctorCount;i++) {
            if (doctors[i]->getid() == ID) {
                cout << "--- Found Doctor ---\n";
                doctors[i]->displayInfo();
                match = true;
                break;
            }
        }
        if (!match) {
            for (int i = 0;i < patientCount;i++) {
                if (patients[i]->getid() == ID) {
                    cout << "--- Found patients ---\n";
                    patients[i]->displayInfo();
                    match = true;
                    break;
                }
            }
        }
        if (!match) {
            cout << "No Doctor or Patient with ID " << ID << " found.\n";
        }


    }
    void  delete_DOCTOR_OR_PATIENTS(int ID) {
        bool found = false;
        for (int i = 0;i < doctorCount;i++) {
            if (doctors[i]->getid() == ID) {
                delete doctors[i];
                for (int j = i;j < doctorCount--;j++) {
                    doctors[j] = doctors[j + 1];
                }
                doctorCount--;
                cout << "doctor delate done : \n";
                found = true;
                break;
            }

        }
        if (!found) {
            for (int i = 0;i < patientCount;i++) {
                if (patients[i]->getid() == ID) {
                    delete patients[i];
                    for (int j = i;j < patientCount--;j++) {
                        patients[j] = patients[j + 1];
                    }
                    patientCount--;
                    cout << "Patient delate done : \n";
                    found = true;
                }
            }
        }
        if (!found) {
            cout << "No Doctor or Patient with ID " << ID << " found.\n";
        }

    }
};

    int main()
    {
        Hospital h;

        h.addDoctor("Dr. Ahmed", 50, "Cairo", "spec1");
        h.addDoctor("Dr. Salma", 40, "Alexandria", "spec2");

        h.addPatient("Ali", 30, "Giza", "dis1", "Med1");
        h.addPatient("Mona", 25, "Tanta", "dis2", "Med2");

        h.displayDoctors();
        h.displayPatients();
        //
        //
        //
        //
        char flag;
        cout << endl << "if you want serch Doctor or Patient please (Y/N) : ";
        cin >> flag;
        if (flag == 'Y' || flag == 'y') {
            int id;
            cout << endl << "enter ID : ";
            cin >> id;
            h.Serch_DOCTOR_OR_PATIENTS(id);
        }
        else {
            cout << "ok thanks::!! get out my head ";
        }

        cout << endl << "if you want Delate Doctor or Patient please (Y/N) : ";
        cin >> flag;
        if (flag == 'Y' || flag == 'y') {
            int id;
            cout << endl << "enter ID : ";
            cin >> id;
            h.delete_DOCTOR_OR_PATIENTS(id);
        }
        else {
            cout << "ok thanks::!! get out my head \n";
        }

        return 0;
    }