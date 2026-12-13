#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include <sstream>
#include "info.hpp"

using namespace std;

Person_info::Person_info() : first_name("N/A"), last_name("N/A"), email("N/A"), institution("N/A") {}
void Person_info::setFirstName(string fn) { first_name = fn; }
void Person_info::setLastName(string ln) { last_name = ln; }
void Person_info::setEmail(string el) { email = el; }
void Person_info::setInstitution(string in) { institution = in; }
string Person_info::getFirstName() const { return first_name; }
string Person_info::getLastName() const { return last_name; }
string Person_info::getEmail() const { return email; }
string Person_info::getInstitution() const { return institution; }

Presentation_info::Presentation_info() : presentation_name("N/A"), room_name("N/A"), day("N/A"), time("N/A"), description("N/A"), presentation_type("N/A"), accepted(false) {}
void Presentation_info::setPresentationName(string pn) { presentation_name = pn; }
void Presentation_info::setRoomName(string rn) { room_name = rn; }
void Presentation_info::setTime(string ti) { time = ti; }
void Presentation_info::setDay(string da) { day = da; }
void Presentation_info::setDescription(string de) { description = de; }
void Presentation_info::setAccepted(bool ac) { accepted = ac; }
string Presentation_info::getPresentationName() const { return presentation_name; }
string Presentation_info::getRoomName() const { return room_name; }
string Presentation_info::getDay() const { return day; }
string Presentation_info::getTime() const { return time; }
string Presentation_info::getDescription() const { return description; }
bool Presentation_info::getAccepted() const { return accepted; }
void Presentation_info::addPerson(Person_info temp) { presenters.push_back(temp); }
void Presentation_info::deletePerson() { if (!presenters.empty()) presenters.pop_back(); }
const vector<Person_info>& Presentation_info::getPresenters() const { return presenters; }

void Presentation_info::setDataInfo(ifstream& infile, string line) {
    if (line.find("Name: ") != string::npos) { presentation_name = line.substr(6); }
    if (line.find("Day: ") != string::npos) { day = line.substr(5); }
    if (line.find("Time: ") != string::npos) { time = line.substr(6); }
    if (line.find("Room: ") != string::npos) { room_name = line.substr(6); }
    if (line.find("Presenters: ") != string::npos) {
        string names = line.substr(12);
        stringstream namesStream(names);
        string name;
        while (getline(namesStream, name, ',')) {
            if (!name.empty() && name.front() == ' ') name.erase(0, 1);
            size_t separator = name.find_last_of(' ');
            Person_info presenter;
            if (separator == string::npos) {
                presenter.setFirstName(name);
            } else {
                presenter.setFirstName(name.substr(0, separator));
                presenter.setLastName(name.substr(separator + 1));
            }
            addPerson(presenter);
        }
    }
    if (line.find("Institution: ") != string::npos) {
        const string prefix = "Institution: ";
        string institution = line.substr(prefix.length());
        for (Person_info& presenter : presenters) presenter.setInstitution(institution);
    }
    if (line.find("Description: ") != string::npos) {
        const string prefix = "Description: ";
        description = line.substr(prefix.length());
    }
    if (line.find("Track: ") != string::npos) { presentation_type = line.substr(7); }
}

void Presentation_info::printPresentationData() const
{
    cout << "Title: " << presentation_name << endl
        << "Type: " << presentation_type << endl
        << "Day & Time: " << day << " at " << time << endl
        << "Room: " << room_name << endl
        << "Description: " << description << endl;

    cout << "Presenters:" << endl;
    for (const Person_info& presenter : presenters)
    {
        cout << "  " << presenter.getFirstName() << " " << presenter.getLastName()
            << " (" << presenter.getInstitution() << ")" << endl;
    }
}