#include <iostream>
#include <fstream>
using namespace std;

bool isSpaceChar(char ch)
{
    return (ch == ' ' || ch == '\t' || ch == '\n');
}
bool isNum(string token)
{
    if (token.length() == 0)
        return false;
    for (int i = 0; i < (int)token.length(); i++)
    {
        if (!(token[i] >= '0' && token[i] <= '9'))
            return false;
    }
    return true;
}
bool isKeyword(string token)
{
    string keywords[] = {"int", "float", "double", "char", "return",
                         "if", "else", "while", "for", "cout", "do",
                         "cin", "using", "namespace", "include", "main",
                         "void", "bool", "string"};
    int numKeywords = sizeof(keywords) / sizeof(keywords[0]);
    for (int i = 0; i < numKeywords; i++)
    {
        if (token == keywords[i])
            return true;
    }
    return false;
}
bool isOperator(string token)
{
    string operators[] = {"+", "-", "*", "/", "=", "%", "&&", "||"};
    int numOperators = sizeof(operators) / sizeof(operators[0]);
    for (int i = 0; i < numOperators; i++)
    {
        if (token == operators[i])
            return true;
    }
    return false;
}
bool isPunctuation(char ch)
{
    return (ch == '(' || ch == ')' || ch == '{' || ch == '}' ||
            ch == ';' || ch == ',' || ch == '<' || ch == '>' ||
            ch == '"');
}
bool isConstant(string token)
{
    if (token.length() == 0)
        return false;
    if (isNum(token))
        return true;

    return false;
}
void classifyToken(string token, bool insideString = false, bool afterEquals = false)
{
    if (insideString)
    {
        cout << token << " - Constant\n";
        return;
    }
    if (afterEquals)
    {
        cout << token << " - Constant\n";
        return;
    }
    if (isKeyword(token))
        cout << token << " - Keyword\n";
    else if (isOperator(token))
        cout << token << " - Operator\n";
    else if (isConstant(token))
        cout << token << " - Constant\n";
    else
        cout << token << " - Identifier\n";
}
void tokenize(string line, int lineNumber)
{
    cout << "Line " << lineNumber << " :\n";
    string token = "";
    bool insideString = false;
    bool afterEquals = false;

    for (int i = 0; i < (int)line.length(); i++)
    {
        char ch = line[i];

        if (isSpaceChar(ch))
        {
            if (token != "")
            {
                classifyToken(token, insideString, afterEquals);
                afterEquals = false;
                token = "";
            }
        }
        else if (ch == '=')
        {
            if (token != "")
            {
                classifyToken(token, insideString, false);
                token = "";
            }
            cout << ch << " - Operator\n";
            afterEquals = true;
        }
        else if (ch == '+' || ch == '-' ||
                 ch == '*' || ch == '/' || ch == '%')
        {
            if (token != "")
            {
                classifyToken(token, insideString, afterEquals);
                afterEquals = false;
                token = "";
            }
            cout << ch << " - Operator\n";
        }
        else if (isPunctuation(ch))
        {
            if (token != "")
            {
                classifyToken(token, insideString, afterEquals);
                afterEquals = false;
                token = "";
            }
            cout << ch << " - Punctuation\n";
            if (ch == '"')
                insideString = !insideString;
            if (ch == ';')
                afterEquals = false;
        }
        else
        {
            token += ch;
        }
    }
    if (token != "")
        classifyToken(token, insideString, afterEquals);
}
int main()
{
    string myText;
    ifstream MyReadFile("myFile.txt");
    int lineNumber = 1;
    while (getline(MyReadFile, myText))
    {
        tokenize(myText, lineNumber);
        lineNumber++;
    }
    MyReadFile.close();
    return 0;
}
