#include "info.hpp"
#include <fstream>
#include <iostream>
#include <algorithm>
#include <limits>
#include <set>
#include <string>
#include <vector>

using namespace std;

bool loadSubmissions(const string& fileName, vector<Presentation_info>& submissions)
{
    ifstream infile(fileName);
    if (!infile.is_open()) return false;

    submissions.clear();
    Presentation_info current;
    bool hasContent = false;
    string line;
    while (getline(infile, line)) {
        if (line.empty()) {
            if (hasContent) {
                submissions.push_back(current);
                current = Presentation_info();
                hasContent = false;
            }
        } else {
            current.setDataInfo(infile, line);
            hasContent = true;
        }
    }
    if (hasContent) submissions.push_back(current);
    infile.close();
    return true;
}

bool presenterConflict(const Presentation_info& presentation,
    const vector<Presentation_info>& schedule,
    const string& day,
    const string& time)
{
    for (const Presentation_info& scheduled : schedule) {
        if (scheduled.getDay() != day || scheduled.getTime() != time) continue;
        for (const Person_info& existing : scheduled.getPresenters()) {
            for (const Person_info& candidate : presentation.getPresenters()) {
                if (existing.getFirstName() == candidate.getFirstName() &&
                    existing.getLastName() == candidate.getLastName()) {
                    return true;
                }
            }
        }
    }
    return false;
}

vector<Presentation_info> generateSchedule(const vector<Presentation_info>& submissions)
{
    const vector<string> times = { "9:00 AM", "10:00 AM", "11:00 AM", "1:00 PM", "2:00 PM", "3:00 PM", "4:00 PM" };
    vector<string> rooms;
    for (const Presentation_info& presentation : submissions) {
        if (find(rooms.begin(), rooms.end(), presentation.getRoomName()) == rooms.end())
            rooms.push_back(presentation.getRoomName());
    }

    set<string> roomSlots;
    vector<Presentation_info> schedule;
    for (Presentation_info presentation : submissions) {
        string day = presentation.getDay();
        if (day == "N/A" || day.empty()) day = "Friday";
        string assignedRoom = presentation.getRoomName();
        bool assigned = false;

        for (const string& time : times) {
            if (presenterConflict(presentation, schedule, day, time)) continue;
            string key = day + "|" + time + "|" + assignedRoom;
            if (roomSlots.find(key) == roomSlots.end()) {
                roomSlots.insert(key);
                presentation.setDay(day);
                presentation.setTime(time);
                presentation.setRoomName(assignedRoom);
                schedule.push_back(presentation);
                assigned = true;
                break;
            }

            for (const string& room : rooms) {
                string alternateKey = day + "|" + time + "|" + room;
                if (roomSlots.find(alternateKey) == roomSlots.end()) {
                    roomSlots.insert(alternateKey);
                    presentation.setDay(day);
                    presentation.setTime(time);
                    presentation.setRoomName(room);
                    schedule.push_back(presentation);
                    assigned = true;
                    break;
                }
            }
            if (assigned) break;
        }

        if (!assigned) {
            presentation.setDay(day);
            presentation.setTime("Unscheduled");
            schedule.push_back(presentation);
        }
    }
    return schedule;
}

void printSubmissions(const vector<Presentation_info>& submissions)
{
    if (submissions.empty()) {
        cout << "\nNo submissions loaded.\n";
        return;
    }
    cout << "\nSpeaker Submissions (" << submissions.size() << ")\n";
    cout << "=====================================\n";
    for (size_t i = 0; i < submissions.size(); ++i) {
        cout << i + 1 << ". ";
        submissions[i].printPresentationData();
        cout << endl;
    }
}

void printSchedule(const vector<Presentation_info>& schedule)
{
    if (schedule.empty()) {
        cout << "\nNo schedule generated yet.\n";
        return;
    }
    cout << "\nGenerated Conference Schedule\n";
    cout << "=============================\n";
    for (const Presentation_info& presentation : schedule) {
        cout << presentation.getDay() << " " << presentation.getTime()
            << " | " << presentation.getRoomName()
            << " | " << presentation.getPresentationName() << endl;
    }
}

bool exportSchedule(const vector<Presentation_info>& schedule, const string& fileName)
{
    ofstream output(fileName);
    if (!output.is_open()) return false;
    output << "Generated Conference Schedule\n=============================\n";
    for (const Presentation_info& presentation : schedule) {
        output << presentation.getDay() << " " << presentation.getTime()
            << " | " << presentation.getRoomName()
            << " | " << presentation.getPresentationName() << "\n";
        for (const Person_info& presenter : presentation.getPresenters()) {
            output << "  Presenter: " << presenter.getFirstName() << " "
                << presenter.getLastName() << " (" << presenter.getInstitution() << ")\n";
        }
        output << "  Description: " << presentation.getDescription() << "\n\n";
    }
    output.close();
    return true;
}

int main()
{
    vector<Presentation_info> submissions;
    vector<Presentation_info> schedule;
    bool loaded = loadSubmissions("data.txt", submissions);

    int choice = 0;
    while (choice != 5) {
        cout << "\nNational Learning Communities Conference\n";
        cout << "=======================================\n";
        cout << "1. Load submissions from data.txt\n";
        cout << "2. View speaker submissions\n";
        cout << "3. Generate conflict-free schedule\n";
        cout << "4. View/Export generated schedule\n";
        cout << "5. Exit\n";
        cout << "Choice: ";

        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid choice. Please enter a number from 1 to 5.\n";
            continue;
        }

        if (choice == 1) {
            if (loadSubmissions("data.txt", submissions)) {
                schedule.clear();
                cout << "Loaded " << submissions.size() << " submissions from data.txt.\n";
            } else {
                cout << "Unable to open data.txt.\n";
            }
        } else if (choice == 2) {
            if (!loaded && submissions.empty())
                cout << "\nUnable to open data.txt. Choose option 1 to retry.\n";
            else
                printSubmissions(submissions);
        } else if (choice == 3) {
            if (submissions.empty()) {
                cout << "\nLoad submissions before generating a schedule.\n";
            } else {
                schedule = generateSchedule(submissions);
                cout << "\nGenerated a schedule for " << schedule.size() << " submissions.\n";
                printSchedule(schedule);
            }
        } else if (choice == 4) {
            printSchedule(schedule);
            if (!schedule.empty()) {
                cout << "Export schedule to schedule.txt? (y/n): ";
                char exportChoice;
                cin >> exportChoice;
                if (exportChoice == 'y' || exportChoice == 'Y') {
                    if (exportSchedule(schedule, "schedule.txt"))
                        cout << "Schedule exported to schedule.txt.\n";
                    else
                        cout << "Unable to create schedule.txt.\n";
                }
            }
        } else if (choice != 5) {
            cout << "Invalid choice. Please enter a number from 1 to 5.\n";
        }
    }

    cout << "Goodbye!\n";
    return 0;
}
