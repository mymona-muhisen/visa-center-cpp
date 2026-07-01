#include <iostream>
#include <fstream>
#include "Center.h"
#include <string>
using namespace std;

void Menu() {
    cout << "\n=============================\n";
    cout << "1. display center's services\n";
    cout << "2. search for citizen \n"; 
    cout << "3. search for employee \n"; 
    cout << "4. add new citizen to tree \n"; // ÇÓÊÔÇÑÉ ÞÇäæäíÉ
    cout << "5. add new employee to tree \n"; // ÍÏíË ÍÇáÉ ÇáÊÃÔíÑÉ
    cout << "6. delete employee from tree \n"; // ÊÌÏíÏ ÇáÊÃÔíÑÉ:
    cout << "7. display last procedures \n";//ÎÏãÇÊ ÊÊÈÚ ÇáØáÈ
    cout << "8. display all procedures \n";//ÎÏãÇÊ ÊÊÈÚ ÇáØáÈ
    cout << "9. print citizen tree \n";// ÎÏãÇÊ ÇáÊÑÌãÉ ááæËÇÆÞ
    cout << "10. print employee tree \n";// ÎÏãÇÊ ÇáÊÑÌãÉ ááæËÇÆÞ
    cout << "11. Exit\n";
    cout << "12. display procedures performed at this hour\n";// ÎÏãÇÊ ÇáÊÑÌãÉ ááæËÇÆÞ
    cout << "=============================\n";
    cout << "Your choice: ";
}
string getCurrentDate() {
    auto current_time = chrono::system_clock::now();
    time_t time_t_format = chrono::system_clock::to_time_t(current_time);
    tm local_time;
    localtime_s(&local_time, &time_t_format);

    string date = to_string(local_time.tm_year + 1900) + "-" +
        to_string(local_time.tm_mon + 1) + "-" +
        to_string(local_time.tm_mday);

    return date;
}

string getCurrentTime() {
    auto current_time = chrono::system_clock::now();
    time_t time_t_format = chrono::system_clock::to_time_t(current_time);
    tm local_time;
    localtime_s(&local_time, &time_t_format);

    string time = to_string(local_time.tm_hour) + ":" +
        to_string(local_time.tm_min);

    return time;
}
int main() {
    Center* center = new Center();
    //Service* service1 = new Service("Consulting", chrono::minutes(30));

    Service* service1 = center->addServiceToCenter("Consulting", chrono::minutes(30));
    service1->printInfo();

    Transaction transaction1(service1, 1, "Complete");
    transaction1.printAllInfo();

    Citizen* citizen1 = center->addCitizenToTree("Rama", service1, "Pending");
    //center->printCitizenInfo(citizen1);

    //Citizen* citizen1 = new Citizen("Rama", service1, "Pending");
    //citizen1->print();

    Citizen* citizen2 = center->addCitizenToTree("Seba", service1, "Pending");
    //center->printCitizenInfo(citizen2);

  /*  Citizen* citizen2 = new Citizen("Seba", service1, "Pending");
    citizen2->print();*/

    Employee* employee1 = center->addEmployeeToTree("Rama", "Rama", "Rama@Rama.com", service1);
    //center->printEmployeeInfo(employee1);

    //Employee* employee1 = new Employee("Rama", "Rama", "Rama@Rama.com", service1);
    //employee1->print();


    cout << "-----------------------------------------" << endl;
    AVL<Citizen>* citizenTree = new AVL<Citizen>();

    cout << "In-Order Traversal of AVL Tree:\n";
    center->printCitizenTree();
    //citizenTree->printTree();

    cout << "-----------------------------------------" << endl;

    /*Stack procedureStack;
    cout << "\nAdding procedures to stack:\n";

    procedureStack.pushToStack("Procedure 1", chrono::system_clock::now());
    procedureStack.pushToStack("Procedure 2", chrono::system_clock::now());
    procedureStack.pushToStack("Procedure 3", chrono::system_clock::now());

    cout << "\nDisplaying all procedures:\n";
    procedureStack.print();

    cout << "\nDisplaying last 5 procedures:\n";
    procedureStack.printLastProcedures();*/


    center->addServiceToCenter("Consulting", chrono::minutes(30));
    center->addServiceToCenter("Legal Advice", chrono::minutes(45));

    cout << "\nServices in the Center:\n";
    center->printAllServicesInfo();

    Employee* emp1 = center->addEmployeeToTree("Rama", "Rama", "Rama@email.com", 1);

    center->addNewCitizenToTree("Ali", 1, "Pending");
    if (center->addNewCitizenToTree("Ali", 1, "Pending")) {
        cout << "\nCitizen Info:\n";
        center->printCitizenInfo(center->addNewCitizenToTree("Ali", 1, "Pending"));
    }
    string name;
    string status;

    int serviceNum;
    int id;

    string fName;
    string lName;
    string email;

    int choice;
    do {
        Menu();  // ÇÓÊÏÚÇÁ ÇáÞÇÆãÉ
        cin >> choice;

        switch (choice) {
        case 1:
            center->printAllServicesInfo();
            break;
        case 2:

            cout << "Enter citizen's id : ";
            cin >> id;
            center->searchForCitizen(id);
            break;
        case 3:

            cout << "Enter employee's id : ";
            cin >> id;
            center->searchForEmployee(id);
            break;
        case 4:

            cout << "Enter citizen name: ";
            cin >> name;

            cout << "Enter citizen's transaction status:  ";
            cin >> status;

            cout << "Available Services:\n";
            center->printServicesName();

            cout << "To choose a service, enter its ID.\n";
            cin >> serviceNum;
            center->addNewCitizenToTree(name, serviceNum, status);
            break;
        case 5:

            cout << "Enter employee's first name: ";
            cin >> fName;

            cout << "Enter employee's last name: ";
            cin >> lName;

            cout << "Enter employee's email:  ";
            cin >> email;

            cout << "Available Services:\n";
            center->printServicesName();

            cout << "Enter the service id that the employee can perform. \n";
            cin >> serviceNum;
            center->addEmployeeToTree(fName, lName, email, serviceNum);
            break;

        case 6:
            cout << "Enter the employee ID you wish to delete.\n";
            cin >> id;
            center->deleteEmployeeFromCenter(id);
            break;
        case 7:
            center->printLast_5_Procedure();
            break;
        case 8:
            center->printAllProcedures();
            break;
        case 9:
            center->printCitizenTree();
            break;
        case 10:
            center->printEmployeeTree();
            break;
      /*  case 11:
            center->searchForProcedure(chrono::system_clock::now());
            break;*/
        case 11:
            cout << "Exiting...\n";
            break;
        default:
            cout << "Invalid choice. Please try again.\n";
        }

    } while (choice != 6);  // ÇáÇÓÊãÑÇÑ ÍÊì íÎÊÇÑ ÇáãÓÊÎÏã ÇáÎÑæÌ
    ofstream writeFile("employdata.txt");
    if (writeFile.is_open()) {
        writeFile << "id  first name  last name       email              date \n";
        writeFile << "1    mona         mona       mona0@mona.com      " << getCurrentDate() << "\n";
        writeFile << "2    rahaf        omere      rahaf2@omere.com    " << getCurrentDate() << "\n";
        writeFile << "3    mazen        akram      mazen3@akram.com    " << getCurrentDate() << "\n";
        writeFile << "4    omer         ahmad      omer0@ahmad.com     " << getCurrentDate() << "\n";
        writeFile << "5    rasha        homse      rasha5@homse.com    " << getCurrentDate() << "\n";
        writeFile << "6    salma        saleh      salma6@saleh.com    " << getCurrentDate() << "\n";
        writeFile << "7    rama         mhd        rama7@ mhd.com      " << getCurrentDate() << "\n";
        writeFile << "8    yazan        yazan      yazan8@yazan.com    " << getCurrentDate() << "\n";
        writeFile << "9    soso          soso      soso9@soso .com     " << getCurrentDate() << "\n";
        writeFile << "10   salam        mansor     salam10@mansor.com  " << getCurrentDate() << "\n";
        writeFile << "11   wafa         hamza      wafa11@hamza.com    " << getCurrentDate() << "\n";
        writeFile << "12   toqa         toqa       toqa12@toqa.com     " << getCurrentDate() << "\n";
        writeFile << "13   basem        omar       basem13@omar.com    " << getCurrentDate() << "\n";
        writeFile << "14   razan        mosa       razan14@mosa.com    " << getCurrentDate() << "\n";
        writeFile << "15   ranaem       hosen      ranaem15@ hosen.com " << getCurrentDate() << "\n";
        writeFile << "16   ghina        nour       ghina16@ nour.com   " << getCurrentDate() << "\n";
        writeFile << "17    nour         yahea     nour17@yahea .com   " << getCurrentDate() << "\n";
        writeFile << "18    mansor       mhd       mansor18@mhd.com    " << getCurrentDate() << "\n";
        writeFile << "19    yara         mhd       yara19@ mhd.com     " << getCurrentDate() << "\n";
        writeFile << "20    zoher        mona      zoher20@mona.com    " << getCurrentDate() << "\n";
        writeFile << "21    yomna        mhd       yomna21@mhd.com     " << getCurrentDate() << "\n";
        writeFile << "22    yosef        hedar     yosef22@hedar.com   " << getCurrentDate() << "\n";
        writeFile << "23    kinda        alla      kinda23@alla.com    " << getCurrentDate() << "\n";
        writeFile << "24    tala         mansor    tala24@ mansor.com  " << getCurrentDate() << "\n";
        writeFile << "25    tareq        sade      tareq25@sade.com    " << getCurrentDate() << "\n";
        writeFile << "26    batoul       mousa     batoul26@ mousa.com " << getCurrentDate() << "\n";
        writeFile << "27    yara         yara      yara27@yara.com     " << getCurrentDate() << "\n";
        writeFile << "28    mhmod        ahmad     mhmod28@ahmad.com   " << getCurrentDate() << "\n";
        writeFile << "29    mona         yasen     mona29@ yasen.com   " << getCurrentDate() << "\n";
        writeFile << "30    tareq        mhd       tareq30@mhd.com     " << getCurrentDate() << "\n";
        writeFile.close();
    }
    else {
        cout << "Error: Unable to open file for writing!" << endl;
    }


    ifstream readFile("employdata.txt");
    string line1;
    if (readFile.is_open()) {
        cout << "File Contents:" << endl;
        while (getline(readFile, line1)) {
            cout << line1 << endl;
        }
        readFile.close();
    }
    else {
        cout << "Error: Unable to open file for reading!" << endl;
    }
    this_thread::sleep_for(chrono::seconds(4));

    // Writing to a file for Citizen
    ofstream writeFileCitizen(" Citizendata.txt");
    if (writeFileCitizen.is_open()) {
        writeFileCitizen << "id   citizen_name   citizens_lefts_ahead                type                        condition                       time \n";
        writeFileCitizen << "1       omar               0                          Visa Renewal                    waiting                 " << getCurrentTime() << "\n";
        writeFileCitizen << "2      yazan               1                         Legal Consultation               Complete                " << getCurrentTime() << "\n";
        writeFileCitizen << "3      razan               2                    Application Tracking Services         waiting                 " << getCurrentTime() << "\n";
        writeFileCitizen << "4      toqa                3                   Document Translation Services        Incomplete                " << getCurrentTime() << "\n";
        writeFileCitizen << "5      rama                4                        Legal Consultation                waiting                 " << getCurrentTime() << "\n";
        writeFileCitizen << "6      mona                5                          Visa Renewal                    Complete                " << getCurrentTime() << "\n";
        writeFileCitizen << "7      tareq               6                   Document Translation Services         Incomplete               " << getCurrentTime() << "\n";
        writeFileCitizen << "8      batoul              7                   Application Tracking Services          waiting                 " << getCurrentTime() << "\n";
        writeFileCitizen << "9      ahmad               8                          Visa Status Update              Complete                " << getCurrentTime() << "\n";
        writeFileCitizen << "10     osama               9                          Legal Consultation              Complete                " << getCurrentTime() << "\n";
        writeFileCitizen << "11     sara                10                         Visa Renewal                   Incomplete               " << getCurrentTime() << "\n";
        writeFileCitizen << "12     sara                11                         Legal Consultation                waiting               " << getCurrentTime() << "\n";
        writeFileCitizen << "13     ghina               12                  Document Translation Services            waiting               " << getCurrentTime() << "\n";
        writeFileCitizen << "14     ghina               13                          Visa Renewal                  Incomplete               " << getCurrentTime() << "\n";
        writeFileCitizen << "15     qasem               14                  Application Tracking Services           Complete               " << getCurrentTime() << "\n";
        writeFileCitizen << "16     toqa                15                         Visa Status Update               Complete               " << getCurrentTime() << "\n";
        writeFileCitizen << "17     omar                16                  Document Translation Services         Incomplete               " << getCurrentTime() << "\n";
        writeFileCitizen << "18     rama                17                         Legal Consultation             Incomplete               " << getCurrentTime() << "\n";
        writeFileCitizen << "19     salma               18                  Application Tracking Services           waiting                " << getCurrentTime() << "\n";
        writeFileCitizen << "20     manal               19                           Visa Renewal                  Complete                " << getCurrentTime() << "\n";
        writeFileCitizen << "21     tamer               20                         Legal Consultation               waiting                " << getCurrentTime() << "\n";
        writeFileCitizen << "22     waleed              21                        Visa Status Update                Complete               " << getCurrentTime() << "\n";
        writeFileCitizen << "23     nsreen              22                   Document Translation Services        Incomplete               " << getCurrentTime() << "\n";
        writeFileCitizen << "24     yazan               23                   Document Translation Services           waiting               " << getCurrentTime() << "\n";
        writeFileCitizen << "25     razan               24                          Legal Consultation              Complete               " << getCurrentTime() << "\n";
        writeFileCitizen << "26     rama                25                           Visa Renewal                   Complete               " << getCurrentTime() << "\n";
        writeFileCitizen << "27     sara                26                           Visa Renewal                 Incomplete               " << getCurrentTime() << "\n";
        writeFileCitizen << "28     sara                27                         Visa Status Update                waiting               " << getCurrentTime() << "\n";
        writeFileCitizen << "29     batoul              28                    Application Tracking Services       Incomplete               " << getCurrentTime() << "\n";
        writeFileCitizen << "30     rana                29                          Legal Consultation              Complete               " << getCurrentTime() << "\n";

        writeFileCitizen.close();
    }


    return 0;
}
