#include "Token.hpp"

Token &Token::operator=(int i)
{
    using std::string;
    if (tok == STR)
        sval.~string();
    ival = i;
    tok = INT;
    return *this;
}

Token &Token::operator=(char c)
{
    using std::string;
    if (tok == STR)
        sval.~string();
    cval = c;
    tok = CHAR;
    return *this;
}

Token &Token::operator=(double d)
{
    using std::string;
    if (tok == STR)
        sval.~string();
    dval = d;
    tok = DBL;
    return *this;
}

Token &Token::operator=(const std::string &s)
{
    if (tok == STR)
        sval = s;
    else
        // sval是未定义的，不能直接赋值,使用定位new构造对象——new(place_address)type(initializers);
        new (&sval) std::string(s);
    tok = STR;
    return *this;
}

Token &Token::operator=(const Token &t)
{
    using std::string;
    if (tok == STR && t.tok != STR)
    {
        sval.~string();
        copyUnion(t);
    }
    if (tok == STR && t.tok == STR)
        sval = t.sval;
    else
        copyUnion(t);
    tok = t.tok;
    return *this;
}
Token &Token::operator=(Token &&t)
{
    using std::string;
    if (tok == STR && t.tok != STR)
    {
        sval.~string();
        moveUnion(std::move(t));
    }
    if (tok == STR && t.tok == STR)
        sval = std::move(t.sval);
    else
        moveUnion(std::move(t));
    return *this;
}
void Token::copyUnion(const Token &t)
{
    switch (t.tok)
    {
    case Token::INT:
        ival = t.ival;
        break;
    case Token::CHAR:
        cval = t.cval;
        break;
    case Token::DBL:
        dval = t.dval;
        break;
    case Token::STR:
        new (&sval) std::string(t.sval);
        break;
    }
}

void Token::moveUnion(Token &&t)
{
    switch (t.tok)
    {
    case Token::INT:
        ival = t.ival;
        break;
    case Token::CHAR:
        cval = t.cval;
        break;
    case Token::DBL:
        dval = t.dval;
        break;
    case Token::STR:
        new (&sval) std::string(std::move(t.sval));
        break;
    }
}

std::ostream &
operator<<(std::ostream &os, Token &t)
{
    switch (t.tok)
    {
    case t.INT:
        std::cout << t.ival;
        break;
    case t.CHAR:
        std::cout << t.cval;
        break;
    case t.DBL:
        std::cout << t.dval;
        break;
    case t.STR:
        std::cout << t.sval;
        break;
    }
    return os;
}