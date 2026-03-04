#include<iostream>
#include<fstream>
#include<vector>
#include<string>
#include<cstdlib>

using namespace std;

char score2grade(int score){
    if(score >= 80) return 'A';
    if(score >= 70) return 'B';
    if(score >= 60) return 'C';
    if(score >= 50) return 'D';
    else return 'F';
}

string toUpperStr(string x){
    string y = x;
    for(unsigned i = 0; i < x.size();i++) y[i] = toupper(x[i]);
    return y;
}

void importDataFromFile(string filename,vector<string> &names,vector<int> &scores,vector<char> &grades){
    ifstream fin(filename);
    string line;
    while (getline(fin, line)) {
        char tempName[100];
        int s1, s2, s3;
        char format[] = "%[^:]: %d %d %d";
        sscanf(line.c_str(), format, tempName, &s1, &s2, &s3);
        names.push_back(tempName);
        int total = s1+s2+s3;
        scores.push_back(total);
        grades.push_back(score2grade(total));
    }
    fin.close();
}

void getCommand(string &command, string &key){
    string input;
    cout << "Please input your command:\n";
    getline(cin, input);
    char c[100], k[100];
    sscanf(input.c_str(), "%s %[^\n]", c, k);
        command = c;
        key = k;
}

void searchName(vector<string> &names,vector<int> &scores,vector<char> &grades,string key){
    cout << "---------------------------------\n";
    bool found= false;
    for(unsigned int i = 0; i < names.size(); i++){
        if(toUpperStr(names[i]) == key){
            cout << names[i] << "'s score = " << scores[i] << "\n";
            cout << names[i] << "'s grade = " << grades[i] << "\n";
            found = true;
        }
    }
    if(found==false) cout << "Cannot found.\n";
    cout << "---------------------------------\n";
}

void searchGrade(vector<string> &names,vector<int> &scores,vector<char> &grades,string key){
    cout << "---------------------------------\n";
    bool found = false;
    for(unsigned int i = 0; i < names.size(); i++){
        if(string(1, grades[i]) == key){ 
            cout << names[i] << " (" << scores[i] << ")\n";
            found = true;
        }
    }
    if(found==false) cout << "Cannot found.\n";
    cout << "---------------------------------\n";
}


int main(){
    string filename = "name_score.txt";
    vector<string> names;
    vector<int> scores;
    vector<char> grades; 
    importDataFromFile(filename, names, scores, grades);
    
    do{
        string command, key;
        getCommand(command,key);
        command = toUpperStr(command);
        key = toUpperStr(key);
        if(command == "EXIT") break;
        else if(command == "GRADE") searchGrade(names, scores, grades, key);
        else if(command == "NAME") searchName(names, scores, grades, key);
        else{
            cout << "---------------------------------\n";
            cout << "Invalid command.\n";
            cout << "---------------------------------\n";
        }
    }while(true);
    
    return 0;
}
