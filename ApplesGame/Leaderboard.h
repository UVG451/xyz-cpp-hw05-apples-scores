#pragma once

#include <cstddef>
#include <string>
#include <unordered_map>
#include <vector>

namespace ApplesGame
{
    struct Record
    {
        std::string name;
        int score = 0;
    };

    class Leaderboard
    {
    public:
        static constexpr std::size_t MaxEntries = 8;

        void initialize();
        void recordPlayerScore(int score);
        std::vector<std::string> getDisplayLines() const;

    private:
        void generateRandomEntries();
        void rebuildSnapshot();
        void SortLeaderboard();

        std::unordered_map<std::string, int> scores;
        std::vector<Record> snapshot;
    };
}
