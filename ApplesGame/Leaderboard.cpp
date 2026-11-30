#include "Leaderboard.h"
#include "Utils.h"

#include <algorithm>
#include <array>
#include <random>

namespace ApplesGame
{
    namespace
    {
        constexpr std::array<const char*, 10> NamesPool = {
            "Alice", "Bob", "Carol", "Dave", "Eve",
            "Frank", "Grace", "Heidi", "Ivan", "Judy"
        };
    }

    void Leaderboard::initialize()
    {
        scores.clear();
        snapshot.clear();
        generateRandomEntries();
        rebuildSnapshot();
    }

    void Leaderboard::generateRandomEntries()
    {
        std::array<const char*, NamesPool.size()> shuffledNames = NamesPool;
        std::mt19937 random(std::random_device{}());
        std::shuffle(shuffledNames.begin(), shuffledNames.end(), random);
        std::uniform_int_distribution<int> score(20, 139);

        for (std::size_t i = 0; i < MaxEntries - 1; ++i)
            scores.emplace(shuffledNames[i], score(random));
    }

    void Leaderboard::recordPlayerScore(int score)
    {
        auto player = scores.find("Player");
        if (player == scores.end() || score > player->second)
            scores["Player"] = score;

        rebuildSnapshot();
    }

    void Leaderboard::rebuildSnapshot()
    {
        snapshot.clear();
        snapshot.reserve(scores.size());
        for (const auto& entry : scores)
            snapshot.push_back({entry.first, entry.second});

        SortLeaderboard();
        if (snapshot.size() > MaxEntries)
            snapshot.resize(MaxEntries);
    }

    void Leaderboard::SortLeaderboard()
    {
        Utils::sort(snapshot, [](const Record& left, const Record& right)
        {
            if (left.score != right.score)
                return left.score > right.score;
            return left.name < right.name;
        });
    }

    std::vector<std::string> Leaderboard::getDisplayLines() const
    {
        std::vector<std::string> lines;
        lines.reserve(snapshot.size());
        for (std::size_t i = 0; i < snapshot.size(); ++i)
        {
            lines.push_back(std::to_string(i + 1) + ". " + snapshot[i].name +
                " .... " + std::to_string(snapshot[i].score));
        }
        return lines;
    }
}
