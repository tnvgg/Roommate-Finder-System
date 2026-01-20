
#include <bits/stdc++.h>
#include "common.h"

using namespace std;


class RegistrationModule {
private:
    unordered_map<string, int> emailHashTable; // Hash table: email -> userId
    int nextId;
    
    // Load existing users to build hash table and get next ID
    void loadExistingUsers() {
        ifstream file(USERS_FILE);
        if (!file.is_open()) {
            nextId = 1;
            return;
        }
        
        string line;
        int maxId = 0;
        
        while (getline(file, line)) {
            if (line.empty()) continue;
            
            stringstream ss(line);
            string token;
            vector<string> tokens;
            
            while (getline(ss, token, '|')) {
                tokens.push_back(trim(token));
            }
            
            if (tokens.size() >= 10) {
                string idStr = tokens[0];
                string email = tokens[2];
                
                if (isValidInt(idStr)) {
                    int id = stoi(idStr);
                    emailHashTable[email] = id;
                    if (id > maxId) maxId = id;
                }
            }
        }
        
        nextId = maxId + 1;
        file.close();
    }
    
    // Check duplicate email using hash table (O(1) lookup)
    bool isDuplicateEmail(const string& email) {
        return emailHashTable.find(email) != emailHashTable.end();
    }
    
    // Validate email format
    bool isValidEmail(const string& email) {
        size_t atPos = email.find('@');
        size_t dotPos = email.find('.', atPos);
        return (atPos != string::npos && dotPos != string::npos && 
                atPos > 0 && dotPos > atPos + 1);
    }
    
    // Validate phone number (10 digits)
    bool isValidPhone(const string& phone) {
        if (phone.length() != 10) return false;
        for (char c : phone) {
            if (!isdigit(c)) return false;
        }
        return true;
    }
    
  bool saveUserToFile(const User& user) {
    ofstream file(USERS_FILE, ios::app);
    if (!file.is_open()) {
        cout << "Error: Could not open users file!\n";
        cout << "Make sure 'data' folder exists!\n";
        return false;
    }
    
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
    
    file.flush();
    file.close();
    return true;
}
    
public:
    RegistrationModule() {
        loadExistingUsers();
    }
    
    // Main registration function
    void registerNewUser() {
        cout << "\n================================================================================\n";
        cout << "              ROOMMATE FINDER - NEW USER REGISTRATION\n";
        cout << "================================================================================\n\n";
        
        User newUser;
        newUser.id = nextId;
        newUser.status = "PENDING";
        
        // Input: Name
        cout << "Enter your full name: ";
        getline(cin, newUser.name);
        
        // Input: Email with validation and duplicate check
        while (true) {
            cout << "Enter your email: ";
            getline(cin, newUser.email);
            
            if (!isValidEmail(newUser.email)) {
                cout << "Invalid email format! Try again.\n";
                continue;
            }
            
            if (isDuplicateEmail(newUser.email)) {
                cout << "Email already registered!\n";
                continue;
            }
            
            break;
        }
        
     // Input: Phone with validation
        while (true) {
            cout << "Enter phone number (10 digits): ";
            getline(cin, newUser.phone);
            
            if (!isValidPhone(newUser.phone)) {
                cout << "Invalid! Must be exactly 10 digits.\n";
                continue;
            }
            break;
        }
        
        // Input: Password
        while (true) {
            cout << "Create a password (min 6 characters): ";
            getline(cin, newUser.password);
            
            if (newUser.password.length() < 6) {
                cout << "Password too short! Must be at least 6 characters.\n";
                continue;
            }
            break;
        }
        
        // Input: Age
        while (true) {
            cout << "Enter your age: ";
            string ageStr;
            getline(cin, ageStr);
            
            if (isValidInt(ageStr)) {
                newUser.age = stoi(ageStr);
                if (newUser.age >= 18 && newUser.age <= 35) break;
            }
            cout << "Age must be between 18-35!\n";
        }
        
        cout << "\n--- PREFERENCE SCORES (Rate 1-10) ---\n\n";
        
        // Cleanliness
        while (true) {
            cout << "Cleanliness (1=messy, 10=very clean): ";
            string val;
            getline(cin, val);
            if (isValidInt(val)) {
                newUser.cleanliness = stoi(val);
                if (newUser.cleanliness >= 1 && newUser.cleanliness <= 10) break;
            }
            cout << "Must be between 1-10!\n";
        }
        
        // Sleep schedule
        while (true) {
            cout << "Sleep schedule (1=early bird, 10=night owl): ";
            string val;
            getline(cin, val);
            if (isValidInt(val)) {
                newUser.sleepSchedule = stoi(val);
                if (newUser.sleepSchedule >= 1 && newUser.sleepSchedule <= 10) break;
            }
            cout << "Must be between 1-10!\n";
        }
        
        // Study habits
        while (true) {
            cout << "Study habits (1=quiet, 10=group study): ";
            string val;
            getline(cin, val);
            if (isValidInt(val)) {
                newUser.studyHabits = stoi(val);
                if (newUser.studyHabits >= 1 && newUser.studyHabits <= 10) break;
            }
            cout << "Must be between 1-10!\n";
        }
        
        // Social level
        while (true) {
            cout << "Social level (1=introvert, 10=extrovert): ";
            string val;
            getline(cin, val);
            if (isValidInt(val)) {
                newUser.socialLevel = stoi(val);
                if (newUser.socialLevel >= 1 && newUser.socialLevel <= 10) break;
            }
            cout << "Must be between 1-10!\n";
        }
        
        // Optional description
        cout << "\nWould you like to add a short description about yourself? (y/n): ";
        string choice;
        getline(cin, choice);
        
        if (choice == "y" || choice == "Y") {
            cout << "Enter description (max 200 chars):\n";
            getline(cin, newUser.description);
            if (newUser.description.length() > 200) {
                newUser.description = newUser.description.substr(0, 200);
            }
        } else {
            newUser.description = "No description provided";
        }
        
        // Add to hash table
        emailHashTable[newUser.email] = newUser.id;
        
        // Save to file
        if (saveUserToFile(newUser)) {
            cout << "\n================================================================================\n";
            cout << "REGISTRATION SUCCESSFUL!\n\n";
            cout << "Application ID: " << newUser.id << "\n";
            cout << "Status: PENDING\n\n";
            cout << "Your application will be reviewed by admin.\n";
            cout << "You'll be able to login once approved.\n";
            cout << "================================================================================\n";
            
            nextId++;
        } else {
            cout << "\nRegistration failed!\n";
        }
        
        pause();
    }
};

// BST Node structure
struct BSTNode {
    User user;
    BSTNode* left;
    BSTNode* right;
    
    BSTNode(User u) : user(u), left(nullptr), right(nullptr) {}
};

class UserProfileModule {
private:
    User currentUser;
    bool isLoggedIn;
    BSTNode* userBST;
    vector<User> allUsers;
    
    // CORRECTED loadUsers() function for UserProfileModule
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
        
        // File format: id|name|email|phone|password|age|cleanliness|sleepSchedule|studyHabits|socialLevel|description|status
        if (tokens.size() >= 12) {
            try {
                User user;
                user.id = stoi(tokens[0]);           // Field 0
                user.name = tokens[1];               // Field 1
                user.email = tokens[2];              // Field 2
                user.phone = tokens[3];              // Field 3
                user.password = tokens[4];           // Field 4 - PASSWORD
                user.age = stoi(tokens[5]);          // Field 5
                user.cleanliness = stoi(tokens[6]);  // Field 6
                user.sleepSchedule = stoi(tokens[7]); // Field 7
                user.studyHabits = stoi(tokens[8]);  // Field 8
                user.socialLevel = stoi(tokens[9]);  // Field 9
                user.description = tokens[10];       // Field 10
                user.status = tokens[11];            // Field 11
                
                allUsers.push_back(user);
            } catch (...) {
                continue;
            }
        }
    }
    
    file.close();
}
    
    // Insert user into BST (sorted by name)
    BSTNode* insertBST(BSTNode* node, const User& user) {
        if (node == nullptr) {
            return new BSTNode(user);
        }
        
        if (user.name < node->user.name) {
            node->left = insertBST(node->left, user);
        } else {
            node->right = insertBST(node->right, user);
        }
        
        return node;
    }
    
    // Build BST from approved users
    void buildBST() {
        userBST = nullptr;
        for (const User& user : allUsers) {
            if (user.status == "APPROVED" && user.id != currentUser.id) {
                userBST = insertBST(userBST, user);
            }
        }
    }
    
    // Inorder traversal (gives alphabetically sorted list)
    void inorderTraversal(BSTNode* node, vector<User>& users) {
        if (node == nullptr) return;
        
        inorderTraversal(node->left, users);
        users.push_back(node->user);
        inorderTraversal(node->right, users);
    }
    
    // Display user details
    void displayUser(const User& user, bool showContact = false) {
        cout << "\n--------------------------------------------------------------------------------\n";
        cout << "ID: " << user.id << " | Name: " << user.name << " | Age: " << user.age << "\n";
        
        if (showContact) {
            cout << "Email: " << user.email << "\n";
            cout << "Phone: " << user.phone << "\n";
        }
        
        cout << "Preferences: Clean=" << user.cleanliness 
             << " | Sleep=" << user.sleepSchedule
             << " | Study=" << user.studyHabits
             << " | Social=" << user.socialLevel << "\n";
        
        cout << "Description: " << user.description << "\n";
        cout << "--------------------------------------------------------------------------------\n";
    }
    
public:
    UserProfileModule() : isLoggedIn(false), userBST(nullptr) {}
    
// User login WITH PASSWORD VERIFICATION
bool login() {
    cout << "\n================================================================================\n";
    cout << "                   ROOMMATE FINDER - USER LOGIN\n";
    cout << "================================================================================\n\n";
    
    string email, password;
    
    // Get email
    cout << "Enter your email: ";
    getline(cin, email);
    email = trim(email);
    transform(email.begin(), email.end(), email.begin(), ::tolower);
    
    // Get password
    cout << "Enter your password: ";
    getline(cin, password);
    password = trim(password);
    
    loadUsers();
    
    // Search for user with matching email
    for (const User& user : allUsers) {
        string storedEmail = user.email;
        storedEmail = trim(storedEmail);
        transform(storedEmail.begin(), storedEmail.end(), storedEmail.begin(), ::tolower);
        
        if (storedEmail == email) {
            // Email found, now check password
            if (user.password == password) {
                // Password correct
                if (user.status == "APPROVED") {
                    currentUser = user;
                    isLoggedIn = true;
                    cout << "\nLogin successful!\n";
                    cout << "Welcome, " << user.name << "!\n";
                    pause();
                    return true;
                } else if (user.status == "PENDING") {
                    cout << "\nYour application is pending approval.\n";
                    cout << "Please wait for admin to review.\n";
                    pause();
                    return false;
                } else {
                    cout << "\nYour application was rejected.\n";
                    pause();
                    return false;
                }
            } else {
                // Password incorrect
                cout << "\nIncorrect password!\n";
                pause();
                return false;
            }
        }
    }
    
    // Email not found
    cout << "\nEmail not found! Please register first.\n";
    pause();
    return false;
}
    
    // View own profile
    void viewMyProfile() {
        cout << "\n================================================================================\n";
        cout << "                         MY PROFILE\n";
        cout << "================================================================================\n";
        
        displayUser(currentUser, true);
        pause();
    }
    
    // Browse all users (BST - alphabetically sorted)
    void browseAllUsers() {
        loadUsers();
        buildBST();
        
        vector<User> sortedUsers;
        inorderTraversal(userBST, sortedUsers);
        
        if (sortedUsers.empty()) {
            cout << "\nNo other approved users found.\n";
            pause();
            return;
        }
        
        cout << "\n================================================================================\n";
        cout << "       ALL USERS (Alphabetically Sorted - BST Inorder Traversal)\n";
        cout << "================================================================================\n";
        cout << "Total: " << sortedUsers.size() << " user(s)\n";
        
        for (int i = 0; i < sortedUsers.size(); i++) {
            displayUser(sortedUsers[i], true);
            
            // Paginate every 5 users
            if ((i + 1) % 5 == 0 && i < sortedUsers.size() - 1) {
                cout << "\n[Press Enter for more...]";
                cin.get();
            }
        }
        
        pause();
    }
    
    bool getLoginStatus() const { return isLoggedIn; }
    int getCurrentUserId() const { return currentUser.id; }
    User getCurrentUser() const { return currentUser; }
};

struct Match {
    User user;
    double score;
    
    bool operator<(const Match& other) const {
        return score < other.score; // Max heap
    }
};

class MatchingModule {
private:
    vector<User> allUsers;

 void loadUsers() {
    allUsers.clear();
    ifstream file(USERS_FILE);
    if (!file.is_open()) {
        cout << "[DEBUG] Could not open USERS_FILE: " << USERS_FILE << "\n";
        return;
    }
    
    string line;
    int lineCount = 0;
    
    while (getline(file, line)) {
        if (line.empty()) continue;
        
        lineCount++;
        
        stringstream ss(line);
        string token;
        vector<string> tokens;
        
        while (getline(ss, token, '|')) {
            tokens.push_back(trim(token));
        }
        
        // File format: id|name|email|phone|password|age|cleanliness|sleepSchedule|studyHabits|socialLevel|description|status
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
                cout << "[DEBUG] Error parsing line " << lineCount << "\n";
                continue;
            }
        } else {
            cout << "[DEBUG] Line " << lineCount << " has " << tokens.size() 
                 << " tokens (expected 12)\n";
        }
    }
    
    file.close();
}
    // Calculate compatibility score (from synopsis formula)
    double calculateCompatibility(const User& u1, const User& u2) {
        double score = 0;
        
        // Cleanliness (25%)
        double cleanDiff = abs(u1.cleanliness - u2.cleanliness);
        score += (10 - cleanDiff) * 2.5;
        
        // Sleep schedule (20%)
        double sleepDiff = abs(u1.sleepSchedule - u2.sleepSchedule);
        score += (10 - sleepDiff) * 2.0;
        
        // Study habits (20%)
        double studyDiff = abs(u1.studyHabits - u2.studyHabits);
        score += (10 - studyDiff) * 2.0;
        
        // Social level (35%)
        double socialDiff = abs(u1.socialLevel - u2.socialLevel);
        score += (10 - socialDiff) * 3.5;
        
        return score;
    }
    
    void displayMatch(const Match& m, int rank) {
        cout << "\n--------------------------------------------------------------------------------\n";
        cout << "RANK #" << rank << " - Compatibility: " << fixed << setprecision(1) 
             << m.score << "%\n";
        cout << "ID: " << m.user.id << " | Name: " << m.user.name << " | Age: " << m.user.age << "\n";
        cout << "Email: " << m.user.email << "\n";
        cout << "Phone: " << m.user.phone << "\n";
        cout << "Preferences: Clean=" << m.user.cleanliness 
             << " | Sleep=" << m.user.sleepSchedule
             << " | Study=" << m.user.studyHabits
             << " | Social=" << m.user.socialLevel << "\n";
        cout << "Description: " << m.user.description << "\n";
        cout << "--------------------------------------------------------------------------------\n";
    }
    
public:

  void findTopMatches(const User& currentUser) {
    loadUsers();
    
    cout << "\n[DEBUG] Total APPROVED users loaded: " << allUsers.size() << "\n";
    cout << "[DEBUG] Current user ID: " << currentUser.id << "\n";
    
    // Show all approved users for debugging
    cout << "[DEBUG] Available users:\n";
    for (int i = 0; i < allUsers.size(); i++) {
        cout << "  - ID " << allUsers[i].id << ": " << allUsers[i].name 
             << " (status: " << allUsers[i].status << ")\n";
    }
    
    priority_queue<Match> maxHeap;
    
    // Calculate compatibility with all users and add to heap
    for (const User& user : allUsers) {
        if (user.id != currentUser.id) {
            Match m;
            m.user = user;
            m.score = calculateCompatibility(currentUser, user);
            maxHeap.push(m);
            
            cout << "[DEBUG] Added user " << user.id << " with score " 
                 << fixed << setprecision(1) << m.score << "\n";
        }
    }
    
    cout << "[DEBUG] Total matches in heap: " << maxHeap.size() << "\n\n";
    
    if (maxHeap.empty()) {
        cout << "\nNo users available for matching.\n";
        cout << "Make sure there are other APPROVED users in the system.\n";
        pause();
        return;
    }
    
    cout << "\n================================================================================\n";
    cout << "              YOUR TOP MATCHES (Max Heap - Best First)\n";
    cout << "================================================================================\n";
    
    int rank = 1;
    int count = 0;
    
    while (!maxHeap.empty() && count < 10) {
        Match m = maxHeap.top();
        maxHeap.pop();
        
        displayMatch(m, rank);
        rank++;
        count++;
        
        if (count % 3 == 0 && !maxHeap.empty() && count < 10) {
            cout << "\n[Press Enter for more...]";
            cin.get();
        }
    }
    
    pause();
}

    // Send match interest
    void sendMatchRequest(int senderId, const string& senderName) {
        cout << "\n=== SEND MATCH REQUEST ===\n";
        
        string idStr;
        cout << "\nEnter User ID you want to connect with: ";
        getline(cin, idStr);
        
        if (!isValidInt(idStr)) {
            cout << "\nInvalid ID!\n";
            pause();
            return;
        }
        
        int receiverId = stoi(idStr);
        
        // Check if receiver exists and is approved
        loadUsers();
        bool found = false;
        string receiverName;
        
        for (const User& user : allUsers) {
            if (user.id == receiverId) {
                found = true;
                receiverName = user.name;
                break;
            }
        }
        
        if (!found) {
            cout << "\nUser ID not found!\n";
            pause();
            return;
        }
        
        if (receiverId == senderId) {
            cout << "\nCannot send request to yourself!\n";
            pause();
            return;
        }
        
        // Save request to file
        ofstream file(MATCH_REQUESTS_FILE, ios::app);
        if (!file.is_open()) {
            cout << "Error opening match requests file!\n";
            pause();
            return;
        }
        
        file << senderId << "|" << receiverId << "|PENDING|" 
             << senderName << "|" << receiverName << endl;
        file.flush();
        file.close();
        
        cout << "\nMatch request sent to " << receiverName << "!\n";
        cout << "They will be notified about your interest.\n";
        pause();
    }   
         // View received match requests WITH ACCEPT/REJECT functionality - FIXED
void viewMyRequests(int currentUserId) {
    ifstream file(MATCH_REQUESTS_FILE);
    if (!file.is_open()) {
        cout << "\nNo match requests file found.\n";
        pause();
        return;
    }
    
    vector<MatchRequest> myRequests;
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
                
                // Only show requests where current user is receiver
                if (req.receiverId == currentUserId) {
                    myRequests.push_back(req);
                }
            } catch (...) {
                continue;
            }
        }
    }
    
    file.close();
    
    if (myRequests.empty()) {
        cout << "\nNo match requests received.\n";
        pause();
        return;
    }
    
    cout << "\n================================================================================\n";
    cout << "                    YOUR MATCH REQUESTS RECEIVED\n";
    cout << "================================================================================\n\n";
    
    for (int i = 0; i < myRequests.size(); i++) {
        cout << (i+1) << ". From: " << myRequests[i].senderName 
             << " (ID: " << myRequests[i].senderId << ")"
             << " - Status: " << myRequests[i].status << "\n";
    }
    
    cout << "\n================================================================================\n";
    cout << "\nEnter request number to respond (0 to go back): ";
    
    string choice;
    getline(cin, choice);
    
    if (!isValidInt(choice)) {
        return;
    }
    
    int requestNum = stoi(choice);
    
    if (requestNum <= 0 || requestNum > myRequests.size()) {
        return;
    }
    
    MatchRequest selectedRequest = myRequests[requestNum - 1];
    
    // If request is already accepted/rejected, don't allow change
    if (selectedRequest.status != "PENDING") {
        cout << "\nThis request has already been " << selectedRequest.status << ".\n";
        pause();
        return;
    }
    
    cout << "\n--- RESPOND TO REQUEST FROM: " << selectedRequest.senderName << " ---\n";
    cout << "1. Accept\n";
    cout << "2. Reject\n";
    cout << "3. Cancel\n";
    cout << "\nChoice: ";
    
    string action;
    getline(cin, action);
    
    if (!isValidInt(action)) return;
    int actionChoice = stoi(action);
    
    if (actionChoice == 3) return;
    if (actionChoice != 1 && actionChoice != 2) return;
    
    string newStatus = (actionChoice == 1) ? "ACCEPTED" : "REJECTED";
    
    // Update the MATCH_REQUESTS_FILE
    ifstream readFile(MATCH_REQUESTS_FILE);
    if (!readFile.is_open()) {
        cout << "\nError reading match requests file!\n";
        pause();
        return;
    }
    
    vector<string> allLines;
    string readLine;
    
    while (getline(readFile, readLine)) {
        if (readLine.empty()) {
            allLines.push_back(readLine);
            continue;
        }
        
        stringstream ss(readLine);
        string token;
        vector<string> tokens;
        
        while (getline(ss, token, '|')) {
            tokens.push_back(trim(token));
        }
        
        if (tokens.size() >= 5) {
            try {
                int senderId = stoi(tokens[0]);
                int receiverId = stoi(tokens[1]);
                
                // Check if this is the request we're updating
                if (senderId == selectedRequest.senderId && 
                    receiverId == selectedRequest.receiverId &&
                    tokens[2] == "PENDING") {
                    
                    // Update status
                    tokens[2] = newStatus;
                }
                
                // Reconstruct line
                string updatedLine = "";
                for (int i = 0; i < tokens.size(); i++) {
                    updatedLine += tokens[i];
                    if (i < tokens.size() - 1) updatedLine += "|";
                }
                allLines.push_back(updatedLine);
            } catch (...) {
                allLines.push_back(readLine);
            }
        } else {
            allLines.push_back(readLine);
        }
    }
    
    readFile.close();
    
    // Write back to file
    ofstream writeFile(MATCH_REQUESTS_FILE);
    if (!writeFile.is_open()) {
        cout << "\nError writing to match requests file!\n";
        pause();
        return;
    }
    
    for (const string& line : allLines) {
        writeFile << line << "\n";
    }
    
    writeFile.flush();
    writeFile.close();
    
    // If accepted, also add to MATCHES_FILE with proper formatting
    if (actionChoice == 1) {
        // Get current date (simple format)
        time_t now = time(0);
        tm* timeinfo = localtime(&now);
        char buffer[11];
        strftime(buffer, sizeof(buffer), "%Y-%m-%d", timeinfo);
        string matchDate = string(buffer);
        
        ofstream matchFile(MATCHES_FILE, ios::app);
        if (matchFile.is_open()) {
            // Write ONLY 3 fields: user1Id|user2Id|date
            matchFile << selectedRequest.senderId << "|"
                      << selectedRequest.receiverId << "|"
                      << matchDate << "\n";
            matchFile.flush();
            matchFile.close();
        }
    }
    
    cout << "\nRequest " << newStatus << "!\n";
    pause();
}
 
    // View sent match requests
    void viewMySentRequests(int currentUserId, const string& currentUserName) {
        ifstream file(MATCH_REQUESTS_FILE);
        if (!file.is_open()) {
            cout << "\nNo match requests file found.\n";
            pause();
            return;
        }
        
        vector<MatchRequest> sentRequests;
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
                    
                    // Only show requests where current user is sender
                    if (req.senderId == currentUserId) {
                        sentRequests.push_back(req);
                    }
                } catch (...) {
                    continue;
                }
            }
        }
        
        file.close();
        
        if (sentRequests.empty()) {
            cout << "\nNo match requests sent yet.\n";
            pause();
            return;
        }
        
        cout << "\n================================================================================\n";
        cout << "                    YOUR SENT MATCH REQUESTS\n";
        cout << "================================================================================\n\n";
        
        for (int i = 0; i < sentRequests.size(); i++) {
            cout << (i+1) << ". To: " << sentRequests[i].receiverName 
                 << " (ID: " << sentRequests[i].receiverId << ")"
                 << " - Status: " << sentRequests[i].status << "\n";
        }
        
        cout << "\n================================================================================\n";
        pause();
    }
    // Unmatch a user (change ACCEPTED status back to REJECTED)
void unmatchUser(int currentUserId, int matchUserId) {
    // Read all match requests
    ifstream readFile(MATCH_REQUESTS_FILE);
    if (!readFile.is_open()) {
        cout << "\nError reading match requests file!\n";
        pause();
        return;
    }
    
    vector<string> allLines;
    string line;
    bool found = false;
    
    while (getline(readFile, line)) {
        if (line.empty()) {
            allLines.push_back(line);
            continue;
        }
        
        stringstream ss(line);
        string token;
        vector<string> tokens;
        
        while (getline(ss, token, '|')) {
            tokens.push_back(trim(token));
        }
        
        if (tokens.size() >= 5) {
            try {
                int senderId = stoi(tokens[0]);
                int receiverId = stoi(tokens[1]);
                string status = tokens[2];
                
                // Check if this is the match we want to unmatch
                if (status == "ACCEPTED" &&
                    ((senderId == currentUserId && receiverId == matchUserId) ||
                     (senderId == matchUserId && receiverId == currentUserId))) {
                    
                    // Change status to UNMATCHED or REJECTED
                    tokens[2] = "UNMATCHED";
                    found = true;
                }
                
                // Reconstruct line
                string updatedLine = "";
                for (int i = 0; i < tokens.size(); i++) {
                    updatedLine += tokens[i];
                    if (i < tokens.size() - 1) updatedLine += "|";
                }
                allLines.push_back(updatedLine);
            } catch (...) {
                allLines.push_back(line);
            }
        } else {
            allLines.push_back(line);
        }
    }
    
    readFile.close();
    
    if (!found) {
        cout << "\nMatch not found!\n";
        pause();
        return;
    }
    
    // Write back to file
    ofstream writeFile(MATCH_REQUESTS_FILE);
    if (!writeFile.is_open()) {
        cout << "\nError writing to match requests file!\n";
        pause();
        return;
    }
    
    for (const string& l : allLines) {
        writeFile << l << "\n";
    }
    
    writeFile.flush();
    writeFile.close();
    
    cout << "\nMatch removed successfully!\n";
    pause();
}
    // View all confirmed matches with options to view info or unmatch
void viewConfirmedMatches(int currentUserId) {
    ifstream file(MATCH_REQUESTS_FILE);
    if (!file.is_open()) {
        cout << "\nNo match requests file found.\n";
        pause();
        return;
    }
    
    vector<MatchRequest> confirmedMatches;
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
                
                // Show matches where current user is either sender or receiver AND status is ACCEPTED
                if (req.status == "ACCEPTED" && 
                    (req.receiverId == currentUserId || req.senderId == currentUserId)) {
                    confirmedMatches.push_back(req);
                }
            } catch (...) {
                continue;
            }
        }
    }
    
    file.close();
    
    if (confirmedMatches.empty()) {
        cout << "\nNo confirmed matches yet.\n";
        cout << "Keep sending requests to find your perfect roommate!\n";
        pause();
        return;
    }
    
    cout << "\n================================================================================\n";
    cout << "                     YOUR CONFIRMED MATCHES\n";
    cout << "================================================================================\n\n";
    cout << "Total: " << confirmedMatches.size() << " confirmed match(es)\n\n";
    
    // Display list of confirmed matches
    vector<int> matchIds;
    vector<string> matchNames;
    
    for (int i = 0; i < confirmedMatches.size(); i++) {
        string matchName;
        int matchId;
        
        // Determine if current user is sender or receiver
        if (confirmedMatches[i].senderId == currentUserId) {
            matchName = confirmedMatches[i].receiverName;
            matchId = confirmedMatches[i].receiverId;
        } else {
            matchName = confirmedMatches[i].senderName;
            matchId = confirmedMatches[i].senderId;
        }
        
        matchIds.push_back(matchId);
        matchNames.push_back(matchName);
        
        cout << (i+1) << ". " << matchName << " (ID: " << matchId << ")\n";
    }
    
    cout << "\n================================================================================\n";
    cout << "Enter match number (0 to go back): ";
    
    string choice;
    getline(cin, choice);
    
    if (!isValidInt(choice)) {
        return;
    }
    
    int matchNum = stoi(choice);
    
    if (matchNum <= 0 || matchNum > confirmedMatches.size()) {
        return;
    }
    
    int selectedMatchId = matchIds[matchNum - 1];
    
    // Load user profile
    ifstream userFile(USERS_FILE);
    if (!userFile.is_open()) {
        cout << "\nError loading user data.\n";
        pause();
        return;
    }
    
    User matchedUser;
    bool found = false;
    string userLine;
    
    while (getline(userFile, userLine)) {
        if (userLine.empty()) continue;
        
        stringstream ss(userLine);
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
                
                if (user.id == selectedMatchId) {
                    matchedUser = user;
                    found = true;
                    break;
                }
            } catch (...) {
                continue;
            }
        }
    }
    
    userFile.close();
    
    if (!found) {
        cout << "\nError loading matched user profile.\n";
        pause();
        return;
    }
    
    // Main interaction loop
    while (true) {
        cout << "\n================================================================================\n";
        cout << "                     CONFIRMED MATCH - " << matchedUser.name << "\n";
        cout << "================================================================================\n\n";
        
        cout << "1. VIEW FULL PROFILE\n";
        cout << "2. UNMATCH\n";
        cout << "3. GO BACK\n";
        cout << "\nChoice: ";
        
        string action;
        getline(cin, action);
        
        if (!isValidInt(action)) continue;
        
        int actionChoice = stoi(action);
        
        if (actionChoice == 1) {
            // Display full profile
            cout << "\n================================================================================\n";
            cout << "                          FULL PROFILE\n";
            cout << "================================================================================\n\n";
            
            cout << "Name: " << matchedUser.name << "\n";
            cout << "ID: " << matchedUser.id << "\n";
            cout << "Age: " << matchedUser.age << "\n\n";
            
            cout << "CONTACT INFORMATION:\n";
            cout << "Email: " << matchedUser.email << "\n";
            cout << "Phone: " << matchedUser.phone << "\n\n";
            
            cout << "PREFERENCES:\n";
            cout << "Cleanliness:    " << matchedUser.cleanliness << "/10\n";
            cout << "Sleep Schedule: " << matchedUser.sleepSchedule << "/10 (1=early bird, 10=night owl)\n";
            cout << "Study Habits:   " << matchedUser.studyHabits << "/10 (1=quiet, 10=group study)\n";
            cout << "Social Level:   " << matchedUser.socialLevel << "/10 (1=introvert, 10=extrovert)\n\n";
            
            cout << "ABOUT THEM:\n";
            cout << matchedUser.description << "\n";
            
            cout << "\n================================================================================\n";
            cout << "Press Enter to continue...";
            cin.get();
            
        } else if (actionChoice == 2) {
            // Unmatch
            cout << "\nUnmatch from " << matchedUser.name << "? (y/n): ";
            string confirm;
            getline(cin, confirm);
            
            if (confirm == "y" || confirm == "Y") {
                unmatchUser(currentUserId, selectedMatchId);
                cout << "\nReturning to match list...\n";
                pause();
                return;
            }
            
        } else if (actionChoice == 3) {
            return;
        }
    }
}
};

// ============================================================================
// MAIN FUNCTION FOR USER SYSTEM
// ============================================================================
int main() {
    RegistrationModule registration;
    UserProfileModule userProfile;
    MatchingModule matching;
    
    while (true) {
        cout << "\n================================================================================\n";
        cout << "                 ROOMMATE FINDER - STUDENT PORTAL\n";
        cout << "================================================================================\n\n";
        
        if (!userProfile.getLoginStatus()) {
            // NOT LOGGED IN MENU
            cout << "1. Register New Account\n";
            cout << "2. Login to Existing Account\n";
            cout << "3. Exit\n";
            cout << "\nChoice: ";
            
            string choiceStr;
            getline(cin, choiceStr);
            
            if (!isValidInt(choiceStr)) continue;
            int choice = stoi(choiceStr);
            
            if (choice == 1) {
                registration.registerNewUser();
            } else if (choice == 2) {
                userProfile.login();
            } else if (choice == 3) {
                cout << "\nThank you for using Roommate Finder!\n";
                break;
            }
        } else {
            // LOGGED IN MENU
            cout << "1. View My Profile\n";
            cout << "2. Browse All Users (BST - Alphabetically)\n";
            cout << "3. Find My Top Matches (Heap - Best First)\n";
            cout << "4. Send Match Request\n";
            cout << "5. View Received Match Requests\n";
            cout << "6. View My Sent Requests\n";
            cout << "7. View Confirmed Matches\n";
            cout << "8. Logout\n";
            cout << "\nChoice: ";
            
            string choiceStr;
            getline(cin, choiceStr);
            
            if (!isValidInt(choiceStr)) continue;
            int choice = stoi(choiceStr);
            
            switch(choice) {
                case 1:
                    userProfile.viewMyProfile();
                    break;
                case 2:
                    userProfile.browseAllUsers();
                    break;
                case 3:
                    matching.findTopMatches(userProfile.getCurrentUser());
                    break;
                case 4:
                    matching.sendMatchRequest(userProfile.getCurrentUserId(), 
                                            userProfile.getCurrentUser().name);
                    break;
                case 5:
                    matching.viewMyRequests(userProfile.getCurrentUserId());
                    break;
                case 6:
                    matching.viewMySentRequests(userProfile.getCurrentUserId(),
                                               userProfile.getCurrentUser().name);
                    break;
                case 7:
                    matching.viewConfirmedMatches(userProfile.getCurrentUserId());
                    break;
                case 8:
                    cout << "\nLogged out successfully!\n";
                    pause();
                    return 0;
            }
        }
    }
    
    return 0;
}