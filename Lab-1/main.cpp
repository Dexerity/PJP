#include <stdio.h>
#include <iostream>
#include <string>
#include <vector>
#include <climits>

using namespace std;

int numParse(string num);
int evalSimpExpr(string expr);
string removeSpaces(string str);

int main()
{
    int exprs = 1;
    scanf("%d\n", &exprs);
    vector<string> expressions;

    for(int i = 0; i < exprs; i++)
    {
        string expression;
        getline(cin, expression);
        expressions.push_back(expression);
    }

    for(int i = 0; i < exprs; i++)
    {
        int val = evalSimpExpr(expressions[i]);
        if(val == INT_MIN)
            printf("ERROR\n");
        else
            printf("%d\n", val);
    }




    return 0;
}

int evalSimpExpr(string expr)
{
    //printf("%s\n", expr.c_str());
    expr = removeSpaces(expr);

    bool operation = false;
    char highestOp = ' ';

    int perOpIdx = 0, perClIdx = 0;
    int opCoef = 0;

    for(int i = 0; i < expr.length(); i++)
    {
        if(expr[i] == '(')
        {
            if(opCoef == 0)
                perOpIdx = i;

            opCoef++;
        }

        if(expr[i] == ')')
        {
            opCoef--;

            if(opCoef == 0)
                perClIdx = i;
        }

        if(expr[i] == '+' || expr[i] == '-' || expr[i] == '*' || expr[i] == '/')
        {
            if((expr[i+1] > '9' || expr[i+1] < '0') && !(expr[i+1] == '(' || expr[i+1] == ')'))
            {
                return INT_MIN;
            }

            operation = true;
            if((expr[i] == '*' || expr[i] == '/') && (highestOp != '*' && highestOp != '/'))
                highestOp = expr[i];

            if((expr[i] == '+' || expr[i] == '-') && highestOp == ' ')
                highestOp = expr[i];
        }
    }


    if(perOpIdx + perClIdx > 0)
    {
        //printf("%d = %d\n", perOpIdx, perClIdx);
        int eval = evalSimpExpr(expr.substr(perOpIdx + 1, perClIdx - perOpIdx - 1));

        string newExpr = to_string(eval);
        if(perOpIdx != 0)
            newExpr = expr.substr(0, perOpIdx) + newExpr;
        if(perClIdx != expr.length())
            newExpr = newExpr + expr.substr(perClIdx + 1, expr.length() - perClIdx);

        //printf("new expr PER: %s\n", newExpr.c_str());

        return evalSimpExpr(newExpr);

    }


    int operatorPos = 0, exprBegIndex = 0, exprEndIndex = expr.length();

    if(!operation)
    {
        return numParse(expr);
    }
    else
    {
        //printf("highest op = %c\n", highestOp);

        for(int i = 0; i < expr.length(); i++)
        {
            if(expr[i] == highestOp)
            {
                string leftExpr, rightExpr;
                operatorPos = i;
            }
        }

        for(int i = operatorPos - 1; i > 0; i--)
        {
            if(expr[i] < '0' || expr[i] > '9')
            {
                exprBegIndex = i + 1;
                break;
            }
        }

        for(int i = operatorPos + 1; i < expr.length(); i++)
        {
            if(expr[i] < '0' || expr[i] > '9')
            {
                exprEndIndex = i - 1;
                break;
            }
                
        }

        //printf("%d - %d - %d\n", exprBegIndex, operatorPos, exprEndIndex);
        //printf("%d - %d\n", expr.substr(exprBegIndex, operatorPos - exprBegIndex).length(), expr.substr(operatorPos + 1, exprEndIndex - operatorPos).length());

        // int x = evalSimpExpr(expr.substr(exprBegIndex, operatorPos - exprBegIndex));
        // int y = evalSimpExpr(expr.substr(operatorPos + 1, exprEndIndex - operatorPos));
        int x = numParse(expr.substr(exprBegIndex, operatorPos - exprBegIndex));
        int y = numParse(expr.substr(operatorPos + 1, exprEndIndex - operatorPos));
        int eval = 0;

        if(highestOp == '+')
            eval = x + y;
        else if(highestOp == '-')
            eval =  x - y;
        else if(highestOp == '*')
            eval =  x * y;
        else if(highestOp == '/')
            eval =  x / y;

        if(exprEndIndex == expr.length() && exprBegIndex == 0)
            return eval;


        string newExpr = to_string(eval);
        if(exprEndIndex != expr.length())
            newExpr = newExpr + expr.substr(exprEndIndex + 1, expr.length() - exprEndIndex);
        if(exprBegIndex != 0)
            newExpr = expr.substr(0, exprBegIndex) + newExpr;

        //printf("new expr: %s\n", newExpr.c_str());

        return evalSimpExpr(newExpr);
    }

    

    return 0;
}

int numParse(string num)
{
    int number = 0;
    for(int i = 0; i < num.length(); i++)
    {
        if(num[i] >= '0' && num[i] <= '9')
        {
            number *= 10;
            number += num[i] - '0';
        }
    }

    //printf("Parsing: %s -> %d\n", num.c_str(), number);

    return number;
}

string removeSpaces(string str)
{
    int count = 0;

    for (int i = 0; str[i]; i++)
        if (str[i] != ' ')
            str[count++] = str[i];

    str[count] = '\0';
    return str;
}