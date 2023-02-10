#pragma once

#ifndef TextQuery_H
#define TaextQuery_H

#include <iostream>
#include <memory>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <map>
#include <set>
#include "StrVec.hpp"
class QueryResult;
class TextQuery
{
public:
    using line_num = std::vector<std::string>::size_type;
    // using line_num = int;
    TextQuery();
    TextQuery(std::ifstream &);
    QueryResult query(const std::string &) const;

private:
    std::shared_ptr<std::vector<std::string>> file;
    // std::shared_ptr<StrVec> file;
    std::map<std::string, std::shared_ptr<std::set<line_num>>> wm;
};

class QueryResult
{
    friend std::ostream &print(std::ostream &os, const QueryResult &qr);

public:
    using line_num = std::vector<std::string>::size_type;
    // using line_num = int;
    QueryResult(std::string s,
                std::shared_ptr<std::set<TextQuery::line_num>> p,
                std::shared_ptr<std::vector<std::string>> f) : sought(s),
                                                               lines(p), file(f)
    {
    }
    // QueryResult(std::string s,
    //             std::shared_ptr<std::set<TextQuery::line_num>> p,
    //             std::shared_ptr<StrVec> f) : sought(s), lines(p), file(f) {}

    std::set<TextQuery::line_num>::iterator begin() const { return lines->begin(); } //不确定返回类型可以使用auto
    std::set<TextQuery::line_num>::iterator end() const { return lines->end(); }
    std::shared_ptr<std::vector<std::string>> get_file() const { return file; }

private:
    std::string sought;
    std::shared_ptr<std::vector<std::string>> file;
    // std::shared_ptr<StrVec> file;
    std::shared_ptr<std::set<TextQuery::line_num>> lines;
};
#endif