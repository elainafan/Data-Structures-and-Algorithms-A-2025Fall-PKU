#include <cstring>
#include <iostream>
#include <stack>
using namespace std;
int val[26], n, len, ans, maxDep;
char infix[55], postfix[55], out[50][300];
struct node {
    int ch;
    node *l, *r;
    node() { l = r = NULL; }
}* root;

int pow(int a, int b) {
    int res = 1;
    for (int i = 1; i <= b; i++) res *= a;
    return res;
}

void infixToPost(char* s) {
    len = strlen(s);
    int i = 0;
    stack<char> S;
    for (int j = 0; j < len; j++) {
        if (isalpha(s[j]))
            postfix[i++] = s[j];
        else if (s[j] == '(')
            S.push(s[j]);
        else if (s[j] == ')') {
            while (!S.empty() && S.top() != '(') {
                postfix[i++] = S.top();
                S.pop();
            }
            if (!S.empty()) S.pop();
        } else {
            while (!S.empty() && S.top() != '(' && (s[j] == '+' || s[j] == '-' || S.top() == '*' || S.top() == '/')) {
                postfix[i++] = S.top();
                S.pop();
            }
            S.push(s[j]);
        }
    }
    while (!S.empty()) {
        postfix[i++] = S.top();
        S.pop();
    }
    postfix[i] = 0;
    len = i;
}
