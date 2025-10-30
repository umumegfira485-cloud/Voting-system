#include <iostream> 
#include <string> 
using namespace std; 
 
struct Candidate { 
    string id; 
    string name; 
    string department; 
    int votes; 
    Candidate* next; 
}; 
 
struct Voter { 
    string id; 
    string name; 
    string year; 
    string department; 
    bool hasVoted; 
    Voter* next; 
}; 
 
// Function declarations 
void registerCandidate(Candidate*& head); 
void registerVoter(Voter*& head); 
void vote(Candidate* cHead, Voter* vHead); 
void showResults(Candidate* head); 
void searchVoterByID(Voter* head, string id); 
void searchCandidateByID(Candidate* head, string id); 
void bubbleSortCandidatesByName(Candidate* head); 
void displayAllCandidates(Candidate* head); 
void displayAllVoters(Voter* head); 
 
// Main menu using do-while loop 
int main() { 
    Candidate* candidateHead = NULL; 
    Voter* voterHead = NULL; 
    int choice; 
 
    do { 
        cout << "\n==== Student Voting System ====\n"; 
        cout << "1. Register Candidate\n"; 
        cout << "2. Register Voter\n"; 
        cout << "3. Vote\n"; 
        cout << "4. Show Results\n"; 
        cout << "5. Search Voter by ID\n"; 
        cout << "6. Search Candidate by ID\n"; 
        cout << "7. Sort Candidates by Name\n"; 
        cout << "8. Display All Candidates\n"; 
        cout << "9. Display All Voters\n"; 
        cout << "0. Exit\n"; 
        cout << "Enter your choice: "; 
        cin >> choice; 
 
        switch (choice) { 
            case 1: 
                registerCandidate(candidateHead); 
                break; 
            case 2: 
                registerVoter(voterHead); 
                break; 
            case 3: 
                vote(candidateHead, voterHead); 
                break; 
            case 4: 
                showResults(candidateHead); 
                break; 
            case 5: { 
                string id; 
                cout << "Enter Voter ID: "; 
                cin >> id; 
                searchVoterByID(voterHead, id); 
                break; 
            } 
            case 6: { 
                string id; 
                cout << "Enter Candidate ID: "; 
                cin >> id; 
                searchCandidateByID(candidateHead, id); 
                break; 
            } 
            case 7: 
                bubbleSortCandidatesByName(candidateHead); 
                break; 
            case 8: 
                displayAllCandidates(candidateHead); 
                break; 
            case 9: 
                displayAllVoters(voterHead); 
                break; 
            case 0: 
                cout << "Exiting...\n"; 
                break; 
            default: 
                cout << "Invalid choice.\n"; 
        } 
 
    } while (choice != 0); 
 
    return 0; 
} 
 
// Register Candidate 
void registerCandidate(Candidate*& head) { 
    Candidate* newNode = new Candidate(); 
    cout << "Enter Candidate ID: "; 
    cin >> newNode->id; 
    cout << "Enter Candidate Name: "; 
    cin.ignore(); 
    getline(cin, newNode->name); 
    cout << "Enter Department: "; 
    getline(cin, newNode->department); 
    newNode->votes = 0; 
    newNode->next = head; 
    head = newNode; 
    cout << "Candidate registered.\n"; 
} 
 
// Register Voter 
void registerVoter(Voter*& head) { 
    Voter* newNode = new Voter(); 
    cout << "Enter Voter ID: "; 
    cin >> newNode->id; 
    cout << "Enter Voter Name: "; 
    cin.ignore(); 
    getline(cin, newNode->name); 
    cout << "Enter Year: "; 
    getline(cin, newNode->year); 
    cout << "Enter Department: "; 
    getline(cin, newNode->department); 
    newNode->hasVoted = false; 
    newNode->next = head; 
    head = newNode; 
    cout << "Voter registered.\n"; 
} 
 
// Vote function 
void vote(Candidate* cHead, Voter* vHead) { 
    string voterID, candidateID;
    
    cout << "Enter your Voter ID: "; 
    cin >> voterID; 
 
    Voter* voter = vHead; 
    while (voter && voter->id != voterID) 
        voter = voter->next; 
 
    if (!voter) { 
        cout << "Voter not found.\n"; 
        return; 
    } 
 
    if (voter->hasVoted) { 
        cout << "You have already voted.\n"; 
        return; 
    } 
 
    cout << "Candidates:\n"; 
    Candidate* temp = cHead; 
    while (temp) { 
        cout << "ID: " << temp->id << " | Name: " << temp->name << "\n"; 
        temp = temp->next; 
    } 
 
    cout << "Enter Candidate ID to vote for: "; 
    cin >> candidateID; 
 
    Candidate* candidate = cHead; 
    while (candidate && candidate->id != candidateID) 
        candidate = candidate->next; 
 
    if (!candidate) { 
        cout << "Candidate not found.\n"; 
        return; 
    } 
 
    candidate->votes++; 
    voter->hasVoted = true; 
    cout << "Vote cast successfully.\n"; 
} 
 
// Show election results 
void showResults(Candidate* head) { 
    cout << "\nElection Results:\n"; 
    Candidate* temp = head; 
    while (temp) { 
        cout << "ID: " << temp->id << " | Name: " << temp->name 
             << " | Department: " << temp->department 
             << " | Votes: " << temp->votes << "\n"; 
        temp = temp->next; 
    } 
} 
 
// Search Voter by ID 
void searchVoterByID(Voter* head, string id) { 
    Voter* temp = head; 
    while (temp) { 
        if (temp->id == id) { 
            cout << "\nVoter Found:\n"; 
            cout << "ID: " << temp->id << "\nName: " << temp->name 
                 << "\nYear: " << temp->year << "\nDepartment: " << temp->department << "\n"; 
            return; 
        } 
        temp = temp->next; 
    } 
    cout << "Voter not found.\n"; 
} 
 
// Search Candidate by ID 
void searchCandidateByID(Candidate* head, string id) { 
    Candidate* temp = head; 
    while (temp) { 
        if (temp->id == id) { 
            cout << "\nCandidate Found:\n"; 
            cout << "ID: " << temp->id << "\nName: " << temp->name 
                 << "\nDepartment: " << temp->department << "\nVotes: " << temp->votes << "\n"; 
            return; 
        } 
        temp = temp->next; 
    } 
    cout << "Candidate not found.\n"; 
} 
 
// Sort candidates by name (Bubble Sort) 
void bubbleSortCandidatesByName(Candidate* head) { 
    if (!head) return; 
 
    bool swapped; 
    Candidate* ptr1; 
    Candidate* lptr = NULL; 
 
    do { 
        swapped = false; 
        ptr1 = head; 
 
        while (ptr1->next != lptr) { 
            if (ptr1->name > ptr1->next->name) { 
                swap(ptr1->id, ptr1->next->id); 
                swap(ptr1->name, ptr1->next->name); 
                swap(ptr1->department, ptr1->next->department); 
                swap(ptr1->votes, ptr1->next->votes); 
                swapped = true; 
            } 
            ptr1 = ptr1->next; 
        } 
 
        lptr = ptr1; 
    } while (swapped); 
 
    cout << "Candidates sorted by name.\n"; 
} 
 
// Display all candidates 
void displayAllCandidates(Candidate* head) { 
    cout << "\nAll Registered Candidates:\n"; 
    Candidate* temp = head; 
    if (!temp) { 
        cout << "No candidates registered.\n"; 
        return; 
    } 
    while (temp) { 
        cout << "ID: " << temp->id << " | Name: " << temp->name 
             << " | Department: " << temp->department 
             << " | Votes: " << temp->votes << "\n"; 
        temp = temp->next; 
    } 
} 
 
// Display all voters 
void displayAllVoters(Voter* head) { 
    cout << "\nAll Registered Voters:\n"; 
    Voter* temp = head; 
    if (!temp) { 
        cout << "No voters registered.\n"; 
        return; 
    } 
    while (temp) { 
        cout << "ID: " << temp->id << " | Name: " << temp->name 
             << " | Year: " << temp->year 
             << " | Department: " << temp->department 
             << " | Voted: " << (temp->hasVoted ? "Yes" : "No") << "\n"; 
        temp = temp->next; 
    } 
}