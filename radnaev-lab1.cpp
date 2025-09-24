#include <iostream>
#include <fstream>
#include <string>
#include <limits>

using namespace std;

struct Pipe {
    string name;
    float length;
    int diameter;
    bool under_repair;
};

struct KS {
    string name;
    int total_workshops;
    int working_workshops;
    string station_class;
};

void clearInputBuffer() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

void inputPipe(Pipe& pipe) {
    cout << "Enter pipe name: ";
    clearInputBuffer();
    getline(cin, pipe.name);

    cout << "Enter pipe length (km): ";
    while (!(cin >> pipe.length) || pipe.length <= 0) {
        cout << "Error! Enter positive number: ";
        clearInputBuffer();
    }

    cout << "Enter pipe diameter (mm): ";
    while (!(cin >> pipe.diameter) || pipe.diameter <= 0) {
        cout << "Error! Enter positive integer: ";
        clearInputBuffer();
    }

    cout << "Is pipe under repair? (1 - yes, 0 - no): ";
    int repair;
    while (!(cin >> repair) || (repair != 0 && repair != 1)) {
        cout << "Error! Enter 1 or 0: ";
        clearInputBuffer();
    }
    pipe.under_repair = (repair == 1);
}

void inputKS(KS& ks) {
    cout << "Enter KS name: ";
    clearInputBuffer();
    getline(cin, ks.name);

    cout << "Enter total number of workshops: ";
    while (!(cin >> ks.total_workshops) || ks.total_workshops <= 0) {
        cout << "Error! Enter positive integer: ";
        clearInputBuffer();
    }

    cout << "Enter number of working workshops: ";
    while (!(cin >> ks.working_workshops) || ks.working_workshops < 0 ||
        ks.working_workshops > ks.total_workshops) {
        cout << "Error! Enter number from 0 to " << ks.total_workshops << ": ";
        clearInputBuffer();
    }

    cout << "Enter station class: ";
    clearInputBuffer();
    getline(cin, ks.station_class);
}

void displayPipe(const Pipe& pipe) {
    cout << "Pipe: " << pipe.name << endl;
    cout << "Length: " << pipe.length << " km" << endl;
    cout << "Diameter: " << pipe.diameter << " mm" << endl;
    cout << "Under repair: " << (pipe.under_repair ? "Yes" : "No") << endl;
    cout << "------------------------" << endl;
}

void displayKS(const KS& ks) {
    cout << "KS: " << ks.name << endl;
    cout << "Total workshops: " << ks.total_workshops << endl;
    cout << "Working workshops: " << ks.working_workshops << endl;
    cout << "Station class: " << ks.station_class << endl;
    cout << "------------------------" << endl;
}

void editPipeRepair(Pipe& pipe) {
    cout << "Current repair status: " << (pipe.under_repair ? "Under repair" : "Not under repair") << endl;
    cout << "Change repair status? (1 - yes, 0 - no): ";
    int choice;
    while (!(cin >> choice) || (choice != 0 && choice != 1)) {
        cout << "Error! Enter 1 or 0: ";
        clearInputBuffer();
    }

    if (choice == 1) {
        pipe.under_repair = !pipe.under_repair;
        cout << "Repair status changed to: " << (pipe.under_repair ? "Under repair" : "Not under repair") << endl;
    }
}

void editKSWorkshop(KS& ks) {
    cout << "Current state: " << ks.working_workshops << " of " << ks.total_workshops << " workshops working" << endl;
    cout << "1. Start workshop" << endl;
    cout << "2. Stop workshop" << endl;
    cout << "0. Cancel" << endl;

    int choice;
    while (!(cin >> choice) || choice < 0 || choice > 2) {
        cout << "Error! Enter 0, 1 or 2: ";
        clearInputBuffer();
    }

    switch (choice) {
    case 1:
        if (ks.working_workshops < ks.total_workshops) {
            ks.working_workshops++;
            cout << "Workshop started. Now " << ks.working_workshops << " workshops working" << endl;
        }
        else {
            cout << "All workshops are already working!" << endl;
        }
        break;
    case 2:
        if (ks.working_workshops > 0) {
            ks.working_workshops--;
            cout << "Workshop stopped. Now " << ks.working_workshops << " workshops working" << endl;
        }
        else {
            cout << "No working workshops!" << endl;
        }
        break;
    case 0:
        cout << "Operation cancelled" << endl;
        break;
    }
}

void saveToFile(const Pipe& pipe, const KS& ks, const string& filename) {
    ofstream file(filename);
    if (file.is_open()) {
        // Save pipe data
        file << "PIPE" << endl;
        file << pipe.name << endl;
        file << pipe.length << endl;
        file << pipe.diameter << endl;
        file << pipe.under_repair << endl;

        // Save KS data
        file << "KS" << endl;
        file << ks.name << endl;
        file << ks.total_workshops << endl;
        file << ks.working_workshops << endl;
        file << ks.station_class << endl;

        file.close();
        cout << "Data saved to file: " << filename << endl;
    }
    else {
        cout << "Error opening file for writing!" << endl;
    }
}

void loadFromFile(Pipe& pipe, KS& ks, const string& filename) {
    ifstream file(filename);
    if (file.is_open()) {
        string type;

        // Load pipe data
        file >> type;
        if (type == "PIPE") {
            clearInputBuffer();
            getline(file, pipe.name);
            file >> pipe.length;
            file >> pipe.diameter;
            file >> pipe.under_repair;
        }

        // Load KS data
        file >> type;
        if (type == "KS") {
            clearInputBuffer();
            getline(file, ks.name);
            file >> ks.total_workshops;
            file >> ks.working_workshops;
            clearInputBuffer();
            getline(file, ks.station_class);
        }

        file.close();
        cout << "Data loaded from file: " << filename << endl;
    }
    else {
        cout << "Error opening file for reading!" << endl;
    }
}

int main() {
    Pipe pipe;
    KS ks;
    bool pipe_exists = false;
    bool ks_exists = false;
    string filename = "data.txt";

    while (true) {
        cout << "\n=== MENU ===" << endl;
        cout << "1. Add pipe" << endl;
        cout << "2. Add KS" << endl;
        cout << "3. View all objects" << endl;
        cout << "4. Edit pipe (repair status)" << endl;
        cout << "5. Edit KS (start/stop workshop)" << endl;
        cout << "6. Save to file" << endl;
        cout << "7. Load from file" << endl;
        cout << "0. Exit" << endl;
        cout << "Choose option: ";

        int option;
        if (!(cin >> option)) {
            cout << "Error! Enter number from 0 to 7." << endl;
            clearInputBuffer();
            continue;
        }

        switch (option) {
        case 1:
            inputPipe(pipe);
            pipe_exists = true;
            break;

        case 2:
            inputKS(ks);
            ks_exists = true;
            break;

        case 3:
            if (pipe_exists) {
                displayPipe(pipe);
            }
            else {
                cout << "Pipe not added!" << endl;
            }

            if (ks_exists) {
                displayKS(ks);
            }
            else {
                cout << "KS not added!" << endl;
            }
            break;

        case 4:
            if (pipe_exists) {
                editPipeRepair(pipe);
            }
            else {
                cout << "Add pipe first!" << endl;
            }
            break;

        case 5:
            if (ks_exists) {
                editKSWorkshop(ks);
            }
            else {
                cout << "Add KS first!" << endl;
            }
            break;

        case 6:
            if (pipe_exists || ks_exists) {
                saveToFile(pipe, ks, filename);
            }
            else {
                cout << "No data to save!" << endl;
            }
            break;

        case 7:
            loadFromFile(pipe, ks, filename);
            if (!pipe.name.empty()) pipe_exists = true;
            if (!ks.name.empty()) ks_exists = true;
            break;

        case 0:
            cout << "Exiting program." << endl;
            return 0;

        default:
            cout << "Invalid option! Enter number from 0 to 7." << endl;
            break;
        }
    }

    return 0;
}