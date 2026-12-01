#include <gtest/gtest.h>
#include <vector>
#include "quickSortLab.h"
#include <string>
#include <algorithm>


TEST(BasicTest, SortBasic) {
    int a[7] = {5, 6, 1, 4, 2, 3, 7};
    sort(a, a + 7, [](const auto& a, const auto& b){ return a < b; });

    ASSERT_TRUE(std::is_sorted(a, a + 7));
}

TEST(BasicTest, SortVector) {
    std::vector<int> a = {5, 6, 1, 4, 2, 3, 7};
    sort(a.data(), a.data() + a.size(), [](const auto& a, const auto& b){ return a < b; });

    ASSERT_TRUE(std::is_sorted(a.begin(), a.end()));
}
TEST(BasicTest, ReverseSortVector) {
    std::vector<int> a = {5, 6, 1, 4, 2, 3, 7};
    sort(a.data(), a.data() + a.size(), [](const auto& a, const auto& b){ return a > b; });
    std::vector<int> result = {7, 6, 5, 4, 3, 2, 1};

    for (int i = 0; i < result.size(); ++i) {
        ASSERT_EQ(a[i], result[i]);
    }
}

TEST(BasicTest, ManyDuplicates) {
    std::vector<int> a = {5, 1, 5, 3, 5, 2, 5, 4, 5, 0, 5, 5, 5};
    auto res = a;
    std::sort(res.begin(), res.end());

    sort(a.data(), a.data() + a.size(), [](const int& a, const int& b){ return a < b; });
    ASSERT_EQ(a, res);
}

bool compStr(const std::string& a, const std::string& b) {
    std::size_t n = std::min(a.size(), b.size());
    for (std::size_t i = 0; i < n; ++i) {
        if (a[i] < b[i]) return true;
        if (a[i] > b[i]) return false;
    }
    return a.size() < b.size();
}

TEST(StringTest, SortBasic) {
    std::string a[5] = {"bbc", "a", "abc", "bba", "cbs"};
    sort(a, a + 5, compStr);
    std::string result[5] = {"a", "abc", "bba", "bbc", "cbs"};
    for (int i = 0; i < 5; ++i) {
        ASSERT_EQ(a[i], result[i]);
    }
}

TEST(StringTest, SortVector) {
    std::vector<std::string> a = {"bbc", "a", "abc", "bba", "cbs"};
    sort(a.data(), a.data() + a.size(), compStr);
    std::vector<std::string> result = {"a", "abc", "bba", "bbc", "cbs"};

    for (int i = 0; i < result.size(); ++i) {
        ASSERT_EQ(a[i], result[i]);
    }
}


bool compStrReverse(const std::string& a, const std::string& b) {
    std::size_t n = std::min(a.size(), b.size());
    for (std::size_t i = 0; i < n; ++i) {
        if (a[i] > b[i]) return true;
        if (a[i] < b[i]) return false;
    }
    return a.size() > b.size();
}

TEST(StringTest, ReverseSortVector) {
    std::vector<std::string> a = {"bbc", "a", "abc", "bba", "cbs"};
    sort(a.data(), a.data() + a.size(), compStrReverse);
    std::vector<std::string> result = {"cbs", "bbc", "bba", "abc", "a"};
    for (int i = 0; i < result.size(); ++i) {
        ASSERT_EQ(a[i], result[i]);
    }
}


TEST(InsertionBasicTest, SortBasic) {
    int a[7] = {5, 6, 1, 4, 2, 3, 7};
    insertionSort(a, a + 7, [](const auto& a, const auto& b){ return a < b; });
    int result[7] = {1, 2, 3, 4, 5, 6, 7};
    for (int i = 0; i < 7; ++i) {
        ASSERT_EQ(a[i], result[i]);
    }
}

TEST(InsertionBasicTest, SortVector) {
    std::vector<int> a = {5, 6, 1, 4, 2, 3, 7};
    insertionSort(a.data(), a.data() + a.size(), [](const auto& a, const auto& b){ return a < b; });
    std::vector<int> result = {1, 2, 3, 4, 5, 6, 7};

    for (int i = 0; i < result.size(); ++i) {
        ASSERT_EQ(a[i], result[i]);
    }
}
TEST(InsertionBasicTest, ReverseSortVector) {
    std::vector<int> a = {5, 6, 1, 4, 2, 3, 7};
    insertionSort(a.data(), a.data() + a.size(), [](const auto& a, const auto& b){ return a > b; });
    std::vector<int> result = {7, 6, 5, 4, 3, 2, 1};

    for (int i = 0; i < result.size(); ++i) {
        ASSERT_EQ(a[i], result[i]);
    }
}

TEST(InsertionStringTest, SortBasic) {
    std::string a[5] = {"bbc", "a", "abc", "bba", "cbs"};
    insertionSort(a, a + 5, compStr);
    std::string result[5] = {"a", "abc", "bba", "bbc", "cbs"};
    for (int i = 0; i < 5; ++i) {
        ASSERT_EQ(a[i], result[i]);
    }
}

TEST(InsertionStringTest, SortVector) {
    std::vector<std::string> a = {"bbc", "a", "abc", "bba", "cbs"};
    insertionSort(a.data(), a.data() + a.size(), compStr);
    std::vector<std::string> result = {"a", "abc", "bba", "bbc", "cbs"};

    for (int i = 0; i < result.size(); ++i) {
        ASSERT_EQ(a[i], result[i]);
    }
}

TEST(InsertionStringTest, ReverseSortVector) {
    std::vector<std::string> a = {"bbc", "a", "abc", "bba", "cbs"};
    insertionSort(a.data(), a.data() + a.size(), compStrReverse);
    std::vector<std::string> result = {"cbs", "bbc", "bba", "abc", "a"};

    for (int i = 0; i < result.size(); ++i) {
        ASSERT_EQ(a[i], result[i]);
    }
}

class ComplexType {
public:
    std::string name;
    std::vector<int> values;

    ComplexType() = default;

    ComplexType(std::string n, std::vector<int> v)
            : name(std::move(n))
            , values(std::move(v)) {
    }

};

bool operator==(const ComplexType& one, const ComplexType& two) {
    if (one.values.size() != two.values.size()) return false;
    for (int i = 0; i < one.values.size(); ++i) {
        if (one.values[i] != two.values[i]) return false;
    }
    return one.name == two.name;
}

bool compComplexType(const ComplexType& a, const ComplexType& b) {
    std::size_t n = std::min(a.values.size(), b.values.size());
    for (std::size_t i = 0; i < n; ++i) {
        if (a.values[i] < b.values[i]) return true;
        if (a.values[i] > b.values[i]) return false;
    }
    return a.values.size() < b.values.size();
}

TEST(ComplexTypeTest, SortVector) {
    std::vector<ComplexType> a = {
            ComplexType("bbc", {1, 2}),
            ComplexType("a", {3, 2}),
            ComplexType("cbb", {3, 3})
    };

    auto res = a;

    sort(a.data(), a.data() + a.size(), compComplexType);
    std::sort(res.begin(), res.end(), compComplexType);

    ASSERT_EQ(a, res);
}


int main(int argc, char** argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
