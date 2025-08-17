#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <conio.h> // For _getch()

// Structs converted to C++ classes/structs for better encapsulation
struct CurrentValidID {
    int year;
    std::string branch;
    int totalVoters;
};

struct Candidate {
    int cid;
    std::string cname;
    int votes;
};

// GLOBALS --------------------------------------------------------
CurrentValidID currentValidID;
std::vector<Candidate> candidateArray;
int numberOfCandidates;
std::vector<char> studentVotes; // '0' for not voted, '$' for banned, '1'-'9' for voted candidate ID
//----------------------------------------------------------------

// To extract year from userID
int extractYear(const std::string& userID) {
    return std::stoi(userID.substr(0, 4));
}

// To extract roll number from userID
int extractRollNo(const std::string& userID) {
    return std::stoi(userID.substr(9, 5));
}

// Will check whether the global branch code and inputed branch code is matching or not
int checkBranchCode(const std::string& userID) {
    std::string branchCode = userID.substr(4, 5);
    return (branchCode == currentValidID.branch);
}

// Authenticates the admin
bool authenticateAdmin() {
    std::string username, password;
    std::cout << "\nEnter username: ";
    std::cin >> username;
    if (username != "Admin") {
        return false;
    } else {
        std::cout << "Enter Password: ";
        char ch;
        password.clear();
        while ((ch = _getch()) != 13) { // 13 is ASCII for Enter
            if (ch == 8 && password.length() > 0) { // 8 is ASCII for Backspace
                std::cout << "\b \b";
                password.pop_back();
            } else {
                password.push_back(ch);
                std::cout << "*";
            }
        }
        std::cout << std::endl;
        return (password == "admiN");
    }
}

// Creates a file for banned IDs
void banID() {
    std::cout << "\nCreating Banned.txt...\n";
    std::ofstream fp("Banned.txt");
    if (!fp.is_open()) {
        std::cout << "Error: Banned.txt not created.\n";
        return;
    }
    std::cout << "Just Enter last roll no to ban\nPress 0 to exit... ";
    int input;
    while (true) {
        std::cout << "\nEnter Number: ";
        std::cin >> input;
        if (input == 0) {
            break;
        }
        if (input > 0 && input <= currentValidID.totalVoters) {
            studentVotes[input - 1] = '$';
            fp << input << "\n";
        } else {
            std::cout << "Invalid roll number.\n";
        }
    }
    fp.close();
    std::cout << "Created Successfully\n";
}

// Creates candidate files
void createCandidateFiles() {
    std::cout << "\nCreating candidate files...\n";
    for (size_t i = 0; i < candidateArray.size(); i++) {
        std::string filename = "candidate" + std::to_string(candidateArray[i].cid) + ".txt";
        std::ofstream fp(filename);
        if (!fp.is_open()) {
            std::cout << "Error: " << filename << " not created.\n";
            continue;
        }
        fp << "0\n" << candidateArray[i].cname;
        fp.close();
    }
    std::cout << "Created Files successfully\n";
}

// Deletes an illegal vote
void deleteIllegalVote(const std::string& userID) {
    int location = extractRollNo(userID);
    if (location > studentVotes.size() || studentVotes[location - 1] == '0' || studentVotes[location - 1] == '$') {
        std::cout << "\nVote not found or already deleted/banned.\n";
        return;
    }

    int candidateID = studentVotes[location - 1] - '0';
    if (candidateID > 0 && candidateID <= candidateArray.size()) {
        candidateArray[candidateID - 1].votes--;
    }
    studentVotes[location - 1] = '0';

    std::string filename = "candidate" + std::to_string(candidateID) + ".txt";
    std::ifstream fp(filename);
    if (!fp.is_open()) {
        std::cout << "\nFile cannot be opened...Operation Failed";
        return;
    }

    std::cout << "\nDeleting in process...\n ";
    std::ofstream fcp("tmp.txt");
    if (!fcp.is_open()) {
        std::cout << "\nFile cannot be opened...Operation Failed";
        fp.close();
        return;
    }

    int numFromFile;
    std::string cnameFromFile;
    fp >> numFromFile; // Read vote count
    fp.ignore(); // Consume newline
    std::getline(fp, cnameFromFile); // Read candidate name
    fcp << numFromFile - 1 << "\n" << cnameFromFile << "\n";
    while (fp >> numFromFile) {
        if (numFromFile != location) {
            fcp << numFromFile << "\n";
        }
    }

    fp.close();
    fcp.close();
    
    remove(filename.c_str());
    rename("tmp.txt", filename.c_str());

    std::cout << "\nVote deleted successfully\nPress any key to continue...";
    _getch();
}

// Gets the winner of the election
int getWinner() {
    int maxV = -1;
    int winnerCid = -1;
    bool tie = false;

    for (const auto& candidate : candidateArray) {
        if (candidate.votes > maxV) {
            winnerCid = candidate.cid;
            maxV = candidate.votes;
            tie = false;
        } else if (candidate.votes == maxV) {
            tie = true;
        }
    }
    return tie ? -1 : winnerCid;
}

// Initiates a new election
void initiateNewElection() {
    std::cout << "\nNew Election Initiation:\n";
    std::cout << "\nElections for which Year: ";
    std::cin >> currentValidID.year;
    std::cout << "Enter branch code:";
    std::cin >> currentValidID.branch;
    std::cout << "Enter max roll no.:";
    std::cin >> currentValidID.totalVoters;
    std::cout << "Enter the no. of candidates:";
    std::cin >> numberOfCandidates;

    studentVotes.assign(currentValidID.totalVoters, '0');
    candidateArray.resize(numberOfCandidates);

    for (int i = 0; i < numberOfCandidates; i++) {
        candidateArray[i].cid = i + 1;
        std::cout << "Enter name of candidate " << i + 1 << ": ";
        std::cin.ignore();
        std::getline(std::cin, candidateArray[i].cname);
        candidateArray[i].votes = 0;
    }
}

// Saves election information to a file
void saveElectionInfoInFile() {
    std::cout << "Saving Election Info in File...\n";
    std::ofstream fp("ElectionInfo.txt");
    if (!fp.is_open()) {
        std::cout << "\nError in file creation\n";
        return;
    }
    fp << currentValidID.year << "\n"
       << currentValidID.branch << "\n"
       << currentValidID.totalVoters << "\n"
       << numberOfCandidates;
    fp.close();
    std::cout << "Saved Successfully : )";
}

// Creates a file for banned IDs
void loadElectionInfoFromFile() {
    std::ifstream f1("ElectionInfo.txt");
    if (!f1.is_open()) {
        std::cout << "Not Exist";
        return;
    }
    f1 >> currentValidID.year;
    f1 >> currentValidID.branch;
    f1 >> currentValidID.totalVoters;
    f1 >> numberOfCandidates;
    f1.close();

    studentVotes.assign(currentValidID.totalVoters, '0');
    candidateArray.resize(numberOfCandidates);

    for (int i = 1; i <= numberOfCandidates; i++) {
        int location;
        std::string filename = "candidate" + std::to_string(i) + ".txt";
        std::ifstream f2(filename);
        if (!f2.is_open()) {
            std::cout << "Error opening " << filename << std::endl;
            continue;
        }
        candidateArray[i - 1].cid = i;
        f2 >> candidateArray[i - 1].votes;
        f2 >> candidateArray[i - 1].cname;
        while (f2 >> location) {
            studentVotes[location - 1] = i + '0';
        }
        f2.close();
    }

    std::ifstream f3("banned.txt");
    if (f3.is_open()) {
        int location;
        while (f3 >> location) {
            if (location > 0 && location <= studentVotes.size()) {
                studentVotes[location - 1] = '$';
            }
        }
        f3.close();
    }
}

// Handles the admin panel options
void adminPanel() {
    while (true) {
        if (!authenticateAdmin()) {
            std::cout << "\n Wrong Username or Password \n";
            break;
        }

        std::cout << "\n\nLOGGED IN SUCCESSFULLY (Press Enter)";
        _getch();

        while (true) {
            std::string inputID;
            char input, banInp;
            int winnerCid, totalVotedNow = 0;
            std::cout << "\n1.New Election\n2.Continue Previous Election\n3.Delete Illegal Vote\n4.Ban User IDs\n5.Result\n6.Logout\nOption: ";
            std::cin >> input;

            switch (input) {
                case '1':
                    initiateNewElection();
                    saveElectionInfoInFile();
                    createCandidateFiles();
                    break;
                case '2':
                    loadElectionInfoFromFile();
                    break;
                case '3':
                    std::cout << "\nEnter user ID to delete its vote: ";
                    std::cin >> inputID;
                    deleteIllegalVote(inputID);
                    break;
                case '4':
                    std::cout << "Do you want to ban particular ID's?\nPress 1 if yes or any other key to continue...";
                    std::cin >> banInp;
                    if (banInp == '1') {
                        banID();
                    }
                    break;
                case '5':
                    winnerCid = getWinner();
                    if (winnerCid != -1) {
                        std::cout << "\nWinner is " << candidateArray[winnerCid - 1].cname << " with " << candidateArray[winnerCid - 1].votes << " votes\n";
                    } else {
                        std::cout << "\nIts A TIE";
                    }
                    std::cout << "\nFull Result\n";
                    for (int i = 0; i < numberOfCandidates; i++) {
                        totalVotedNow += candidateArray[i].votes;
                        std::cout << i + 1 << ". " << candidateArray[i].cname << " -> " << candidateArray[i].votes << " votes\n";
                    }
                    std::cout << "\nVoting Percentage: " << (totalVotedNow * 100) / currentValidID.totalVoters << " %%\n\n";
                    break;
                case '6':
                    return;
                default:
                    std::cout << "Invalid Option";
                    _getch();
            }
        }
    }
}

// Checks if a user ID is valid
bool isValid(const std::string& userID) {
    if (userID.length() != 14) {
        return false;
    }

    int inputedYear = extractYear(userID);
    int inputedRollNo = extractRollNo(userID);

    return (inputedYear == currentValidID.year && checkBranchCode(userID) && inputedRollNo <= currentValidID.totalVoters);
}

// Checks if a student has voted
bool isVoted(const std::string& userID) {
    int location = extractRollNo(userID);
    if (location > 0 && location <= studentVotes.size()) {
        return studentVotes[location - 1] != '0';
    }
    return false;
}

// Checks if a student is banned
bool isBanned(const std::string& userID) {
    int location = extractRollNo(userID);
    if (location > 0 && location <= studentVotes.size()) {
        return studentVotes[location - 1] == '$';
    }
    return false;
}

// Saves a student's vote
void saveVote(const std::string& userID, char voteInput) {
    int candidateIndex = (voteInput - '0') - 1;
    int location = extractRollNo(userID);

    if (candidateIndex >= 0 && candidateIndex < candidateArray.size()) {
        std::string filename = "candidate" + std::to_string(candidateArray[candidateIndex].cid) + ".txt";
        std::fstream fp(filename, std::ios::in | std::ios::out);

        if (!fp.is_open()) {
            std::cout << "Error opening " << filename << std::endl;
            return;
        }

        studentVotes[location - 1] = voteInput;
        candidateArray[candidateIndex].votes++;

        fp.seekp(0);
        fp << candidateArray[candidateIndex].votes << "\n";
        fp.seekp(0, std::ios::end);
        fp << "\n" << location;
        fp.close();
    }
}

// Handles the student panel options
void studentPanel() {
    std::string userID;
    char voteInput;
    while (true) {
        std::cout << "\n\n  To exit press 0";
        std::cout << "\n  Enter user ID:";
        std::cin >> userID;
        if (userID == "0") {
            return;
        }
        if (!isValid(userID)) {
            std::cout << "\n  Invalid User ID(Press Enter)";
            _getch();
            continue;
        }
        if (isBanned(userID)) {
            std::cout << "\nThis User ID is currently banned...\nContact Admin for the reason...(Press Enter to continue)";
            _getch();
            continue;
        }
        if (isVoted(userID)) {
            std::cout << "\n  Your PRN entered is already voted\n  Contact Admin for further query";
            _getch();
            continue;
        }
        std::cout << "\n\n  Candidates for election:";
        for (size_t i = 0; i < candidateArray.size(); i++) {
            std::cout << "\n  " << candidateArray[i].cid << ". " << candidateArray[i].cname;
        }
        std::cout << "\n\n  Your Vote(Enter Number):";
        voteInput = _getch();
        std::cout << "*";
        if ((voteInput - '0') < 1 || (voteInput - '0') > numberOfCandidates) {
            std::cout << "\nInvalid Vote\nTry Again...";
            _getch();
            continue;
        }
        saveVote(userID, voteInput);
        std::cout << "\n\nThanks for your precious vote(Press Enter)";
        _getch();
    }
}