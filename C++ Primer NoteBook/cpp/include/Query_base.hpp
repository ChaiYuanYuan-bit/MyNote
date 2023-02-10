#ifndef QUERY_BASE_H
#define QUERY_BASE_H
#include "Blob.hpp"
#include "TextQuery.hpp"
/*
1.
    Query("a"); 调用Query(const std::string &s) : q(new WordQuery(s))，所以std::shared_ptr<Query_base> q动态绑定到WordQuery上
2.
~Query("a");相当于~(Query("a"))，调用Query(const std::string &s)，此时q绑定到WordQuery上；
然后~operator()将q绑定到new NoQuery上，query(q)调用Query的拷贝构造函数，
将query.q指向当前的q，即指向了NoQuery，所以query.rep()调用的是NoQuery::rep()，query.eval()调用的是NoQuery::eval()
3.
Query("a")&Query("b")，先分别创建两个Query对象，lq与rq都指向WordQuery；
然后&operator( , )返回一个Query对象，其q指向new AndQuery上；
lhs(l)与rhs(r)调用Query的拷贝构造函数,均指向WordQuery,lhs.rep()和rhs.rep()调用的是WordQuery::rep()；
q.rep()调用的则是AndQuery从BinaryQuery继承来的BinaryQuery::rep(),q.eval()调用的是AndQuery::eval()
4.
Query("a")|Query("b")与3类似

*/
template class Blob<std::string>;
class Query_base
{
    friend class Query;

protected:
    using line_no = TextQuery::line_num;
    virtual ~Query_base() = default;

private:
    // eval 返回当前TextQuery匹配的QueryResult
    virtual QueryResult eval(const TextQuery &) const = 0;
    // rep表示查询的一个string
    virtual std::string rep() const = 0;
};

//管理Query_base继承体系的接口类
class Query
{
    friend Query operator~(const Query &);
    friend Query operator|(const Query &, const Query &);
    friend Query operator&(const Query &, const Query &);

public:
    Query(const std::string &s);
    QueryResult eval(const TextQuery &t) const { return q->eval(t); };
    std::string rep() const { return q->rep(); };

private:
    Query(std::shared_ptr<Query_base> query) : q(query){};
    std::shared_ptr<Query_base> q;
};

class WordQuery : public Query_base
{
    friend class Query;
    WordQuery(const std::string &s) : query_word(s){};

    QueryResult eval(const TextQuery &t) const { return t.query(query_word); };
    std::string rep() const override { return query_word; };
    std::string query_word;
};

class NoQuery : public Query_base
{
    friend Query operator~(const Query &);
    NoQuery(const Query &q) : query(q){}; // NoQuery的构造函数会调用Query的构造函数，指针shared_ptr<Query_base>会指向Word_Query，所以虚调用会绑定WordQuery的eval和rep
    std::string rep() const { return "~(" + query.rep() + ")"; }
    QueryResult eval(const TextQuery &) const; //比较复杂
    Query query;
};

class BinaryQuery : public Query_base
{
protected:
    BinaryQuery(const Query &l, const Query &r, std::string s) : lhs(l), rhs(r), opSym(s) {}
    std::string rep() const { return "(" + lhs.rep() + " " + opSym + " " + rhs.rep() + ")"; }
    Query lhs, rhs;
    std::string opSym;
};

class AndQuery : public BinaryQuery
{
    friend Query operator&(const Query &, const Query &);
    AndQuery(const Query &left, const Query &right) : BinaryQuery(left, right, "&"){};
    QueryResult eval(const TextQuery &) const;
};

class OrQuery : public BinaryQuery
{
    friend Query operator|(const Query &, const Query &);
    OrQuery(const Query &left, const Query &right) : BinaryQuery(left, right, "|"){};
    QueryResult eval(const TextQuery &) const;
};

std::ostream &operator<<(std::ostream &, const Query &);

inline Query
operator~(const Query &operand)
{
    return std::shared_ptr<Query_base>(new NoQuery(operand));
}

inline Query operator&(const Query &lhs, const Query &rhs)
{
    return std::shared_ptr<Query_base>(new AndQuery(lhs, rhs));
}

inline Query operator|(const Query &lhs, const Query &rhs)
{
    return std::shared_ptr<Query_base>(new OrQuery(lhs, rhs));
}

#endif