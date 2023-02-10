#ifndef TOKEN_H
#define TOKEN_H

#include <string>
#include <iostream>

class Token
{
    friend std::ostream &operator<<(std::ostream &os, Token &t);

public:
    Token() : tok(INT), ival(0) {}

    Token(const Token &t) : tok(t.tok) { copyUnion(t); }
    Token &operator=(const Token &);
    Token(Token &&t) : tok(std::move(t.tok)) { moveUnion(std::move(t)); }
    Token &operator=(Token &&);
    ~Token()
    {
        using std::string;
        //如果不用命名空间的话，只能使用~basic_string();
        if (tok == STR)
            sval.~string();
    }
    Token &operator=(const std::string &);
    Token &operator=(char);
    Token &operator=(int);
    Token &operator=(double);

private:
    enum
    {
        INT,
        CHAR,
        DBL,
        STR
    } tok;
    union
    {
        char cval;
        int ival;
        double dval;
        std::string sval;
    };
    void copyUnion(const Token &);
    void moveUnion(Token &&);
};

#endif