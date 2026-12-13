#ifndef INFO_H
#define INFO_H

#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include <sstream>

using namespace std;

class Person_info { // Information about the person
    string first_name, last_name, email, institution;
public:
    Person_info(); // constructor
    void setFirstName(string fn);
    void setLastName(string ln);
    void setEmail(string el);
    void setInstitution(string in);
    string getFirstName() const;
    string getLastName() const;
    string getEmail() const;
    string getInstitution() const;
    //function calls
};

class Presentation_info { //Information about the presentation
    string presentation_name, room_name, day, time, description, presentation_type;
    bool accepted;
    vector<Person_info> presenters;//Presenters
public:
    Presentation_info(); //constructor
    // another constructor
    void setPresentationName(string pn);
    void setRoomName(string rn);
    void setTime(string ti);
    void setDay(string da);
    void setDescription(string de);
    void setAccepted(bool ac);
    string getPresentationName() const;
    string getRoomName() const;
    string getDay() const;
    string getTime() const;
    string getDescription() const;
    bool getAccepted() const;
    void addPerson(Person_info temp); // adds presentor
    void deletePerson(); // deletes presentor
    void setDataInfo(ifstream& infile, string line); //gets data from txt file
    void printPresentationData() const; //prints out the data of the presentation
    const vector<Person_info>& getPresenters() const;
    // below are functions for presenters
};

#endif
