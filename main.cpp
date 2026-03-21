#include <iostream>
#include <vector>
#include <string>
#include <fstream>

using namespace std;

class Task {
public:
    string title;
    bool completed;

    Task(string t, bool c = false) {
        title = t;
        completed = c;
    }
};

class TodoList {
private:
    vector<Task> tasks;
    string filename = "todo.txt";

public:
    // 할 일 추가
    void addTask() {
        cin.ignore();
        string title;
        cout << "할 일을 입력하세요: ";
        getline(cin, title);
        tasks.push_back(Task(title));
        cout << "추가 완료!\n";
    }

    // 할 일 출력
    void showTasks() {
        if (tasks.empty()) {
            cout << "할 일이 없습니다.\n";
            return;
        }

        cout << "\n===== TODO LIST =====\n";
        for (int i = 0; i < tasks.size(); i++) {
            cout << i + 1 << ". "
                << (tasks[i].completed ? "[x] " : "[ ] ")
                << tasks[i].title << "\n";
        }
    }

    // 할 일 삭제
    void deleteTask() {
        showTasks();
        if (tasks.empty()) return;

        int index;
        cout << "삭제할 번호: ";
        cin >> index;

        if (index < 1 || index > tasks.size()) {
            cout << "잘못된 입력입니다.\n";
            return;
        }

        tasks.erase(tasks.begin() + index - 1);
        cout << "삭제 완료!\n";
    }

    // 완료 처리
    void completeTask() {
        showTasks();
        if (tasks.empty()) return;

        int index;
        cout << "완료 처리할 번호: ";
        cin >> index;

        if (index < 1 || index > tasks.size()) {
            cout << "잘못된 입력입니다.\n";
            return;
        }

        tasks[index - 1].completed = true;
        cout << "완료 처리됨!\n";
    }

    // 파일 저장
    void saveTasks() {
        ofstream file(filename);

        for (auto &task : tasks) {
            file << task.completed << "|" << task.title << "\n";
        }

        file.close();
    }

    // 파일 불러오기
    void loadTasks() {
        ifstream file(filename);

        if (!file.is_open()) return;

        string line;
        while (getline(file, line)) {
            int sep = line.find('|');
            if (sep == string::npos) continue;

            bool completed = (line.substr(0, sep) == "1");
            string title = line.substr(sep + 1);

            tasks.push_back(Task(title, completed));
        }

        file.close();
    }

    // 메뉴
    void menu() {
        int choice;

        while (true) {
            cout << "\n===== TODO LIST =====\n";
            cout << "1. 할 일 추가\n";
            cout << "2. 목록 보기\n";
            cout << "3. 삭제\n";
            cout << "4. 완료 처리\n";
            cout << "5. 저장\n";
            cout << "6. 종료\n";
            cout << "> ";
            cin >> choice;

            switch (choice) {
                case 1:
                    addTask();
                    break;
                case 2:
                    showTasks();
                    break;
                case 3:
                    deleteTask();
                    break;
                case 4:
                    completeTask();
                    break;
                case 5:
                    saveTasks();
                    cout << "저장 완료!\n";
                    break;
                case 6:
                    saveTasks();
                    cout << "프로그램 종료\n";
                    return;
                default:
                    cout << "잘못된 입력\n";
            }
        }
    }
};

int main() {
    TodoList todo;

    todo.loadTasks();  // 시작 시 불러오기
    todo.menu();

    return 0;
}