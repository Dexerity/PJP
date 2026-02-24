#include <stdio.h>
#include <iostream>
#include <string>
#include <vector>
#include <regex>
#include <iterator>

using namespace std;

enum TYPE
{
    OP,
    NUM,
    LPAR,
    DIV,
    RPAR,
    SEMICOLON,
    MOD,
    ID
};

struct token
{
    TYPE type;
    string val;
};

void tokenize(string input);
vector<token> tokens;

int main()
{
    string input;

    do
    {
        getline(cin, input);
        tokenize(input);
    }while(input.length() > 1);

    return 0;
}

void tokenize(string input)
{
    regex commentR("\\/{2}([^\n]+)");

    regex idR("[a-zA-Z][a-zA-Z0-9]+");
    regex numR("[0-9]+");
    regex opR("[\\+\\-\\*\\/]");
    regex keyR("mod|div");
    regex symR("[(|)|;]");

    input = regex_replace(input, commentR, "\n");

    

    cout << input << endl;

}
