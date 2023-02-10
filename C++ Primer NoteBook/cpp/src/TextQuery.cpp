#include "TextQuery.hpp"

TextQuery::TextQuery()
{
    
}

TextQuery::TextQuery(std::ifstream &is) : file(new std::vector<std::string>)
// TextQuery::TextQuery(std::ifstream &is) : file(new StrVec)
{
    std::string text;
    while (std::getline(is, text))
    {
        file->push_back(text);
        int n = file->size() - 1;
        std::istringstream line(text);
        std::string word;
        while (line >> word)
        {
            auto &lines = wm[word];
            if (!lines)
            {
                lines.reset(new std::set<line_num>);
            }
            lines->insert(n);
        }
    }
}

QueryResult TextQuery::query(const std::string &sought) const
{
    std::shared_ptr<std::set<TextQuery::line_num>> numdata(new std::set<TextQuery::line_num>);
    auto loc = wm.find(sought);
    if (loc == wm.end())
        return QueryResult(sought, numdata, file);
    else
        return QueryResult(sought, loc->second, file);
}
std::string make_plural(const std::size_t &ctr, const std::string &word, const std::string &ending)
{
    return (ctr > 1) ? word + ending : word;
}
std::ostream &print(std::ostream &os, const QueryResult &qr)
{
    os << qr.sought << " occurs " << qr.lines->size() << " " << make_plural(qr.lines->size(), "time", "s") << std::endl;
    for (auto num : *qr.lines)
    {
        os << "\t(line " << num + 1 << ")" << *(qr.file->begin() + num) << std::endl;
    }
    return os;
}
