#include <iostream>
#include <unordered_map>
#include <vector>
#include <queue>
#include <stack>
#include <string>
#include <fstream>
#include <algorithm>
#include <limits>
#include <iomanip>

using namespace std;

// Console width for formatting
const int CONSOLE_WIDTH = 60; 

// Simple clear screen function
void clearScreen() {
#ifdef _WIN32
    system("CLS");
#else
    system("clear");
#endif
}

// ==============================================
//                  JOB PORTAL
// ==============================================

class Job {
public:
    int jobId;
    string title;
    string company;
    string location;
    string description;
    string minQualification;
    vector<string> requiredSkills;
};

class User {
public:
    string username;
    string password;
    string qualification;
    int experience;
    vector<string> skills;
    vector<int> appliedJobs;
    stack<int> applicationHistory;
};

class Application {
public:
    string username;
    int jobId;
    int matchScore;

    bool operator<(const Application& other) const {
        return matchScore < other.matchScore;
    }
};

class JobPortal {
private:
    unordered_map<string, User> users;
    unordered_map<int, Job> jobs;
    priority_queue<Application> applications;
    int nextJobId = 1;
    const vector<string> ALL_SKILLS = {
        "C++", "Java", "Python", "JavaScript", "SQL",
        "HTML/CSS", "React", "Angular", "Node.js", "Machine Learning",
        "Data Analysis", "AWS", "Docker", "Git", "Linux"
    };

    void loadJobsFromFile();
    void saveJobsToFile();
    void loadUsersFromFile();
    void saveUsersToFile();
    int calculateMatchScore(const User& user, const Job& job);

    void printBoxed(const string& text, int width = CONSOLE_WIDTH) {
        string indent = "\t\t"; 
        string border(width, '=');
        string emptyLine = "=" + string(width - 2, ' ') + "=";

        int textWidth = width - 4; 
        string centeredText = text;
        if (text.length() > textWidth) {
            centeredText = text.substr(0, textWidth);
        }

        int padding = (textWidth - centeredText.length()) / 2;
        string textLine = "= " + string(padding, ' ') + centeredText +
                         string(textWidth - centeredText.length() - padding, ' ') + " =";

        cout << indent << border << "\n"
             << indent << emptyLine << "\n"
             << indent << textLine << "\n"
             << indent << emptyLine << "\n"
             << indent << border << "\n\n";
    }

public:
    JobPortal();

    void showMainHeader() {
        cout << "\n\n";
        printBoxed("O N L I N E   J O B   P O R T A L");
    }

    void showSectionHeader(const string& title) {
        cout << "\n";
        printBoxed(title);
    }

    void showSuccessMessage(const string& message) {
        cout << "\n\t\t\t" << message << "\n" << endl;
    }

    void showErrorMessage(const string& message) {
        cout << "\n\t\t\t" << message << "\n" << endl;
    }

    void registerUser();
    void loginUser();
    void adminLogin();
    void postJob();
    void viewJobs();
    void applyToJob(string username);
    void viewApplications();
    void deleteJob();
    void changePassword(string username);
    void searchJobByTitle();
    void viewAppliedJobs(string username);
    void undoLastApplication(string username);
    void saveAllData();
    void suggestJobs(string username);
    void userMenu(string username);
    void adminMenu();
};

// ==============================================
//               CORE FUNCTIONALITY
// ==============================================

JobPortal::JobPortal() {
    loadJobsFromFile();
    loadUsersFromFile();
}

void JobPortal::loadJobsFromFile() {
    ifstream inFile("jobs.txt");
    if (!inFile) return;

    Job job;
    string skill;
    int skillCount;

    while (inFile >> job.jobId) {
        inFile.ignore(numeric_limits<streamsize>::max(), '\n');
        getline(inFile, job.title);
        getline(inFile, job.company);
        getline(inFile, job.location);
        getline(inFile, job.minQualification);
        getline(inFile, job.description);

        inFile >> skillCount;
        inFile.ignore(numeric_limits<streamsize>::max(), '\n');
        job.requiredSkills.clear();
        for (int i = 0; i < skillCount; i++) {
            getline(inFile, skill);
            if (!skill.empty()) {
                job.requiredSkills.push_back(skill);
            }
        }

        jobs[job.jobId] = job;
        if (job.jobId >= nextJobId) {
            nextJobId = job.jobId + 1;
        }
    }
    inFile.close();
}

void JobPortal::saveJobsToFile() {
    ofstream outFile("jobs.txt");
    if (!outFile) {
        showErrorMessage("Error: Could not save jobs file.");
        return;
    }
    for (const auto& pair : jobs) {
        const Job& job = pair.second;
        outFile << job.jobId << "\n"
                << job.title << "\n"
                << job.company << "\n"
                << job.location << "\n"
                << job.minQualification << "\n"
                << job.description << "\n"
                << job.requiredSkills.size() << "\n";

        for (const auto& skill : job.requiredSkills) {
            outFile << skill << "\n";
        }
    }
    outFile.close();
}

void JobPortal::loadUsersFromFile() {
    ifstream inFile("users.txt");
    if (!inFile) return;

    User user;
    string skill;
    int skillCount, appliedCount;
    string line;

    while (getline(inFile, user.username)) {
        if (user.username.empty()) break;
        getline(inFile, user.password);
        getline(inFile, user.qualification);
        inFile >> user.experience;
        inFile.ignore(numeric_limits<streamsize>::max(), '\n');

        inFile >> skillCount;
        inFile.ignore(numeric_limits<streamsize>::max(), '\n');
        user.skills.clear();
        for (int i = 0; i < skillCount; i++) {
            getline(inFile, skill);
            if (!skill.empty()) {
                user.skills.push_back(skill);
            }
        }

        inFile >> appliedCount;
        inFile.ignore(numeric_limits<streamsize>::max(), '\n');
        user.appliedJobs.clear();
        for (int i = 0; i < appliedCount; i++) {
            int jobId;
            inFile >> jobId;
            user.appliedJobs.push_back(jobId);
        }
        inFile.ignore(numeric_limits<streamsize>::max(), '\n');

        users[user.username] = user;
    }
    inFile.close();
}

void JobPortal::saveUsersToFile() {
    ofstream outFile("users.txt");
    if (!outFile) {
        showErrorMessage("Error: Could not save users file.");
        return;
    }
    for (const auto& pair : users) {
        const User& user = pair.second;
        outFile << user.username << "\n"
                << user.password << "\n"
                << user.qualification << "\n"
                << user.experience << "\n"
                << user.skills.size() << "\n";

        for (const auto& skill : user.skills) {
            outFile << skill << "\n";
        }

        outFile << user.appliedJobs.size() << "\n";
        for (int jobId : user.appliedJobs) {
            outFile << jobId << " ";
        }
        outFile << "\n";
    }
    outFile.close();
}

int JobPortal::calculateMatchScore(const User& user, const Job& job) {
    int score = 0;

    vector<string> qualifications = {"Matric", "Intermediate", "Bachelor's", "Master's", "PhD"};
    auto userQual = find(qualifications.begin(), qualifications.end(), user.qualification);
    auto jobQual = find(qualifications.begin(), qualifications.end(), job.minQualification);

    if (userQual >= jobQual) {
        score += 30;
    } else {
        score += 10;
    }

    if (user.experience >= 2) {
        score += 20;
    } else {
        score += 10;
    }

    int matchedSkills = 0;
    for (const auto& skill : user.skills) {
        if (find(job.requiredSkills.begin(), job.requiredSkills.end(), skill) != job.requiredSkills.end()) {
            matchedSkills++;
        }
    }

    if (!job.requiredSkills.empty()) {
        score += 50 * matchedSkills / job.requiredSkills.size();
    }

    return score;
}

void JobPortal::registerUser() {
    showSectionHeader("USER REGISTRATION");

    User newUser;
    cout << "\t\t\tEnter username: ";
    cin >> newUser.username;

    if (users.find(newUser.username) != users.end()) {
        showErrorMessage("Username already exists!");
        return;
    }

    cout << "\t\t\tEnter password: ";
    cin >> newUser.password;

    showSectionHeader("QUALIFICATION DETAILS");
    cout << "\t\t\tSelect your highest qualification:\n";
    cout << "\t\t\t1. Matric\n\t\t\t2. Intermediate\n\t\t\t3. Bachelor's\n\t\t\t4. Master's\n\t\t\t5. PhD\n";
    cout << "\t\t\tEnter choice (1-5): ";
    int qualChoice;
    cin >> qualChoice;
    if (qualChoice < 1 || qualChoice > 5) {
        showErrorMessage("Invalid qualification choice!");
        return;
    }
    vector<string> qualifications = {"Matric", "Intermediate", "Bachelor's", "Master's", "PhD"};
    newUser.qualification = qualifications[qualChoice - 1];

    cout << "\t\t\tEnter your work experience in years (2-30): ";
    cin >> newUser.experience;
    if (newUser.experience < 2 || newUser.experience > 30) {
        showErrorMessage("Experience must be between 2 and 30 years!");
        return;
    }

    showSectionHeader("SKILLS SELECTION");
    cout << "\t\t\tSelect skills from the list (enter numbers, 0 to finish):\n";
    for (int i = 0; i < (int)ALL_SKILLS.size(); i++) {
        cout << "\t\t\t" << i + 1 << ". " << ALL_SKILLS[i] << "\n";
    }

    int skillChoice;
    while (true) {
        cout << "\t\t\tEnter skill number (0 to finish): ";
        cin >> skillChoice;
        if (cin.fail()) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            showErrorMessage("Invalid input. Please enter a number.");
            continue;
        }
        if (skillChoice == 0) break;
        if (skillChoice > 0 && skillChoice <= (int)ALL_SKILLS.size()) {
            if (find(newUser.skills.begin(), newUser.skills.end(), ALL_SKILLS[skillChoice - 1]) == newUser.skills.end()) {
                newUser.skills.push_back(ALL_SKILLS[skillChoice - 1]);
            } else {
                showErrorMessage("Skill already selected!");
            }
        } else {
            showErrorMessage("Invalid skill number!");
        }
    }

    users[newUser.username] = newUser;
    saveUsersToFile();
    showSuccessMessage("Registration successful!");
}

void JobPortal::loginUser() {
    showSectionHeader("USER LOGIN");

    string uname, pass;
    cout << "\t\t\tUsername: ";
    cin >> uname;
    cout << "\t\t\tPassword: ";
    cin >> pass;

    if (users.find(uname) != users.end() && users[uname].password == pass) {
        showSuccessMessage("Login successful!");
        userMenu(uname);
    } else {
        showErrorMessage("Invalid username or password!");
    }
}

void JobPortal::adminLogin() {
    showSectionHeader("ADMIN LOGIN");

    string uname, pass;
    cout << "\t\t\tAdmin Username: ";
    cin >> uname;
    cout << "\t\t\tPassword: ";
    cin >> pass;

    if (uname == "admin" && pass == "admin123") {
        showSuccessMessage("Admin login successful!");
        adminMenu();
    } else {
        showErrorMessage("Invalid admin credentials!");
    }
}

void JobPortal::postJob() {
    showSectionHeader("POST NEW JOB");

    Job newJob;
    newJob.jobId = nextJobId++;

    cout << "\t\t\tEnter job title: ";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    getline(cin, newJob.title);
    if (newJob.title.empty()) {
        showErrorMessage("Job title cannot be empty!");
        return;
    }

    cout << "\t\t\tEnter company name: ";
    getline(cin, newJob.company);
    if (newJob.company.empty()) {
        showErrorMessage("Company name cannot be empty!");
        return;
    }

    cout << "\t\t\tEnter job location: ";
    getline(cin, newJob.location);
    if (newJob.location.empty()) {
        showErrorMessage("Location cannot be empty!");
        return;
    }

    cout << "\t\t\tSelect minimum qualification required:\n";
    cout << "\t\t\t1. Matric\n\t\t\t2. Intermediate\n\t\t\t3. Bachelor's\n\t\t\t4. Master's\n\t\t\t5. PhD\n";
    cout << "\t\t\tEnter choice (1-5): ";
    int qualChoice;
    cin >> qualChoice;
    if (qualChoice < 1 || qualChoice > 5) {
        showErrorMessage("Invalid qualification choice!");
        return;
    }
    vector<string> qualifications = {"Matric", "Intermediate", "Bachelor's", "Master's", "PhD"};
    newJob.minQualification = qualifications[qualChoice - 1];

    cout << "\t\t\tEnter job description: ";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    getline(cin, newJob.description);
    if (newJob.description.empty()) {
        showErrorMessage("Description cannot be empty!");
        return;
    }

    cout << "\t\t\tSelect required skills (enter numbers, 0 to finish):\n";
    for (int i = 0; i < (int)ALL_SKILLS.size(); i++) {
        cout << "\t\t\t" << i + 1 << ". " << ALL_SKILLS[i] << "\n";
    }

    int skillChoice;
    while (true) {
        cout << "\t\t\tEnter skill number (0 to finish): ";
        cin >> skillChoice;
        if (cin.fail()) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            showErrorMessage("Invalid input. Please enter a number.");
            continue;
        }
        if (skillChoice == 0) break;
        if (skillChoice > 0 && skillChoice <= (int)ALL_SKILLS.size()) {
            if (find(newJob.requiredSkills.begin(), newJob.requiredSkills.end(), ALL_SKILLS[skillChoice - 1]) == newJob.requiredSkills.end()) {
                newJob.requiredSkills.push_back(ALL_SKILLS[skillChoice - 1]);
            } else {
                showErrorMessage("Skill already selected!");
            }
        } else {
            showErrorMessage("Invalid skill number!");
        }
    }

    jobs[newJob.jobId] = newJob;
    saveJobsToFile();
    showSuccessMessage("Job posted successfully with ID: " + to_string(newJob.jobId));
}

void JobPortal::viewJobs() {
    showSectionHeader("AVAILABLE JOBS");
    if (jobs.empty()) {
        cout << "\t\t\tNo jobs available at the moment.\n\n";
        return;
    }

    int count = 0;
    const int JOBS_PER_PAGE = 3;

    vector<int> jobIds;
    jobIds.reserve(jobs.size());
    for (const auto& pair : jobs) {
        jobIds.push_back(pair.first);
    }
    sort(jobIds.begin(), jobIds.end());

    auto it = jobIds.begin();
    
    while (it != jobIds.end()) {
        for (int i = 0; i < JOBS_PER_PAGE && it != jobIds.end(); i++, it++) {
            const Job& job = jobs[*it];
            cout << "\t\t\tJOB ID:      " << job.jobId << "\n";
            cout << "\t\t\tTITLE:       " << job.title << "\n";
            cout << "\t\t\tCOMPANY:     " << job.company << "\n";
            cout << "\t\t\tLOCATION:    " << job.location << "\n";
            cout << "\t\t\tQUALIFICATION REQUIRED: " << job.minQualification << "\n";

            cout << "\t\t\tREQUIRED SKILLS: ";
            if (job.requiredSkills.empty()) {
                cout << "None";
            } else {
                for (size_t j = 0; j < job.requiredSkills.size(); j++) {
                    cout << job.requiredSkills[j];
                    if (j != job.requiredSkills.size() - 1) cout << ", ";
                }
            }

            cout << "\n\t\t\tDESCRIPTION: " << job.description << "\n\n";
            cout << "\t\t\t" << string(50, '-') << "\n";
            count++;
        }

        if (it != jobIds.end()) {
            cout << "\n\t\t\tDisplayed " << count << " of " << jobs.size() << " jobs.\n";
            cout << "\t\t\tPress Enter to continue or 'q' to quit...";

            string input;
            getline(cin.ignore(numeric_limits<streamsize>::max(), '\n'), input);
            if (input == "q" || input == "Q") {
                break;
            }
            showSectionHeader("AVAILABLE JOBS (CONTINUED)");
        }
    }
    cout << "\n\t\t\tTotal jobs displayed: " << count << "\n\n";
}

void JobPortal::applyToJob(string username) {
    showSectionHeader("APPLY TO JOB");

    int jobId;
    cout << "\t\t\tEnter Job ID to apply: ";
    cin >> jobId;

    if (cin.fail() || jobs.find(jobId) == jobs.end()) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        showErrorMessage("Invalid Job ID!");
        return;
    }

    if (find(users[username].appliedJobs.begin(), users[username].appliedJobs.end(), jobId)
        != users[username].appliedJobs.end()) {
        showErrorMessage("You've already applied to this job!");
        return;
    }

    Application app;
    app.username = username;
    app.jobId = jobId;
    app.matchScore = calculateMatchScore(users[username], jobs[jobId]);

    applications.push(app);
    users[username].appliedJobs.push_back(jobId);
    users[username].applicationHistory.push(jobId);
    saveUsersToFile();

    cout << "\n\t\t\tAPPLICATION DETAILS:\n";
    cout << "\t\t\tJob ID: " << jobId << "\n";
    cout << "\t\t\tTitle: " << jobs[jobId].title << "\n";
    cout << "\t\t\tCompany: " << jobs[jobId].company << "\n";
    cout << "\t\t\tYour Match Score: " << app.matchScore << "/100\n";
    showSuccessMessage("Application submitted successfully!");
}

void JobPortal::suggestJobs(string username) {
    showSectionHeader("JOB SUGGESTIONS FOR YOU");
    if (jobs.empty()) {
        cout << "\t\t\tNo jobs available to suggest.\n\n";
        return;
    }

    vector<pair<int, int>> jobScores;
    for (const auto& pair : jobs) {
        const Job& job = pair.second;
        if (find(users[username].appliedJobs.begin(),
                 users[username].appliedJobs.end(), job.jobId) == users[username].appliedJobs.end()) {
            int score = calculateMatchScore(users[username], job);
            jobScores.emplace_back(job.jobId, score);
        }
    }

    sort(jobScores.begin(), jobScores.end(),
         [](const pair<int, int>& a, const pair<int, int>& b) {
             return a.second > b.second;
         });

    int count = 0;
    for (const auto& js : jobScores) {
        if (count >= 5) break;
        const Job& job = jobs[js.first];
        cout << "\t\t\tJOB ID:      " << job.jobId << "\n";
        cout << "\t\t\tTITLE:       " << job.title << "\n";
        cout << "\t\t\tCOMPANY:     " << job.company << "\n";
        cout << "\t\t\tMATCH SCORE: " << js.second << "/100\n";
        cout << "\t\t\tQUALIFICATION REQUIRED: " << job.minQualification << "\n";
        cout << "\t\t\tREQUIRED SKILLS: ";
        if (job.requiredSkills.empty()) {
            cout << "None";
        } else {
            for (size_t j = 0; j < job.requiredSkills.size(); j++) {
                cout << job.requiredSkills[j];
                if (j != job.requiredSkills.size() - 1) cout << ", ";
            }
        }
        cout << "\n\t\t\tDESCRIPTION: " << job.description << "\n\n";
        cout << "\t\t\t" << string(50, '-') << "\n";
        count++;
    }

    if (count == 0) {
        cout << "\t\t\tNo new jobs to suggest. You've either applied to all or no matching jobs found.\n";
    }
    cout << "\n";
}

void JobPortal::viewApplications() {
    showSectionHeader("APPLICATIONS (BEST MATCHES FIRST)");
    if (applications.empty()) {
        cout << "\t\t\tNo applications found.\n\n";
        return;
    }

    priority_queue<Application> temp = applications;
    while (!temp.empty()) {
        Application app = temp.top();
        temp.pop();
        cout << "\t\t\tUSER:    " << app.username << "\n";
        cout << "\t\t\tJOB ID:  " << app.jobId << "\n";
        cout << "\t\t\tSCORE:   " << app.matchScore << "/100\n";
        cout << "\t\t\tTITLE:   " << jobs[app.jobId].title << "\n";
        cout << "\t\t\tCOMPANY: " << jobs[app.jobId].company << "\n\n";
        cout << "\t\t\t" << string(50, '-') << "\n";
    }
}

void JobPortal::deleteJob() {
    showSectionHeader("DELETE JOB");

    int jobId;
    cout << "\t\t\tEnter Job ID to delete: ";
    cin >> jobId;

    if (cin.fail() || jobs.find(jobId) == jobs.end()) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        showErrorMessage("Job not found!");
        return;
    }

    jobs.erase(jobId);
    saveJobsToFile();
    showSuccessMessage("Job deleted successfully!");
}

void JobPortal::changePassword(string username) {
    showSectionHeader("CHANGE PASSWORD");

    string currentPass, newPass;
    cout << "\t\t\tEnter current password: ";
    cin >> currentPass;

    if (users[username].password != currentPass) {
        showErrorMessage("Incorrect password!");
        return;
    }

    cout << "\t\t\tEnter new password: ";
    cin >> newPass;
    if (newPass.empty()) {
        showErrorMessage("Password cannot be empty!");
        return;
    }

    users[username].password = newPass;
    saveUsersToFile();
    showSuccessMessage("Password changed successfully!");
}

void JobPortal::searchJobByTitle() {
    showSectionHeader("SEARCH JOBS BY TITLE");

    string keyword;
    cout << "\t\t\tEnter title keyword: ";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    getline(cin, keyword);
    if (keyword.empty()) {
        showErrorMessage("Search keyword cannot be empty!");
        return;
    }

    bool found = false;
    for (const auto& pair : jobs) {
        const Job& job = pair.second;
        if (job.title.find(keyword) != string::npos) {
            cout << "\t\t\tJOB ID:      " << job.jobId << "\n";
            cout << "\t\t\tTITLE:       " << job.title << "\n";
            cout << "\t\t\tCOMPANY:     " << job.company << "\n";
            cout << "\t\t\tLOCATION:    " << job.location << "\n";
            cout << "\t\t\tQUALIFICATION REQUIRED: " << job.minQualification << "\n";
            cout << "\t\t\tDESCRIPTION: " << job.description << "\n\n";
            cout << "\t\t\t" << string(50, '-') << "\n";
            found = true;
        }
    }
    if (!found) {
        showErrorMessage("No jobs found with the given keyword!");
    }
}

void JobPortal::viewAppliedJobs(string username) {
    showSectionHeader("YOUR APPLIED JOBS");

    if (users[username].appliedJobs.empty()) {
        cout << "\t\t\tYou haven't applied to any jobs yet.\n\n";
        return;
    }

    for (int jobId : users[username].appliedJobs) {
        if (jobs.find(jobId) != jobs.end()) {
            const Job& job = jobs[jobId];
            cout << "\t\t\tJOB ID:      " << job.jobId << "\n";
            cout << "\t\t\tTITLE:       " << job.title << "\n";
            cout << "\t\t\tCOMPANY:     " << job.company << "\n";
            cout << "\t\t\tLOCATION:    " << job.location << "\n";
            cout << "\t\t\tSTATUS:      Applied\n\n";
            cout << "\t\t\t" << string(50, '-') << "\n";
        }
    }
}

void JobPortal::undoLastApplication(string username) {
    showSectionHeader("UNDO LAST APPLICATION");

    if (users[username].applicationHistory.empty()) {
        showErrorMessage("No applications to undo!");
        return;
    }

    int lastJobId = users[username].applicationHistory.top();
    users[username].applicationHistory.pop();

    auto& applied = users[username].appliedJobs;
    applied.erase(remove(applied.begin(), applied.end(), lastJobId), applied.end());
    saveUsersToFile();

    showSuccessMessage("Last application (Job ID: " + to_string(lastJobId) + ") undone!");
}

void JobPortal::saveAllData() {
    saveJobsToFile();
    saveUsersToFile();
    showSuccessMessage("All data saved successfully!");
}

void JobPortal::userMenu(string username) {
    int choice;
    while (true) {
        showSectionHeader("USER DASHBOARD (" + username + ")");
        cout << "\t\t\t1. View All Jobs\n";
        cout << "\t\t\t2. Apply to Job\n";
        cout << "\t\t\t3. View Applied Jobs\n";
        cout << "\t\t\t4. Search Job by Title\n";
        cout << "\t\t\t5. Suggest Jobs for Me\n";
        cout << "\t\t\t6. Change Password\n";
        cout << "\t\t\t7. Undo Last Application\n";
        cout << "\t\t\t8. Clear Screen\n";
        cout << "\t\t\t9. Logout\n\n";
        cout << "\t\t\tEnter your choice (1-9): ";
        cin >> choice;

        if (cin.fail()) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            showErrorMessage("Invalid input. Please enter a number.");
            continue;
        }
        
        switch (choice) {
            case 1: viewJobs(); break;
            case 2: applyToJob(username); break;
            case 3: viewAppliedJobs(username); break;
            case 4: searchJobByTitle(); break;
            case 5: suggestJobs(username); break;
            case 6: changePassword(username); break;
            case 7: undoLastApplication(username); break;
            case 8: clearScreen(); break;
            case 9: return;
            default: showErrorMessage("Invalid choice! Please enter 1-9.");
        }
    }
}

void JobPortal::adminMenu() {
    int choice;
    while (true) {
        showSectionHeader("ADMIN DASHBOARD");
        cout << "\t\t\t1. Post New Job\n";
        cout << "\t\t\t2. View All Jobs\n";
        cout << "\t\t\t3. View Applications\n";
        cout << "\t\t\t4. Delete Job\n";
        cout << "\t\t\t5. Save All Data\n";
        cout << "\t\t\t6. Clear Screen\n";
        cout << "\t\t\t7. Logout\n\n";
        cout << "\t\t\tEnter your choice (1-7): ";
        cin >> choice;

        if (cin.fail()) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            showErrorMessage("Invalid input. Please enter a number.");
            continue;
        }

        switch (choice) {
            case 1: postJob(); break;
            case 2: viewJobs(); break;
            case 3: viewApplications(); break;
            case 4: deleteJob(); break;
            case 5: saveAllData(); break;
            case 6: clearScreen(); break;
            case 7: return;
            default: showErrorMessage("Invalid choice! Please enter 1-7.");
        }
    }
}

// ==============================================
//                  MAIN FUNCTION
// ==============================================

int main() {
    JobPortal portal;
    int choice;

    while (true) {
        portal.showMainHeader();
        cout << "\t\t\tMAIN MENU:\n\n";
        cout << "\t\t\t1. Register\n";
        cout << "\t\t\t2. User Login\n";
        cout << "\t\t\t3. Admin Login\n";
        cout << "\t\t\t4. Exit\n\n";
        cout << "\t\t\tEnter your choice (1-4): ";
        cin >> choice;
        
        if (cin.fail()) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            portal.showErrorMessage("Invalid input. Please enter a number.");
            continue;
        }

        switch (choice) {
            case 1: portal.registerUser(); break;
            case 2: portal.loginUser(); break;
            case 3: portal.adminLogin(); break;
            case 4:
                portal.showSectionHeader("THANK YOU FOR USING THE JOB PORTAL");
                return 0;
            default:
                portal.showErrorMessage("Invalid choice! Please enter 1-4.");
        }
    }

    return 0;
}