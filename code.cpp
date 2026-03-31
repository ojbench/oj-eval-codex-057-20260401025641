#include <bits/stdc++.h>
using namespace std;

struct Student {
    string id;   // 9-digit string
    string name; // unique, 1..19, no spaces
    int score;   // 0..100
    int add_idx; // insertion order for stable sorting by score desc
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    vector<Student> students;         // maintain insertion order
    unordered_map<string, int> idxById;   // id -> index in students
    unordered_map<string, int> idxByName; // name -> index in students
    idxById.reserve(16384);
    idxById.max_load_factor(0.7f);
    idxByName.reserve(16384);
    idxByName.max_load_factor(0.7f);

    string line;
    int add_counter = 0;

    auto print_list = [&](const vector<int>& order){
        for (size_t i = 0; i < order.size(); ++i) {
            const Student& s = students[order[i]];
            cout << s.id << ' ' << s.name << ' ' << s.score;
            if (i + 1 < order.size()) cout << '\n';
        }
    };

    auto print_all_in_insert_order = [&](){
        for (size_t i = 0; i < students.size(); ++i) {
            const Student& s = students[i];
            cout << s.id << ' ' << s.name << ' ' << s.score;
            if (i + 1 < students.size()) cout << '\n';
        }
    };

    // Process input line by line to be robust against trailing spaces
    while (true) {
        int cmd;
        if (!(cin >> cmd)) break;
        if (cmd == 1) {
            string id, name; int score;
            cin >> id >> name >> score;
            if (idxById.find(id) != idxById.end()) {
                cout << "FAILED\n";
            } else {
                Student s{ id, name, score, add_counter++ };
                int index = (int)students.size();
                students.push_back(s);
                idxById[id] = index;
                idxByName[name] = index;
                cout << "SUCCESS\n";
            }
        } else if (cmd == 2) {
            if (!students.empty()) {
                print_all_in_insert_order();
                cout << '\n';
            }
        } else if (cmd == 3) {
            string id; cin >> id;
            int index = idxById[id];
            const Student& s = students[index];
            cout << s.id << ' ' << s.name << ' ' << s.score << '\n';
        } else if (cmd == 4) {
            string name; cin >> name;
            int index = idxByName[name];
            const Student& s = students[index];
            cout << s.id << ' ' << s.name << ' ' << s.score << '\n';
        } else if (cmd == 5) {
            if (!students.empty()) {
                vector<int> order(students.size());
                iota(order.begin(), order.end(), 0);
                stable_sort(order.begin(), order.end(), [&](int a, int b){
                    return students[a].id < students[b].id;
                });
                print_list(order);
                cout << '\n';
            }
        } else if (cmd == 6) {
            if (!students.empty()) {
                vector<int> order(students.size());
                iota(order.begin(), order.end(), 0);
                stable_sort(order.begin(), order.end(), [&](int a, int b){
                    if (students[a].score != students[b].score) return students[a].score > students[b].score;
                    return students[a].add_idx < students[b].add_idx; // earlier added first
                });
                print_list(order);
                cout << '\n';
            }
        } else if (cmd == 7) {
            cout << "END\n";
            break;
        } else {
            // Unknown command, consume rest of line defensively
            string rest;
            getline(cin, rest);
        }
    }

    return 0;
}

