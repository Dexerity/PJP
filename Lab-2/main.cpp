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

string types[]
{
    "OP",
    "NUM",
    "LPAR",
    "DIV",
    "RPAR",
    "SEMICOLON",
    "MOD",
    "ID"
};

struct token
{
    TYPE type;
    string val = "";
};

void tokenize(string input);
vector<token> tokens;

int main()
{
    vector<string> lines;
    string input;

    do
    {
        getline(cin, input);
        lines.push_back(input);
    }while(input.length() > 1);

    for(int i = 0; i < lines.size(); i++)
    {
        tokenize(lines[i]);
    }

    for (int i = 0; i < tokens.size(); i++)
    {
        cout << types[tokens[i].type] << tokens[i].val << endl;
    }
    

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
    regex finalR("(mod|div)|([a-zA-Z][a-zA-Z0-9]+)|([0-9]+)|([\\+\\-\\*\\/])|([(|)|;])");

    input = regex_replace(input, commentR, "\n");

    auto words_begin = sregex_iterator(input.begin(), input.end(), finalR);
    auto words_end = sregex_iterator();

    cout << input << endl;

    for (sregex_iterator i = words_begin; i != words_end; ++i) {
        smatch match = *i;
        
        for (size_t j = 1; j < match.size(); ++j) {
            token t;
            if (match[j].matched) {
                
                switch (j)
                {
                case 1:
                    if(match[0].str() == "div")
                        t.type = DIV;
                    if(match[0].str() == "mod")
                        t.type = MOD;
                    break;
                
                case 2:
                    t.type = ID;
                    t.val = ":" + match[0].str();
                    break;

                case 3:
                    t.type = NUM;
                    t.val = ":" + match[0].str();
                    break;

                case 4:
                    t.type = OP;
                    t.val = ":" + match[0].str();
                    break;

                case 5:
                    if(match[0].str() == "(")
                        t.type = LPAR;
                    if(match[0].str() == ")")
                        t.type = RPAR;
                    if(match[0].str() == ";")
                        t.type = SEMICOLON;
                    break;

                default:
                    break;
                }

                tokens.push_back(t);

                break; 
            }
        }
    }

}
