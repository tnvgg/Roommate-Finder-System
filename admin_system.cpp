#include <bits/stdc++.h>
#include "common.h"

using namespace std;


const string ADMIN_USERNAME = "admin";
const string ADMIN_PASSWORD = "admin123";


class AdminApprovalModule {
private:
    queue<User> pendingQueue;   //holds user objects (storing waiting approval in order)
    vector<User> allUsers;      //stores all users from uploaded file
    
   
    void loadUsers() {
        allUsers.clear(); //remove all existing elements ensure we start fresh loading
        ifstream file(USERS_FILE); //input file stream(for reading files , users_file is from common.h)
        if (!file.is_open()) {
            cout << "Warning: Users file not found. Creating new file.\n";
            ofstream newFile(USERS_FILE); //output file stream(for writing) , creating(new empty file) 
            newFile.close(); 
            return;
        }
        
        string line;
        while (getline(file, line)) {
            if (line.empty()) continue;
            
            stringstream ss(line); //converts line into a stream wo we can extract tokens like reading words one by one
            string token;    //useful for splliting strings by deimiters
            vector<string> tokens;   //vector holding each piece of data
            
            while (getline(ss, token, '|')) {
                tokens.push_back(trim(token));
            }
            
            if (tokens.size() >= 12) {
                try {
                    User user;
                    user.id = stoi(tokens[0]);
                    user.name = tokens[1];
                    user.email = tokens[2];
                    user.phone = tokens[3];
                    user.password = tokens[4];
                    user.age = stoi(tokens[5]);
                    user.cleanliness = stoi(tokens[6]);
                    user.sleepSchedule = stoi(tokens[7]);
                    user.studyHabits = stoi(tokens[8]);
                    user.socialLevel = stoi(tokens[9]);
                    user.description = tokens[10];
                    user.status = tokens[11];
                    
                    allUsers.push_back(user);
                } catch (...) {
                    // Skip malformed lines
                    continue;
                }
            }
        }
        
        file.close();
    }
    
    // Build queue with FIFO order for pending users
    void buildPendingQueue() {
        // Clear existing queue
        while (!pendingQueue.empty()) {
            pendingQueue.pop();
        }
        
        // Add all pending users to queue (FIFO)
        for (const User& user : allUsers) {
            if (user.status == "PENDING") {
                pendingQueue.push(user);
            }
        }
    }
    
    // Update user status in file
    bool updateUserStatus(int userId, const string& newStatus) {
        // Update in memory
        bool updated = false;
        for (User& user : allUsers) {
            if (user.id == userId) {
                user.status = newStatus;
                updated = true;
                break;
            }
        }
        
        if (!updated) return false;
        
        // Rewrite entire file with updated data
        ofstream file(USERS_FILE);
        if (!file.is_open()) {
            cout << "Error: Cannot update users file!\n";
            return false;
        }
        
        for (const User& user : allUsers) {
            file << user.id << "|"
                 << user.name << "|"
                 << user.email << "|"
                 << user.phone << "|"
                 << user.password << "|"
                 << user.age << "|"
                 << user.cleanliness << "|"
                 << user.sleepSchedule << "|"
                 << user.studyHabits << "|"
                 << user.socialLevel << "|"
                 << user.description << "|"
                 << user.status << endl;
        }
        
        file.flush();
        
        file.close();
        return true;
    }
    
    // Display single application
    void displayApplication(const User& user) {
        cout << "\n================================================================================\n";
        cout << "                      APPLICATION #" << user.id << "\n";
        cout << "================================================================================\n";
        cout << "Name        : " << user.name << "\n";
        cout << "Email       : " << user.email << "\n";
        cout << "Phone       : " << user.phone << "\n";
        cout << "Age         : " << user.age << "\n";
        cout << "\n--- Preference Scores ---\n";
        cout << "Cleanliness    : " << user.cleanliness << "/10\n";
        cout << "Sleep Schedule : " << user.sleepSchedule << "/10\n";
        cout << "Study Habits   : " << user.studyHabits << "/10\n";
        cout << "Social Level   : " << user.socialLevel << "/10\n";
        cout << "\n--- Description ---\n";
        cout << user.description << "\n";
        cout << "================================================================================\n";
    }
    
public:
    // Admin login
    bool login() {
        cout << "\n================================================================================\n";
        cout << "                  ROOMMATE FINDER - ADMIN LOGIN\n";
        cout << "================================================================================\n\n";
        
        string username, password;
        
        cout << "Username: ";
        getline(cin, username);
        cout << "Password: ";
        getline(cin, password);
        
        if (username == ADMIN_USERNAME && password == ADMIN_PASSWORD) {
            cout << "\nAdmin login successful!\n";
            cout << "Welcome, Administrator!\n";
            pause();  //calling pause from common.h (press enter to continue)
            return true;
        } else {
            cout << "\nInvalid admin credentials!\n";
            pause();
            return false;
        }
    }
    
    // Review pending applications using Queue (FIFO)
    void reviewApplications() {
        loadUsers();
        buildPendingQueue();
        
        if (pendingQueue.empty()) {
            cout << "\nNo pending applications .\n";
            pause();
            return;
        }
        
        cout << "\n" << pendingQueue.size() << " application(s) are Pending \n";
        pause();
        
        int processed = 0;
        
        while (!pendingQueue.empty()) {
            User currentUser = pendingQueue.front();
            pendingQueue.pop();
            
            displayApplication(currentUser);
            
            cout << "\n[A] Approve  |  [R] Reject  |  [S] Skip  |  [Q] Quit Review\n";
            cout << "\nYour decision: ";
            
            string input;
            getline(cin, input);
            char choice = input.empty() ? 'S' : toupper(input[0]);  //by default skip if user press enter tb bhi skip hoga 
            
            if (choice == 'A') {
                if (updateUserStatus(currentUser.id, "APPROVED")) {
                    cout << "\nApplication #" << currentUser.id << " APPROVED!\n";
                    cout << "User " << currentUser.name << " can now login.\n";
                    processed++;
                } else {
                    cout << "\nError updating status!\n";
                }
                pause();
                
            } else if (choice == 'R') {
                if (updateUserStatus(currentUser.id, "REJECTED")) {
                    cout << "\nApplication #" << currentUser.id << " REJECTED!\n";
                    processed++;
                } else {
                    cout << "\nError updating status!\n";
                }
                pause();
                
            } else if (choice == 'S') {
                cout << "\nApplication skipped. Moving to next.\n";
                pause();
                continue;
                
            } else if (choice == 'Q') {
                cout << "\nExiting review mode.\n";
                break;
            } else {
                cout << "\nInvalid choice!\n";
                pause();
            }
        }
        
        cout << "\nReview session complete!\n";
        cout << "Processed: " << processed << " application(s)\n";
        pause();
    }
    
    // View all users by status
    void viewUsersByStatus() {
        loadUsers();
        
        cout << "\n================================================================================\n";
        cout << "                        ALL USERS BY STATUS\n";
        cout << "================================================================================\n\n";
        
        int pending = 0, approved = 0, rejected = 0;
        
        cout << "--- PENDING APPLICATIONS ---\n";
        for (const User& user : allUsers) {
            if (user.status == "PENDING") {
                cout << "ID:" << user.id << " | " << left << setw(25) << user.name  //setw(25) 25 character saved for name kinda like varchar(25)
                     << " | " << user.email << "\n";
                pending++;
            }
        }
        if (pending == 0) cout << "None\n";
        
        cout << "\n--- APPROVED USERS ---\n";
        for (const User& user : allUsers) {
            if (user.status == "APPROVED") {
                cout << "ID:" << user.id << " | " << left << setw(25) << user.name 
                     << " | " << user.email << "\n";
                approved++;
            }
        }
        if (approved == 0) cout << "None\n";
        
        cout << "\n--- REJECTED APPLICATIONS ---\n";
        for (const User& user : allUsers) {
            if (user.status == "REJECTED") {
                cout << "ID:" << user.id << " | " << left << setw(25) << user.name 
                     << " | " << user.email << "\n";
                rejected++;
            }
        }
        if (rejected == 0) cout << "None\n";
        
        cout << "\n================================================================================\n";
        cout << "Total: " << allUsers.size() 
             << " (Pending: " << pending 
             << ", Approved: " << approved 
             << ", Rejected: " << rejected << ")\n";
        cout << "================================================================================\n";
        
        pause();
    }
    
    // Display system statistics
    void displayStatistics() {
        loadUsers();
        
        int pending = 0, approved = 0, rejected = 0;
        double avgAge = 0;
        
        for (const User& user : allUsers) {
            if (user.status == "PENDING") pending++;
            else if (user.status == "APPROVED") approved++;
            else if (user.status == "REJECTED") rejected++;
            
            avgAge += user.age;
        }
        
        if (!allUsers.empty()) {
            avgAge /= allUsers.size();
        }
        
        cout << "\n================================================================================\n";
        cout << "                      SYSTEM STATISTICS\n";
        cout << "================================================================================\n\n";
        cout << "Total Registrations : " << allUsers.size() << "\n";
        cout << "Pending Queue Size  : " << pending << " \n";
        cout << "Approved Users      : " << approved << "\n";
        cout << "Rejected Apps       : " << rejected << "\n";
        cout << "\nAverage Age         : " << fixed << setprecision(1) << avgAge << " years\n"; //fixed : 1234.90009w+0.2 fixing this and set precison means 1 decimal
        cout << "================================================================================\n";
        
        pause();
    }
};

class MatchManagementModule {
private:
    vector<User> allUsers;
    vector<MatchRequest> matchRequests;
    vector<ConfirmedMatch> confirmedMatches;
    map<int, vector<pair<int, double>>> compatibilityGraph; // Adjacency list
    
    // Load users
    void loadUsers() {
        allUsers.clear();
        ifstream file(USERS_FILE);
        if (!file.is_open()) return;
        
        string line;
        while (getline(file, line)) {
            if (line.empty()) continue;
            
            stringstream ss(line);
            string token;
            vector<string> tokens;
            
            while (getline(ss, token, '|')) {
                tokens.push_back(trim(token));
            }
            
            if (tokens.size() >= 12) {
                try {
                    User user;
                    user.id = stoi(tokens[0]);
                    user.name = tokens[1];
                    user.email = tokens[2];
                    user.phone = tokens[3];
                    user.password = tokens[4];
                    user.age = stoi(tokens[5]);
                    user.cleanliness = stoi(tokens[6]);
                    user.sleepSchedule = stoi(tokens[7]);
                    user.studyHabits = stoi(tokens[8]);
                    user.socialLevel = stoi(tokens[9]);
                    user.description = tokens[10];
                    user.status = tokens[11];
                    
                    if (user.status == "APPROVED") {
                        allUsers.push_back(user);
                    }
                } catch (...) {
                    continue;
                }
            }
        }
        
        file.close();
    }
    
    // Load match requests
    void loadMatchRequests() {
        matchRequests.clear();
        ifstream file(MATCH_REQUESTS_FILE);
        if (!file.is_open()) return;
        
        string line;
        while (getline(file, line)) {
            if (line.empty()) continue;
            
            stringstream ss(line);
            string token;
            vector<string> tokens;
            
            while (getline(ss, token, '|')) {
                tokens.push_back(trim(token));
            }
            
            if (tokens.size() >= 5) {
                try {
                    MatchRequest req;
                    req.senderId = stoi(tokens[0]);
                    req.receiverId = stoi(tokens[1]);
                    req.status = tokens[2];
                    req.senderName = tokens[3];
                    req.receiverName = tokens[4];
                    
                    matchRequests.push_back(req);
                } catch (...) {
                    continue;
                }
            }
        }
        
        file.close();
    }
    
    // Load confirmed matches
    void loadConfirmedMatches() {
        confirmedMatches.clear();
        ifstream file(MATCHES_FILE);
        if (!file.is_open()) return;
        
        string line;
        while (getline(file, line)) {
            if (line.empty()) continue;
            
            stringstream ss(line);
            string token;
            vector<string> tokens;
            
            while (getline(ss, token, '|')) {
                tokens.push_back(trim(token));
            }
            
           if (tokens.size() >= 3) {
    try {
        ConfirmedMatch match;
        match.user1Id = stoi(tokens[0]);
        match.user2Id = stoi(tokens[1]);
        match.matchDate = tokens[2];
        
        confirmedMatches.push_back(match);
    } catch (...) {
        continue;
    }
}
        }
        
        file.close();
    }
   
    double calculateCompatibility(const User& u1, const User& u2) {
        double score = 0;
        
        score += (10 - abs(u1.cleanliness - u2.cleanliness)) * 2.5;
        score += (10 - abs(u1.sleepSchedule - u2.sleepSchedule)) * 2.0;
        score += (10 - abs(u1.studyHabits - u2.studyHabits)) * 2.0;
        score += (10 - abs(u1.socialLevel - u2.socialLevel)) * 3.5;
        
        return score;
    }
    
    // Build compatibility graph (adjacency list)
    void buildCompatibilityGraph() {
        compatibilityGraph.clear();
        
        for (int i = 0; i < allUsers.size(); i++) {
            for (int j = i + 1; j < allUsers.size(); j++) {
                double score = calculateCompatibility(allUsers[i], allUsers[j]);
                
                // Add edges (bidirectional)
                compatibilityGraph[allUsers[i].id].push_back({allUsers[j].id, score});
                compatibilityGraph[allUsers[j].id].push_back({allUsers[i].id, score});
            }
        }
    }
    
    // Get user by ID
    User* getUserById(int id) {
        for (User& user : allUsers) {
            if (user.id == id) return &user;
        }
        return nullptr;
    }

    static bool compareScores(const pair<int, double>& a, const pair<int, double>& b) {
    return a.second > b.second;   // descending order
}

public:
    // Display compatibility graph
    void displayCompatibilityGraph() {
        loadUsers();
        buildCompatibilityGraph();
        
        if (allUsers.empty()) {
            cout << "\nNo approved users to build graph.\n";
            pause();
            return;
        }
        
        cout << "\n================================================================================\n";
        cout << "                              COMPATIBILITY GRAPH \n";
        cout << "================================================================================\n\n";
        cout << "Graph: " << allUsers.size() << " nodes,"
             << "Each edge = compatibility score\n\n";
        
        for (const User& user : allUsers) {
            cout << "User " << user.id << " (" << user.name << ") -> ";
            
            if (compatibilityGraph.find(user.id) != compatibilityGraph.end()) {
                const auto& connections = compatibilityGraph[user.id];
                
                // Show top 3 connections
                vector<pair<int, double>> topConnections = connections;

               sort(topConnections.begin(), topConnections.end(), compareScores);
                
                int shown = 0;
                for (const auto& conn : topConnections) {
                    if (shown >= 3) break;
                    
                    User* connectedUser = getUserById(conn.first);
                    if (connectedUser) {
                        cout << "[" << conn.first << ":" << connectedUser->name 
                             << " (" << fixed << setprecision(1) << conn.second << "%)] "; 
                        shown++;
                    }
                }
            }
            cout << "\n";
        }
        
        pause();
    }
    
    void viewMatchRequests() {
        loadUsers();
        loadMatchRequests();
        
        if (matchRequests.empty()) {
            cout << "\nNo match requests found.\n";
            pause();
            return;
        }
        
        cout << "\n================================================================================\n";
        cout << "                      ALL MATCH REQUESTS\n";
        cout << "================================================================================\n\n";
        
        map<string, int> statusCount;
        
        for (const auto& req : matchRequests) {
            cout << req.senderName << " (ID:" << req.senderId << ")"
                 << " -> " << req.receiverName << " (ID:" << req.receiverId << ")"
                 << " [" << req.status << "]\n";
            
            statusCount[req.status]++;
        }
        
        cout << "\n================================================================================\n";
        cout << "Total Requests: " << matchRequests.size() << "\n";
        cout << "Pending: " << statusCount["PENDING"] 
             << " | Accepted: " << statusCount["ACCEPTED"]
             << " | Rejected: " << statusCount["REJECTED"] << "\n";
        cout << "================================================================================\n";
        
        pause();
    }
    
    // View confirmed matches
    void viewConfirmedMatches() {
        loadUsers();
        loadConfirmedMatches();
        
        if (confirmedMatches.empty()) {
            cout << "\nNo confirmed roommate matches yet.\n";
            pause();
            return;
        }
        
        cout << "\n================================================================================\n";
        cout << "                    CONFIRMED ROOMMATE MATCHES\n";
        cout << "================================================================================\n\n";
        
        for (const auto& match : confirmedMatches) {
            User* user1 = getUserById(match.user1Id);
            User* user2 = getUserById(match.user2Id);
            
            if (user1 && user2) {
                cout << user1->name << " (ID:" << match.user1Id << ")"
                     << " <-> " << user2->name << " (ID:" << match.user2Id << ")"
                     << " | Date: " << match.matchDate << "\n";
            }
        }
        
        cout << "\n================================================================================\n";
        cout << "Total Confirmed Matches: " << confirmedMatches.size() << "\n";
        cout << "================================================================================\n";
        
        pause();
    }
    
    // Display match statistics
    void displayMatchStatistics() {
        loadUsers();
        loadMatchRequests();
        loadConfirmedMatches();
        buildCompatibilityGraph();
        
        cout << "\n================================================================================\n";
        cout << "                    MATCHING SYSTEM STATISTICS\n";
        cout << "================================================================================\n\n";
        
        cout << "--- Graph Statistics ---\n";
        cout << "Total Nodes (Users): " << allUsers.size() << "\n";
        
        int totalEdges = 0;
        double avgCompatibility = 0;
        int edgeCount = 0;
        
        for (const auto& pair : compatibilityGraph) {
            totalEdges += pair.second.size();
            for (const auto& edge : pair.second) {
                avgCompatibility += edge.second;
                edgeCount++;
            }
        }
        
        totalEdges /= 2; // Each edge counted twice
        if (edgeCount > 0) avgCompatibility /= edgeCount;
        
        cout << "Total Edges: " << totalEdges << "\n";
        cout << "Average Compatibility: " << fixed << setprecision(1) 
             << avgCompatibility << "%\n";
        
        cout << "\n--- Match Request Statistics ---\n";
        cout << "Total Requests: " << matchRequests.size() << "\n";
        
        int pending = 0, accepted = 0, rejected = 0;
        for (const auto& req : matchRequests) {
            if (req.status == "PENDING") pending++;
            else if (req.status == "ACCEPTED") accepted++;
            else if (req.status == "REJECTED") rejected++;
        }
        
        cout << "Pending: " << pending << "\n";
        cout << "Accepted: " << accepted << "\n";
        cout << "Rejected: " << rejected << "\n";
        
        cout << "\n--- Confirmed Matches ---\n";
        cout << "Total Roommate Pairs: " << confirmedMatches.size() << "\n";
        
        cout << "\n================================================================================\n";
        pause();
    }
};

// ============================================================================
// MAIN FUNCTION FOR ADMIN SYSTEM
// ============================================================================

int main() {
    AdminApprovalModule adminApproval;
    MatchManagementModule matchManagement;
    
    // Admin must login first
    if (!adminApproval.login()) {
        return 0;
    }
    
    while (true) {
        cout << "\n================================================================================\n";
        cout << "                 ROOMMATE FINDER - ADMIN PORTAL\n";
        cout << "================================================================================\n\n";
        cout << "1. Review Pending Applications \n";
        cout << "2. View All Users by Status\n";
        cout << "3. Display System Statistics\n";
        cout << "4. View Compatibility Graph\n";
        cout << "5. View All Match Requests\n";
        cout << "6. View Confirmed Matches\n";
        cout << "7. Match Statistics\n";
        cout << "8. Logout\n";
        cout << "\nChoice: ";
        
        string choiceStr;
        getline(cin, choiceStr);
        
        if (!isValidInt(choiceStr)) {
            cout << "\nInvalid input!\n";
            pause();
            continue;
        }
        
        int choice = stoi(choiceStr);
        
        switch(choice) {
            case 1:
                adminApproval.reviewApplications();
                break;
            case 2:
                adminApproval.viewUsersByStatus();
                break;
            case 3:
                adminApproval.displayStatistics();
                break;
            case 4:
                matchManagement.displayCompatibilityGraph();
                break;
            case 5:
                matchManagement.viewMatchRequests();
                break;
            case 6:
                matchManagement.viewConfirmedMatches();
                break;
            case 7:
                matchManagement.displayMatchStatistics();
                break;
            case 8:
                cout << "\nAdmin logged out!\n";
                return 0;
            default:
                cout << "\nInvalid choice!\n";
                pause();
        }
    }
    
    return 0;
}