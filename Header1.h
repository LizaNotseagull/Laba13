#ifndef HEADER1
#define HEADER1

#include <string>
#include <utility>

// провер€ет, что элемент из первой половины и чЄтный
struct First {
    bool operator()(const std::pair<int, bool>& p) const {
        return p.second && (p.first % 2 == 0);
    }
};

// провер€ет, что элемент нечЄтный
struct Second {
    bool operator()(const std::pair<int, bool>& p) const {
        return p.first % 2 != 0;
    }
};

// STL3Alg61 формирует строку из пары слов
struct STL61 {
    std::string operator()(const std::string& cur, const std::string& prev) const {
        // cur Ц текущий (правый), prev Ц предыдущий (левый)
        return std::string(1, prev.front()) + cur.back();
    }
};

#endif
