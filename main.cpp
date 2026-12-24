#include <iostream>
#include <sstream>
#include <fstream>
#include <string>
#include <vector>
using namespace std;

const string FILE_NAME = "tasks.txt";

struct Task{
    string text;
    bool done = false;
};

// Storing all the tasks (objects of struct)
vector<Task> tasks;

void load(){
    ifstream in(FILE_NAME);
    string line;
    while (getline(in, line)){
        Task t;
        t.done = (line[0] == '1');
        t.text = line.substr(2);
        tasks.push_back(t);
    }
}

void saveAll(){
    // save all the tasks in the file  
    ofstream out(FILE_NAME);
    for (size_t i = 0; i < tasks.size(); i++){
        out << (tasks[i].done ? '1' : '0') << '|' << tasks[i].text << '\n';
    }
}

void done(const int& n){
    tasks[n-1].done = true;
    saveAll();
}

void list(){
    // fetch all the data from the file
    for (size_t i = 0; i < tasks.size(); i++){
        cout << i+1 << ". [" << (tasks[i].done ? 'x' : ' ') << "] " << tasks[i].text << '\n';
    }
}

void clear(){
    cout<<"The History has been cleared."<<'\n';
}

int main(){
    // Load the vector after every program execution
    load();
    cout<<"Commands: add <text>, list, done <n>, remove <n>, quit"<<'\n';

    string line;
    while(cout<<"> " && getline(cin,line)){
        stringstream inp(line);
        string command;
        inp>>command;
        if (command=="add"){
            struct Task obj;
            string task;
            getline(inp>>ws,task);
            obj.text = task;
            tasks.push_back(obj);
            saveAll();
        }
        else if (command == "done"){
            string n;
            getline(inp>>ws,n);
            done(stoi(n));
        }
        else if (command == "list"){
            list();
        }
        else if (command == "clear"){
            clear();
            tasks.clear();
            saveAll();
        }
        else if (command == "quit"){
            break;
        }
        else{
            cout<<"Invalid Command!"<<'\n';
        }
    }

    return 0;
}