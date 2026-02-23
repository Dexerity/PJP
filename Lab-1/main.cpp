#include <stdio.h>
#include <iostream>
#include <string>

using namespace std;

int numParse(string num);
int evalSimpExpr(string expr);

int main()
{
    int exprs = 1;
    //scanf("%d", &exprs);

    for(int i = 0; i < exprs; i++)
    {
        string expression;
        getline(cin, expression);

        printf("%d", evalSimpExpr(expression));
    }




    return 0;
}

int evalSimpExpr(string expr)
{
    bool operation = false;
    char highestOp = ' ';

    for(int i = 0; i < expr.length(); i++)
    {
        if(expr[i] == '+' || expr[i] == '-' || expr[i] == '*' || expr[i] == '/')
        {
            operation = true;
            if((expr[i] == '*' || expr[i] == '/') && (highestOp != '*' || highestOp != '/'))
                highestOp = expr[i];

            if((expr[i] == '+' || expr[i] == '-') && highestOp == ' ')
                highestOp = expr[i];
        }
    }

    int operatorPos = 0, exprBegIndex = 0, exprEndIndex = 0;

    if(!operation)
    {
        return numParse(expr);
    }
    else
    {
        for(int i = 0; i < expr.length(); i++)
        {
            if(expr[i] == highestOp)
            {
                string leftExpr, rightExpr;
                
            }
        }
    }

    return 0;
}

int numParse(string num)
{
    int number = 0;
    for(int i = 0; i < num.length(); i++)
    {
        if(num[i] > '0' && num[i] < '9')
        {
            number *= 10;
            number += num[i] - '0';
        }
    }

    return number;
}