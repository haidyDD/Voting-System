#include <iostream>
#include <string>
#include <vector>
using namespace std;

int main() {
    int electionType;
    int numRoles, numLists;
    int numVoters;

    vector<string> roles;

    vector<vector<string>> candidates;
    vector<vector<int>> candidateVotes;

    vector<string> lists;
    vector<vector<string>> listCandidates;
    vector<int> listVotes;

    cout << "Choose election type:\n";
    cout << "1. Individual\n2. List\n";
    cin >> electionType;

    cout << "Enter number of roles: ";
    cin >> numRoles;
    cin.ignore();
    roles.resize(numRoles);
    for (int i = 0; i < numRoles; ++i) {
        cout << "Enter role " << i+1 << ": ";
        getline(cin, roles[i]);
    }

    if (electionType == 1) {
        candidates.resize(numRoles);
        candidateVotes.resize(numRoles);
        for (int i = 0; i < numRoles; ++i) {
            int numCandidates;
            cout << "Enter number of candidates for " << roles[i] << ": ";
            cin >> numCandidates;
            cin.ignore();
            for (int j = 0; j < numCandidates; ++j) {
                string cand;
                cout << "Enter candidate " << j+1 << " for " << roles[i] << ": ";
                getline(cin, cand);
                candidates[i].push_back(cand);
                candidateVotes[i].push_back(0);
            }
        }
    } else if (electionType == 2) {
        cout << "Enter number of lists: ";
        cin >> numLists;
        cin.ignore();
        listVotes.resize(numLists, 0);
        listCandidates.resize(numLists);
        for (int l = 0; l < numLists; ++l) {
            string lst;
            cout << "Enter name of list " << l+1 << ": ";
            getline(cin, lst);
            lists.push_back(lst);
            for (int r = 0; r < numRoles; ++r) {
                string cand;
                cout << "Enter candidate for role " << roles[r] << " in list " << lst << ": ";
                getline(cin, cand);
                listCandidates[l].push_back(cand);
            }
        }
    } else {
        cout << "Invalid election type. Exiting.\n";
        return 0;
    }

    cout << "Enter number of voters: ";
    cin >> numVoters;

    for (int v = 0; v < numVoters; ++v) {
        cout << "\nVoter " << v+1 << " voting...\n";
        if (electionType == 1) {
            for (int r = 0; r < numRoles; ++r) {
                if (candidates[r].empty()) continue;
                cout << "Choose candidate for role " << roles[r] << ":\n";
                for (int c = 0; c < (int)candidates[r].size(); ++c)
                    cout << c+1 << ". " << candidates[r][c] << endl;
                int choice; cin >> choice;
                if (choice >= 1 && choice <= (int)candidates[r].size())
                    candidateVotes[r][choice-1]++;
            }
        } else { // list voting
            if (lists.empty()) continue;
            cout << "Choose a list:\n";
            for (int l = 0; l < (int)lists.size(); ++l)
                cout << l+1 << ". " << lists[l] << endl;
            int choice; cin >> choice;
            if (choice >= 1 && choice <= (int)lists.size()) {
                listVotes[choice-1]++;
            }
        }
    }

    cout << "\n===== RESULTS =====\n";

    if (electionType == 1) {
        for (int r = 0; r < numRoles; ++r) {
            if (candidates[r].empty()) {
                cout << "No candidates for role " << roles[r] << ".\n";
                continue;
            }
            int maxV = -1;
            vector<int> winners;
            for (int c = 0; c < (int)candidates[r].size(); ++c) {
                if (candidateVotes[r][c] > maxV) {
                    maxV = candidateVotes[r][c];
                    winners.clear();
                    winners.push_back(c);
                } else if (candidateVotes[r][c] == maxV) {
                    winners.push_back(c);
                }
            }
            if (winners.size() == 1) {
                cout << "Winner for role " << roles[r] << ": " << candidates[r][winners[0]]
                     << " with " << maxV << " votes.\n";
            } else {
                cout << "Tie for role " << roles[r] << ": ";
                for (int i = 0; i < (int)winners.size(); ++i) {
                    if (i) cout << ", ";
                    cout << candidates[r][winners[i]];
                }
                cout << " with " << maxV << " votes each.\n";
            }
        }
    } else if (electionType == 2) {
        if (lists.empty()) {
            cout << "No lists defined.\n";
        } else {
            int maxV = -1;
            vector<int> winners;
            for (int l = 0; l < (int)lists.size(); ++l) {
                if (listVotes[l] > maxV) {
                    maxV = listVotes[l];
                    winners.clear();
                    winners.push_back(l);
                } else if (listVotes[l] == maxV) {
                    winners.push_back(l);
                }
            }
            if (winners.size() == 1) {
                cout << "Winning list: " << lists[winners[0]] << " with " << maxV << " votes.\n";
                for (int r = 0; r < numRoles; ++r)
                    cout << roles[r] << " -> " << listCandidates[winners[0]][r] << "\n";
            } else {
                cout << "Tie between lists: ";
                for (int i = 0; i < (int)winners.size(); ++i) {
                    if (i) cout << ", ";
                    cout << lists[winners[i]];
                }
                cout << " with " << maxV << " votes each.\n";
            }
        }
    }

    return 0;
}
