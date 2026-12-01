#include <fstream>
#include <chrono>
#include <random>
#include <vector>
#include <algorithm>
#include <iostream>
#include <string>

#include "quickSortLab.h"

static long long median_ns(std::vector<long long> t) {
    std::sort(t.begin(), t.end());
    const std::size_t n = t.size();
    if (n == 0) return 0;
    if (n % 2 == 1) return t[n / 2];
    return (t[n / 2 - 1] + t[n / 2]) / 2;
}


struct LessInt{
    bool operator()(int a, int b) const { return a < b; }
};

template <int THRESHOLD>
static inline void testSortThreshold(int* first, int* last) {
    testSort<int, LessInt, THRESHOLD>(first, last, LessInt{});
}

void testThreshold(std::vector<int> * workQ, int threshold){
    switch (threshold) {
        case 8:
            testSortThreshold<8>(workQ->data(), workQ->data() + workQ->size());
            break;
        case 16:
            testSortThreshold<16>(workQ->data(), workQ->data() + workQ->size());
            break;
        case 32:
            testSortThreshold<32>(workQ->data(), workQ->data() + workQ->size());
            break;
        case 64:
            testSortThreshold<64>(workQ->data(), workQ->data() + workQ->size());
            break;
        case 128:
            testSortThreshold<128>(workQ->data(), workQ->data() + workQ->size());
            break;
        case 256:
            testSortThreshold<256>(workQ->data(), workQ->data() + workQ->size());
            break;
        case 512:
            testSortThreshold<512>(workQ->data(), workQ->data() + workQ->size());
            break;
        default:  break;
    }

}

int main() {
    constexpr int MAX_N = 600;
    constexpr int STEP = 1;
    constexpr int REPEATS = 1000;

    const int thresholds[] = {8, 16, 32, 64, 128, 256, 512};
    constexpr int TH_COUNT = 7;

    std::ofstream outI("insertionSort.txt");
    std::string name_file = "quickSort_";
    std::ofstream outQ[TH_COUNT];

    for (int i = 0; i < TH_COUNT; ++i) {
        outQ[i] = std::ofstream(name_file + std::to_string(thresholds[i]) + ".txt");
    }

    std::mt19937 rng(12345678);
    std::uniform_int_distribution<int> dist(-1'000'000, 1'000'000);

    std::vector<int> base, workQ, workI;
    std::vector<long long> timesI(REPEATS);
    std::vector<std::vector<long long>>timesQ(TH_COUNT, std::vector<long long>(REPEATS));


    for (int n = STEP; n <= MAX_N; n += STEP) {
        base.resize(n);
        workQ.resize(n);
        workI.resize(n);

        for (int r = 0; r < REPEATS; ++r) {
            for (int i = 0; i < n; ++i) base[i] = dist(rng);
            std::copy(base.begin(), base.end(), workI.begin());
            auto s0 = std::chrono::steady_clock::now();
            insertionSort(workI.data(), workI.data() + workI.size(),
                          [](int a, int b){ return a < b; });
            auto s1 = std::chrono::steady_clock::now();
            timesI[r] = std::chrono::duration_cast<std::chrono::nanoseconds>(s1 - s0).count();

            for (int ti = 0; ti < TH_COUNT; ++ti) {
                int threshold = thresholds[ti];
                std::copy(base.begin(), base.end(), workQ.begin());

                auto t0 = std::chrono::steady_clock::now();
                testThreshold(&workQ,threshold);
                auto t1 = std::chrono::steady_clock::now();

                timesQ[ti][r] = std::chrono::duration_cast<std::chrono::nanoseconds>(t1 - t0).count();

            }

        }
        const long long medI = median_ns(timesI);
        outI << n << " " << medI << "\n";

        for (int i = 0; i < timesQ.size(); ++i) {
            const long long medQ = median_ns(timesQ[i]);
            outQ[i] << n << " " << medQ << "\n";
        }
    }

    std::cout << "Done.";
    return 0;
}