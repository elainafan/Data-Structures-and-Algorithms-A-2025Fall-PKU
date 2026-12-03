// 大份题目，作业原题，不想写
#include <bits/stdc++.h>
using namespace std;
bool similar(string lonStr, string shorStr) {
    int lon, shor;
    lon = lonStr.length();
    shor = shorStr.length();
    string temp;
    for (int i = 0; i < shor; i++) {
        if (lonStr[i] != shorStr[i]) {
            temp = shorStr.substr(0, i);
            temp = temp + lonStr[i] + shorStr.substr(i, shor - i);
            if (temp == lonStr) {
                return true;
            }
        }
    }
    temp = shorStr + lonStr[lon - 1];
    if (temp == lonStr) {
        return true;
    } else {
        return false;
    }
}
int main() {
    vector<string> dictionary;
    vector<string>::iterator iter;
    string word;
    string dic;
    bool flag = false;
    int sub = 0;

    while (1) {
        cin >> dic;
        if (dic == "#") {
            break;
        }
        dictionary.push_back(dic);
    }
    while (1) {
        cin >> word;
        if (word == "#") {
            break;
        }
        flag = false;
        for (iter = dictionary.begin(); iter != dictionary.end(); iter++) {
            dic = *iter;
            if (dic == word) {
                cout << word << " is correct";
                flag = true;
            }
        }
        if (!flag) {
            cout << word << ":";
            for (iter = dictionary.begin(); iter != dictionary.end(); iter++) {
                dic = *iter;
                sub = dic.length() - word.length();
                if (sub == 0) {
                    for (int i = 0; i < dic.length(); i++) {
                        if (dic[i] != word[i]) {
                            string temp = word;
                            temp[i] = dic[i];
                            if (temp == dic) {
                                cout << " " << dic;
                            }
                            break;
                        }
                    }
                } else if (abs(sub) == 1) {
                    if (dic.length() < word.length()) {
                        if (similar(word, dic)) {
                            cout << " " << dic;
                        }
                    } else {
                        if (similar(dic, word)) {
                            cout << " " << dic;
                        }
                    }
                }
            }
        }
        cout << endl;
    }

    return 0;
}